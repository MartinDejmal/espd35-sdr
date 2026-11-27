#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void espd_lcd_init(void);
void espd_lcd_row(int y,const uint32_t *rgb);
void espd_lcd_cmd(uint8_t c,const uint8_t *params,int n);
uint32_t espd_lcd_id(void);
#ifdef __cplusplus
}
#endif
