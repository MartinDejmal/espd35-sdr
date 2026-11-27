/* Standalone ESPD-3.5 v1 front end for ESPARGOS ESP-SDR. GPL-3.0-or-later.
 * ILI9488 SPI + FT5436/FT6236 touch, no external RF hardware.
 * RF acquisition, FFT and serial commands run on one task, never concurrently.
 */
#include "espd_display.h"
#include "espd_lcd.h"
#include "espd_ui_fonts.h"
#include "spectrum_fft.h"
#include "spectrum_dc.h"
#include "spectrum_math.h"
#include "burst_serial.h"
#include "dsps_fft2r.h"
#include "driver/i2c_master.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "esp_ota_ops.h"
#include "esp_rom_crc.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define W 480
#define H 320
#define PX 40
#define PW 432
#define PY 58
#define PH 94
#define WY 219
#define WH 52
#define NFFT 512
#define BG 0x0b1321
#define GRID 0x203149
#define MUTED 0x8598b2
#define WHITE 0xf2f6fc
#define CYAN 0x43dfc4
#define AMBER 0xf5c56c
#define WIFI 0x8ab9ff
#define ZIGBEE 0xa2d697
#define BLE 0xd3a4f4
static i2c_master_bus_handle_t touch_bus;
static i2c_master_dev_handle_t touch_dev;
static uint8_t txrow[W*3] __attribute__((aligned(4)));
static uint32_t row[W];
static uint8_t *history;
static uint8_t trace[PW], peaks[PW];
static int16_t hann[NFFT];
static unsigned history_head, history_count, view, center=2442, sweeps, failures;
static int gain=40;
static bool paused, hold=true, touch_ok, lcd_test;
static float fps;
static int last_touch_x=-1,last_touch_y=-1;
static unsigned low_mhz(void) { return view ? center-(view==1?20:8) : 2400; }
static unsigned high_mhz(void) { return view ? center+(view==1?20:8) : 2484; }

