#include <math.h>
// Lucky Little Lottery: POOM hardware. Pin map and screen setup follow the POOM firmware (MIT, (c) 2026 THE POOM).
#include "hw.h"
#include <string.h>
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "driver/rmt_tx.h"
#include "driver/ledc.h"
#include "driver/temperature_sensor.h"
#include "esp_timer.h"
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include "heap_memory_layout.h"

// The POOM's Left + A + B exit watcher lives at the top of LP RAM while a game slot app runs.
// Keep our heap out of it so the watcher always keeps working.
SOC_RESERVE_MEMORY_REGION(0x50003E00, 0x50003FC0, poom_exit_watcher);

static i2c_master_dev_handle_t s_oled;
static uint8_t s_sent[1024];
static bool s_sent_valid;

static i2c_master_bus_handle_t s_bus;static bool s_fast=true;
// The screen runs at 400 kHz, the SH1106's own rated speed. If it ever errors there, drop back to the POOM firmware's 100 kHz for good.
static void oled_slow(void){if(!s_fast)return;s_fast=false;i2c_master_bus_rm_device(s_oled);
    i2c_device_config_t dc={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=0x3C,.scl_speed_hz=100000};i2c_master_bus_add_device(s_bus,&dc,&s_oled);s_sent_valid=false;}
static void oled_tx(const uint8_t *b,int n){if(i2c_master_transmit(s_oled,b,n,100)!=ESP_OK&&s_fast){oled_slow();i2c_master_transmit(s_oled,b,n,100);}}
bool oled_fast(void){return s_fast;}
static void oled_cmds(const uint8_t *c, int n){uint8_t b[32];b[0]=0x00;memcpy(b+1,c,n);oled_tx(b,n+1);}
static void oled_init(void){
    i2c_master_bus_config_t bc={.i2c_port=0,.sda_io_num=PIN_SDA,.scl_io_num=PIN_SCL,.clk_source=I2C_CLK_SRC_DEFAULT,.glitch_ignore_cnt=7,.flags.enable_internal_pullup=true};
    i2c_new_master_bus(&bc,&s_bus);
    i2c_device_config_t dc={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=0x3C,.scl_speed_hz=400000};
    i2c_master_bus_add_device(s_bus,&dc,&s_oled);
    static const uint8_t init[]={0xAE,0xA8,0x3F,0xD3,0x00,0x40,0xA1,0xC8,0xD5,0x80,0xDA,0x12,0x81,0xFF,0xA4,0xDB,0x40,0x20,0x02,0x00,0x10,0x8D,0x14,0x2E,0xA6,0xAF};
    oled_cmds(init,sizeof init);
}
void oled_contrast(uint8_t c){uint8_t m[2]={0x81,c};oled_cmds(m,2);}
void oled_power(bool on){uint8_t m[1]={on?0xAF:0xAE};oled_cmds(m,1);}
void oled_flush(const uint8_t fb[1024]){
    for(int p=0;p<8;p++){
        const uint8_t *row=fb+p*128;
        if(s_sent_valid&&!memcmp(row,s_sent+p*128,128))continue;   // only pages that changed
        uint8_t pos[3]={(uint8_t)(0xB0|p),0x02,0x10};                // SH1106: columns start at 2
        oled_cmds(pos,3);
        uint8_t d[129];d[0]=0x40;memcpy(d+1,row,128);oled_tx(d,129);
        memcpy(s_sent+p*128,row,128);
    }
    s_sent_valid=true;
}

// ---------------- buttons (active low, like the POOM's button driver)
static const int BTN_PINS[6]={PIN_UP,PIN_DOWN,PIN_LEFT,PIN_RIGHT,PIN_A,PIN_B};
uint8_t buttons(void){uint8_t m=0;for(int i=0;i<6;i++)if(!gpio_get_level(BTN_PINS[i]))m|=1<<i;return m;}

