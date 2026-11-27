"""Update an ESPD running this firmware without touching BOOT pads."""
import argparse,pathlib,time,zlib
import serial
p=argparse.ArgumentParser()
p.add_argument('image',type=pathlib.Path)
p.add_argument('--port',default='COM4')
a=p.parse_args()
data=a.image.read_bytes()
s=serial.Serial(port=None,baudrate=2000000,timeout=10)
s.port=a.port;s.dtr=s.rts=False;s.open()
try:
    s.reset_input_buffer()
    s.write(b'PAUSE\n')
    if s.readline().strip()!=b'OK':raise RuntimeError('PAUSE failed')
    s.write(f'UPDATE {len(data)} {zlib.crc32(data):08x}\n'.encode())
    reply=s.readline().strip()
    if reply!=b'UPDATE READY':raise RuntimeError(reply)
    for offset in range(0,len(data),1024):
        s.write(data[offset:offset+1024])
        reply=s.readline().strip()
        if reply!=b'UPDATE NEXT':raise RuntimeError((offset,reply))
    reply=s.readline().strip()
    if reply!=b'UPDATE DONE':raise RuntimeError(reply)
    # EN is shared with LCD reset on ESPD rev1; esp_restart alone resets the MCU.
    time.sleep(.2)
    s.dtr=False;s.rts=True;time.sleep(.25);s.rts=False
    print('Image checked; ESP32 and LCD have been reset into the updated firmware.')
finally:s.close()