static void cmd(uint8_t c,const uint8_t *p,int n) { espd_lcd_cmd(c,p,n); }
static void lcd_init(void) { espd_lcd_init(); }
enum { FONT_TINY, FONT_SMALL, FONT_BODY, FONT_TITLE };
static int text_width(const char *s,unsigned face) {
    int width=0;
    for(;*s;s++) if((unsigned char)*s>=32 && (unsigned char)*s<=126)
        width+=ui_fonts[face].glyphs[(unsigned char)*s-32].advance;
    return width;
}
static uint32_t blend(uint32_t fg,uint32_t bg,unsigned a) {
    if(a==15)return fg;
    unsigned inv=15-a;
    unsigned r=(((fg>>16)&255)*a+((bg>>16)&255)*inv+7)/15;
    unsigned g=(((fg>>8)&255)*a+((bg>>8)&255)*inv+7)/15;
    unsigned b=((fg&255)*a+(bg&255)*inv+7)/15;
    return (r<<16)|(g<<8)|b;
}
static void text(int y,int x,int top,const char *s,unsigned face,uint32_t color) {
    const ui_font_t *f=&ui_fonts[face];
    if(y<top || y>=top+f->height)return;
    for(;*s;s++) {
        unsigned ch=(unsigned char)*s;
        if(ch<32 || ch>126)continue;
        const ui_glyph_t *g=&f->glyphs[ch-32];
        int gy=y-(top+f->ascent+g->y_offset);
        if(gy>=0 && gy<g->height) for(int j=0;j<g->width;j++) {
            int at=x+g->x_offset+j;
            if(at<0 || at>=W)continue;
            unsigned k=gy*g->width+j;
            uint8_t packed=f->pixels[g->offset+(k>>1)];
            unsigned alpha=(k&1)?(packed&15):(packed>>4);
            if(alpha)row[at]=blend(color,row[at],alpha);
        }
        x+=g->advance;
    }
}
static void text_center(int y,int cx,int top,const char *s,unsigned face,uint32_t color,int left,int right) {
    int width=text_width(s,face),x=cx-width/2;
    if(x<left)x=left;if(x+width>right)x=right-width;
    text(y,x,top,s,face,color);
}
static void rounded_fill(int y,int x,int top,int width,int height,int radius,uint32_t color) {
    if(y<top || y>=top+height)return;
    int dy=y<top+radius?top+radius-y:y>=top+height-radius?y-(top+height-radius-1):0;
    int inset=dy?radius-(int)sqrtf(radius*radius-dy*dy):0;
    for(int at=x+inset;at<x+width-inset;at++)if(at>=0&&at<W)row[at]=color;
}
static uint32_t heat(unsigned v) {
    static const uint8_t stops[]={0,42,83,123,160};
    static const uint32_t colors[]={0x071526,0x164067,0x16aa9b,0xe9cb62,0xf87568};
    for(unsigned j=1;j<5;j++)if(v<=stops[j])
        return blend(colors[j],colors[j-1],(v-stops[j-1])*15/(stops[j]-stops[j-1]));
    return colors[4];
}
static int graph_y(unsigned v) { return PY+PH-1-(v*(PH-1)/160); }
static int frequency_x(unsigned khz) {
    unsigned lo=low_mhz()*1000,hi=high_mhz()*1000;
    if(khz<lo || khz>hi)return -1;
    return PX+(uint64_t)(khz-lo)*(PW-1)/(hi-lo);
}
static bool channel_marker(int y,int top,unsigned khz,const char *name,uint32_t color,bool major) {
    int x=frequency_x(khz);
    if(x<0)return false;
    if(y>=top && y<=top+2) {
        row[x]=color;
        if(major && x>PX && x<PX+PW-1){row[x-1]=color;row[x+1]=color;}
    }
    text_center(y,x,top+2,name,FONT_TINY,color,PX,PX+PW);
    return true;
}
static void reference_axes(int y) {
    if(y<170 || y>=216)return;
    for(int x=PX;x<PX+PW;x++)row[x]=0x0e192a;
    char name[12];
    text(y,4,173,"Wi-Fi",FONT_TINY,WIFI);
    for(unsigned ch=1;ch<=14;ch++) {
        unsigned mhz=ch==14?2484:2407+5*ch;
        snprintf(name,sizeof(name),ch==14?"14J":"%u",ch);
        bool major=ch==1||ch==6||ch==11;
        channel_marker(y,171,mhz*1000,name,major?0xc1d9ff:WIFI,major);
    }
    text(y,4,188,"ZB",FONT_TINY,ZIGBEE);
    for(unsigned ch=11;ch<=26;ch++) {
        snprintf(name,sizeof(name),"%u",ch);
        channel_marker(y,186,(2405+5*(ch-11))*1000,name,ZIGBEE,false);
    }
    text(y,4,203,"BLE",FONT_TINY,BLE);
    unsigned count=0;
    count+=channel_marker(y,201,2402000,"37",BLE,true);
    count+=channel_marker(y,201,2426000,"38",BLE,true);
    count+=channel_marker(y,201,2480000,"39",BLE,true);
    if(!count)text(y,270,203,"ADV centers outside view",FONT_TINY,0x596c86);
}
static void render_row(int y) {
    if(lcd_test) {
        const uint32_t colors[]={0xff0000,0x00ff00,0x0000ff,0xffff00,0xff00ff,0x00ffff};
        for(int x=0;x<W;x++)row[x]=colors[x/80];
        for(int k=0;k<6;k++) {
            char label[8];snprintf(label,sizeof(label),"%d",k+1);
            text_center(y,k*80+40,145,label,FONT_TITLE,0x101010,0,W);
        }
        return;
    }
    for(int x=0;x<W;x++)row[x]=BG;
    char buf[80];
    // Compact spectrum icon, a clear title and a separate live-state badge.
    const int bars[]={7,15,21,11};
    for(int j=0;j<4;j++)if(y>=28-bars[j]&&y<28)
        for(int x=12+j*5;x<15+j*5;x++)row[x]=CYAN;
    text(y,38,1,"RF Spectrum",FONT_TITLE,WHITE);
    rounded_fill(y,398,8,70,22,7,paused?0x3b2d1b:0x12362e);
    text_center(y,433,10,paused?"Paused":"Live",FONT_BODY,paused?AMBER:CYAN,400,466);
    snprintf(buf,sizeof(buf),"%u - %u MHz  /  %s",low_mhz(),high_mhz(),view?"Detail":"Panorama");
    text(y,12,30,buf,FONT_SMALL,MUTED);
    text(y,424,33,"2.4 GHz",FONT_TINY,MUTED);
    text(y,4,43,"dBFS",FONT_TINY,MUTED);
    if(y>=PY && y<PY+PH) {
        for(int x=PX;x<PX+PW;x++)row[x]=0x0a1525;
        for(int k=0;k<=4;k++)if(y==PY+k*(PH-1)/4)
            for(int x=PX;x<PX+PW;x++)row[x]=GRID;
        unsigned step=view==2?2:view==1?5:10;
        for(unsigned f=((low_mhz()+step-1)/step)*step;f<=high_mhz();f+=step) {
            int x=frequency_x(f*1000);if(x>=0)row[x]=0x14273c;
        }
        const unsigned main_wifi[]={2412,2437,2462};
        if((y-PY)%6<2)for(unsigned j=0;j<3;j++) {
            int x=frequency_x(main_wifi[j]*1000);if(x>=0)row[x]=0x314665;
        }
        for(int x=0;x<PW;x++) {
            int yy=graph_y(trace[x]);
            if(y>=yy)row[PX+x]=0x10313d;
            int old=x?graph_y(peaks[x-1]):graph_y(peaks[x]);
            int now=graph_y(peaks[x]);
            if(hold && y>=(now<old?now:old) && y<=(now>old?now:old))row[PX+x]=AMBER;
            old=x?graph_y(trace[x-1]):yy;
            if(y>=(yy<old?yy:old) && y<=(yy>old?yy:old))row[PX+x]=CYAN;
        }
    }
    for(int k=0;k<=4;k++) {
        snprintf(buf,sizeof(buf),"%d",-k*20);
        text(y,PX-7-text_width(buf,FONT_TINY),PY+k*(PH-1)/4-6,buf,FONT_TINY,MUTED);
    }
    text(y,4,155,"MHz",FONT_TINY,MUTED);
    unsigned step=view==2?2:view==1?5:10;
    for(unsigned f=((low_mhz()+step-1)/step)*step;f<=high_mhz();f+=step) {
        int x=frequency_x(f*1000);
        if(y>=153 && y<=155 && x>=0)row[x]=0x526984;
        snprintf(buf,sizeof(buf),"%u",f);
        text_center(y,x,155,buf,FONT_TINY,MUTED,PX,PX+PW);
    }
    reference_axes(y);
    if(y>=WY && y<WY+WH) {
        unsigned age=y-WY;
        if(age<history_count) {
            unsigned h=(history_head+WH-1-age)%WH;
            for(int x=0;x<PW;x++)row[PX+x]=heat(history[h*PW+x]);
        } else for(int x=0;x<PW;x++)row[PX+x]=0x0a1525;
    }
    text(y,4,WY+3,"WF",FONT_TINY,MUTED);
    unsigned best=0;
    for(unsigned x=1;x<PW;x++)if(trace[x]>trace[best])best=x;
    unsigned peak_tenths=low_mhz()*10+(high_mhz()-low_mhz())*best*10/(PW-1);
    snprintf(buf,sizeof(buf),"Peak %u.%u MHz   %d dBFS",peak_tenths/10,peak_tenths%10,(int)trace[best]/2-80);
    text(y,12,273,buf,FONT_SMALL,MUTED);
    snprintf(buf,sizeof(buf),"%.1f/s  |  snapshots",fps);
    text(y,468-text_width(buf,FONT_SMALL),273,buf,FONT_SMALL,0x627b96);
    const char *buttons[5]={paused?"Run":"Pause",view==0?"All band":view==1?"40 MHz":"16 MHz",NULL,hold?"Max hold":"Max off","Clear"};
    char gainbuf[16];snprintf(gainbuf,sizeof(gainbuf),gain<0?"Auto gain":"Gain %d",gain);buttons[2]=gainbuf;
    for(int b=0;b<5;b++) {
        uint32_t background=b==0&&paused?0x3b2d1b:b==3&&hold?0x30291e:0x16243a;
        rounded_fill(y,b*96+4,290,88,27,6,background);
        text_center(y,b*96+48,294,buttons[b],FONT_BODY,b==3&&hold?AMBER:WHITE,b*96+7,b*96+89);
    }
}
static void display(void) {
    for(int y=0;y<H;y++) {
        render_row(y);espd_lcd_row(y,row);
        if((y&15)==15)vTaskDelay(1);
    }
}
static void clear_history(void) {
    memset(trace,0,sizeof(trace));memset(peaks,0,sizeof(peaks));
    history_count=history_head=0;
}
static bool touch_read(uint8_t reg,uint8_t *data,unsigned n) {
    /* The rev1 FT6234 driver uses a STOP between register and read phases. */
    return i2c_master_transmit(touch_dev,&reg,1,20)==ESP_OK &&
           i2c_master_receive(touch_dev,data,n,20)==ESP_OK;
}
static void touch_init(void) {
    i2c_master_bus_config_t cfg={.i2c_port=I2C_NUM_0,.sda_io_num=21,.scl_io_num=22,
        .clk_source=I2C_CLK_SRC_DEFAULT,.glitch_ignore_cnt=7,.flags.enable_internal_pullup=true};
    if(i2c_new_master_bus(&cfg,&touch_bus)!=ESP_OK) return;
    i2c_device_config_t dev={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=0x38,.scl_speed_hz=100000};
    if(i2c_master_bus_add_device(touch_bus,&dev,&touch_dev)!=ESP_OK) return;
    uint8_t reg=0xa8,val;
    touch_ok=touch_read(reg,&val,1) && val!=0xff;
}
static void touch(void) {
    static bool down;
    if(!touch_ok) return;
    uint8_t reg=2,d[5];
    if(!touch_read(reg,d,5)) return;
    if(!(d[0]&15) || (d[0]&15)>2) { down=false; return; }
    if(down) return;
    down=true;
    int rawx=((d[1]&15)<<8)|d[2],rawy=((d[3]&15)<<8)|d[4];
    int x=479-rawy,y=rawx;
    last_touch_x=x;last_touch_y=y;
    if(x<0||x>=W||y<0||y>=H) return;
    if(y>=290) {
        switch(x/96) {
        case 0: paused=!paused;break;
        case 1: view=(view+1)%3;clear_history();break;
        case 2: gain=gain==40?60:gain==60?-1:40;clear_history();break;
        case 3: hold=!hold;memset(peaks,0,sizeof(peaks));break;
        case 4: clear_history();break;
        }
    } else if(y>=PY && y<WY+WH && x>=PX && x<PX+PW) {
        center=low_mhz()+((high_mhz()-low_mhz())*(x-PX)+(PW-1)/2)/(PW-1);
        if(center<2408)center=2408;if(center>2476)center=2476;
        view=2;clear_history();
    }
}
static void noop(void *unused) { (void)unused; }
static unsigned reverse9(unsigned a) {
    unsigned b=0; for(int j=0;j<9;j++) { b=(b<<1)|(a&1);a>>=1; } return b;
}
static bool measure(spectrum_acquire_fn acquire,void(*radio)(unsigned,int,unsigned)) {
    spectrum_workspace_t ws=spectrum_workspace();
    uint8_t fresh[PW]; memset(fresh,0,sizeof(fresh));
    unsigned parts=view?1:3,rate=view==2?6:1;
    float fs=view==2?16.0f:40.0f;
    for(unsigned part=0;part<parts;part++) {
        unsigned mhz=view?center:2414+28*part;
        radio(mhz,gain,view==2?16:40);
        memset(ws.power,0,NFFT*sizeof(float));
        spectrum_dc_t dc={0};
        for(int avg=0;avg<4;avg++) {
            const uint32_t *words;unsigned elapsed;
            if(!acquire(NFFT,rate,&words,&elapsed)) { failures++;return false; }
            for(unsigned j=0;j<NFFT;j++) {
                int32_t i=(int32_t)(words[j]<<22)>>22,q=(int32_t)(words[j]<<12)>>22;
                ws.fft[j*2]=spectrum_sat16((i*hann[j])>>9);
                ws.fft[j*2+1]=spectrum_sat16((q*hann[j])>>9);
            }
            spectrum_fft_poll(ws.fft,NFFT,dsps_fft_w_table_sc16,noop,NULL);
            spectrum_dc_apply(&dc,ws.fft,NFFT);
            for(unsigned j=0;j<NFFT;j++) ws.power[j]+=spectrum_complex_power(ws.fft[j*2],ws.fft[j*2+1])*0.25f;
        }
        unsigned begin=view?0:part*(PW/3),end=view?PW:(part+1)*(PW/3);
        for(unsigned x=begin;x<end;x++) {
            float freq=low_mhz()+(high_mhz()-low_mhz())*(float)x/(PW-1);
            int bin=(int)lroundf((freq-(float)mhz)*NFFT/fs);
            if(bin<-NFFT/2)bin=-NFFT/2;if(bin>=NFFT/2)bin=NFFT/2-1;
            unsigned k=(bin+NFFT)%NFFT;
            float p=ws.power[reverse9(k)];
            float db=10.0f*log10f(fmaxf(p,0.000001f))-84.2884f;
            int v=lroundf((db+80)*2); if(v<0)v=0;if(v>160)v=160;
            fresh[x]=v;
        }
    }
    for(int x=0;x<PW;x++) {
        trace[x]=history_count?(trace[x]+fresh[x]*3)/4:fresh[x];
        if(trace[x]>peaks[x])peaks[x]=trace[x];
        history[history_head*PW+x]=fresh[x];
    }
    history_head=(history_head+1)%WH;if(history_count<WH)history_count++;
    sweeps++;return true;
}
static void respond(const char *s) { burst_serial_send(s,strlen(s)); }
/* Chunk acknowledgement bounds buffering on the USB-UART bridge. Only the
 * inactive OTA slot is changed; CRC and ESP-IDF image validation precede boot. */