// ---------------- the 9 lights (WS2812, GRB)
static rmt_channel_handle_t s_rmt;static rmt_encoder_handle_t s_enc;
static void leds_init(void){
    rmt_tx_channel_config_t tc={.gpio_num=PIN_LEDS,.clk_src=RMT_CLK_SRC_DEFAULT,.resolution_hz=10000000,.mem_block_symbols=48,.trans_queue_depth=2};
    rmt_new_tx_channel(&tc,&s_rmt);
    rmt_bytes_encoder_config_t ec={.bit0={.level0=1,.duration0=3,.level1=0,.duration1=9},.bit1={.level0=1,.duration0=9,.level1=0,.duration1=3},.flags.msb_first=1};
    rmt_new_bytes_encoder(&ec,&s_enc);rmt_enable(s_rmt);
}
void leds_show(const uint8_t rgb[NUM_LEDS][3]){
    static uint8_t buf[NUM_LEDS*3];
    if(rmt_tx_wait_all_done(s_rmt,0)!=ESP_OK)return;   // still sending the last frame
    static uint8_t acc[NUM_LEDS][3];
    for(int i=0;i<NUM_LEDS;i++){   // capped at a quarter of full power: less current, less heat near the battery
        uint8_t o[3];for(int c=0;c<3;c++){int v=rgb[i][c]+acc[i][c];o[c]=v>>2;acc[i][c]=v&3;}   // the quarter left over carries to the next update, so dim fades are smooth
        buf[i*3]=o[1];buf[i*3+1]=o[0];buf[i*3+2]=o[2];
    }
    static uint8_t sent[NUM_LEDS*3];static bool have;
    if(have&&!memcmp(sent,buf,sizeof buf))return;   // the same colours as last time: nothing to send
    memcpy(sent,buf,sizeof buf);have=true;
    rmt_transmit_config_t t={.loop_count=0};rmt_transmit(s_rmt,s_enc,buf,sizeof buf,&t);
}

#define TS_LO (0-10)
#define TS_HI 80
// ---------------- buzzer
static int64_t s_tone_end;static esp_timer_handle_t s_tone_t;
static void quiet(void){ledc_set_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0,0);ledc_update_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0);}
static void tone_off(void *a){s_tone_end=0;quiet();}   // its own timer ends every note on time, even if the app is busy (joining Wi-Fi, say)
static void buzzer_init(void){
    ledc_timer_config_t t={.speed_mode=LEDC_LOW_SPEED_MODE,.timer_num=LEDC_TIMER_0,.duty_resolution=LEDC_TIMER_10_BIT,.freq_hz=2000,.clk_cfg=LEDC_AUTO_CLK};ledc_timer_config(&t);
    ledc_channel_config_t c={.gpio_num=PIN_BUZZER,.speed_mode=LEDC_LOW_SPEED_MODE,.channel=LEDC_CHANNEL_0,.timer_sel=LEDC_TIMER_0,.duty=0};ledc_channel_config(&c);
    esp_timer_create_args_t ta={.callback=tone_off,.name="tone"};esp_timer_create(&ta,&s_tone_t);
}
void tone(int hz,int ms){
    if(s_tone_t)esp_timer_stop(s_tone_t);
    if(hz<=0){s_tone_end=0;quiet();return;}
    ledc_set_freq(LEDC_LOW_SPEED_MODE,LEDC_TIMER_0,hz);ledc_set_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0,176);ledc_update_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0);   // 176 of 1024: a notch quieter than before
    s_tone_end=esp_timer_get_time()+ms*1000LL;if(s_tone_t)esp_timer_start_once(s_tone_t,ms*1000ULL);
}
void tone_hold(int ms){s_tone_end=esp_timer_get_time()+ms*1000LL;if(s_tone_t){esp_timer_stop(s_tone_t);esp_timer_start_once(s_tone_t,ms*1000ULL);}}
void buzzer_tick(void){if(s_tone_end&&esp_timer_get_time()>s_tone_end){s_tone_end=0;tone(0,0);}}

// ---------------- chip temperature + hardware alarm
static temperature_sensor_handle_t s_ts;static volatile bool s_alarm;
static bool IRAM_ATTR on_hot(temperature_sensor_handle_t t,const temperature_sensor_threshold_event_data_t *e,void *u){s_alarm=true;return false;}
static void temp_init(void){
    temperature_sensor_config_t c=TEMPERATURE_SENSOR_CONFIG_DEFAULT(TS_LO,TS_HI);   // the sensor's most accurate setting (within 1 C), up past the 75 C heat stop
    if(temperature_sensor_install(&c,&s_ts)!=ESP_OK){s_ts=NULL;return;}
    temperature_sensor_abs_threshold_config_t th={.high_threshold=75,.low_threshold=-30};
    temperature_sensor_set_absolute_threshold(s_ts,&th);
    temperature_sensor_event_callbacks_t cb={.on_threshold=on_hot};temperature_sensor_register_callbacks(s_ts,&cb,NULL);
    temperature_sensor_enable(s_ts);
}
float chip_temp(void){float t=0;if(!s_ts||temperature_sensor_get_celsius(s_ts,&t)!=ESP_OK)return NAN;return t;} // NAN: unreadable, which the heat guard treats as hot
bool heat_alarm(void){bool a=s_alarm;s_alarm=false;return a;}