static void update_firmware(unsigned length,unsigned expected_crc) {
    const esp_partition_t *part=esp_ota_get_next_update_partition(NULL);
    if(!part || !length || length>part->size) {respond("ERR update_size\n");return;}
    esp_ota_handle_t handle;
    if(esp_ota_begin(part,length,&handle)!=ESP_OK) {respond("ERR update_begin\n");return;}
    respond("UPDATE READY\n");
    uint8_t data[1024];unsigned received=0,crc=0;
    while(received<length) {
        unsigned count=length-received;if(count>sizeof(data))count=sizeof(data);
        unsigned used=0;
        while(used<count) {
            int n=uart_read_bytes(UART_NUM_0,data+used,count-used,pdMS_TO_TICKS(5000));
            if(n<=0) {esp_ota_abort(handle);respond("ERR update_timeout\n");return;}
            used+=n;
        }
        crc=esp_rom_crc32_le(crc,data,count);
        if(esp_ota_write(handle,data,count)!=ESP_OK) {esp_ota_abort(handle);respond("ERR update_write\n");return;}
        received+=count;respond("UPDATE NEXT\n");
    }
    if(crc!=expected_crc) {esp_ota_abort(handle);respond("ERR update_crc\n");return;}
    if(esp_ota_end(handle)!=ESP_OK) {respond("ERR update_image\n");return;}
    if(esp_ota_set_boot_partition(part)!=ESP_OK) {respond("ERR update_boot\n");return;}
    respond("UPDATE DONE\n");vTaskDelay(pdMS_TO_TICKS(100));esp_restart();
}
void espd_run(spectrum_acquire_fn acquire,void(*radio)(unsigned,int,unsigned),void(*command)(char *)) {
    history=heap_caps_calloc(PW*WH,1,MALLOC_CAP_8BIT);
    if(!history || !spectrum_fft_init()) { respond("ERR display_memory\n");return; }
    for(unsigned j=0;j<NFFT;j++) hann[j]=lrintf(16383.5f*(1-cosf(2*M_PI*j/NFFT)));
    lcd_init();touch_init();
    respond("ESPD READY v1 ILI9488 480x320\n");
    int64_t started=esp_timer_get_time();
    for(;;) {
        int64_t frame_start=esp_timer_get_time();
        char line[128];
        int got=burst_serial_poll_line(line,sizeof(line));
        if(got==1) {
            unsigned update_length,update_crc,ui_view,ui_center;char extra;
            if(sscanf(line,"UPDATE %u %x %c",&update_length,&update_crc,&extra)==2) {
                update_firmware(update_length,update_crc);
            } else if(sscanf(line,"VIEW %u %u %c",&ui_view,&ui_center,&extra)==2 &&
                      ui_view<3 && ui_center>=2408 && ui_center<=2476) {
                view=ui_view;center=ui_center;clear_history();respond("OK\n");
            } else if(!strcmp(line,"LCDTEST")) {lcd_test=true;paused=true;respond("OK\n");
            } else if(!strcmp(line,"LCDGUI")) {lcd_test=false;paused=false;respond("OK\n");
            } else if(!strncmp(line,"LCDCMD ",7)) {
                unsigned c=0,a=0,b=0,d=0,e=0;uint8_t params[4];
                int n=sscanf(line+7,"%x %x %x %x %x",&c,&a,&b,&d,&e);
                params[0]=a;params[1]=b;params[2]=d;params[3]=e;
                if(n>0) {cmd(c,params,n-1);respond("OK\n");}else respond("ERR lcdcmd\n");
            } else if(!strcmp(line,"LCDID")) {
                char s[80];snprintf(s,sizeof(s),"LCDID %08lx\n",(unsigned long)espd_lcd_id());respond(s);
            } else if(!strcmp(line,"TOUCHRAW")) {
                char s[100];uint8_t d[7]={0},vendor=0,chip=0;
                touch_read(0,d,7);touch_read(0xa8,&vendor,1);touch_read(0xa3,&chip,1);
                snprintf(s,sizeof(s),"TOUCHRAW %02x %02x %02x %02x %02x %02x %02x VENDOR %02x CHIP %02x\n",d[0],d[1],d[2],d[3],d[4],d[5],d[6],vendor,chip);respond(s);
            } else if(!strcmp(line,"STATUS")) {
                char status[256];
                snprintf(status,sizeof(status),"STATUS {\"sweeps\":%u,\"failures\":%u,\"touch\":%s,\"touch_x\":%d,\"touch_y\":%d,\"view\":%u,\"gain\":%d,\"heap\":%u,\"uptime_s\":%u}\n",sweeps,failures,touch_ok?"true":"false",last_touch_x,last_touch_y,view,gain,(unsigned)esp_get_free_heap_size(),(unsigned)((esp_timer_get_time()-started)/1000000));
                respond(status);
            } else if(!strcmp(line,"RELEASE")) respond("OK\n");
            else if(!strcmp(line,"PAUSE")) { paused=true;respond("OK\n"); }
            else if(!strcmp(line,"RUN")) { paused=false;respond("OK\n"); }
            else if(!strcmp(line,"SCREEN")) {
                respond("SCREEN 480 320 RGB888\n");
                for(int y=0;y<H;y++) {
                    render_row(y);
                    for(int x=0;x<W;x++) {txrow[x*3]=row[x]>>16;txrow[x*3+1]=row[x]>>8;txrow[x*3+2]=row[x];}
                    if(!burst_serial_send(txrow,sizeof(txrow)))break;
                }
            } else command(line);
        }
        touch();
        if(!paused) measure(acquire,radio);
        display();
        fps=1000000.0f/(float)(esp_timer_get_time()-frame_start);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