void hw_init(void){
    gpio_config_t g={.mode=GPIO_MODE_INPUT,.pull_up_en=GPIO_PULLUP_ENABLE};
    for(int i=0;i<6;i++){g.pin_bit_mask=1ULL<<BTN_PINS[i];gpio_config(&g);}
    oled_init();leds_init();buzzer_init();temp_init();
}

// ---------------- SD card backup (1.0.3): a copy of the setup and records, in the same folder as the Arduboy games' saves
// Pins from the POOM's bsp_pong.h (ESP32-C5). Nothing here runs while hashing: only when the app saves.
#define SD_MISO 8
#define SD_MOSI 4
#define SD_CLK  6
#define SD_CS   5
#define SD_ROOT "/sdcard"
#define SD_DIR  SD_ROOT "/jaychugstein/saves"
#define SD_FILE SD_DIR "/LuckyLittleLottery.sav"
static bool s_sd_ok;static int64_t s_sd_try=-1;static sdmmc_card_t *s_card;
static bool sd_up(void){
    if(s_sd_ok)return true;
    if(s_sd_try>=0)return false;   // the card is looked for once, when the app opens: no waiting on a missing card while mining
    s_sd_try=esp_timer_get_time();
    sdmmc_host_t host=SDSPI_HOST_DEFAULT();
    spi_bus_config_t bus={.mosi_io_num=SD_MOSI,.miso_io_num=SD_MISO,.sclk_io_num=SD_CLK,.quadwp_io_num=-1,.quadhd_io_num=-1,.max_transfer_sz=4000};
    esp_err_t e=spi_bus_initialize(host.slot,&bus,SPI_DMA_CH_AUTO);if(e!=ESP_OK&&e!=ESP_ERR_INVALID_STATE)return false;
    sdspi_device_config_t slot=SDSPI_DEVICE_CONFIG_DEFAULT();slot.gpio_cs=SD_CS;slot.host_id=host.slot;
    esp_vfs_fat_sdmmc_mount_config_t mc={.format_if_mount_failed=false,.max_files=2,.allocation_unit_size=16*1024};   // never formats a card
    if(esp_vfs_fat_sdspi_mount(SD_ROOT,&host,&slot,&mc,&s_card)!=ESP_OK){spi_bus_free(host.slot);return false;}
    mkdir(SD_ROOT "/jaychugstein",0777);mkdir(SD_DIR,0777);
    s_sd_ok=true;return true;
}
static uint32_t crc32b(const uint8_t *p,size_t n){uint32_t c=0xffffffff;for(size_t i=0;i<n;i++){c^=p[i];for(int k=0;k<8;k++)c=c&1?(c>>1)^0xedb88320:c>>1;}return ~c;}
#define BK_MAGIC 0x4c4c4c42   // "BLLL"
bool sd_backup_write(const void *d,size_t n){
    if(!sd_up())return false;
    uint32_t head[2]={BK_MAGIC,(uint32_t)n},crc=crc32b(d,n);
    FILE *f=fopen(SD_FILE ".new","wb");if(!f){s_sd_ok=false;return false;}   // a card pulled out: mount again next time
    bool ok=fwrite(head,1,8,f)==8&&fwrite(d,1,n,f)==n&&fwrite(&crc,1,4,f)==4;ok=(fflush(f)==0)&&ok;fsync(fileno(f));fclose(f);
    if(!ok){remove(SD_FILE ".new");return false;}
    remove(SD_FILE);return rename(SD_FILE ".new",SD_FILE)==0;
}
int sd_backup_read(void *d,size_t max){
    if(!sd_up())return -1;
    FILE *f=fopen(SD_FILE,"rb");if(!f)f=fopen(SD_FILE ".new","rb");if(!f)return -1;   // .new: switched off between the two steps of a save
    uint32_t head[2],crc=0;int r=-1;
    if(fread(head,1,8,f)==8&&head[0]==BK_MAGIC&&head[1]<=max&&fread(d,1,head[1],f)==head[1]&&fread(&crc,1,4,f)==4&&crc==crc32b(d,head[1]))r=(int)head[1];
    fclose(f);return r;
}
void sd_backup_erase(void){if(sd_up()){remove(SD_FILE);remove(SD_FILE ".new");}}
