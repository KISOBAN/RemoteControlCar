/*#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "event_groups.h"
#include "queue.h"
#include "semphr.h"
*/
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "hardware/pwm.h"
#include "hardware/i2c.h"
#include "pico/binary_info.h"
#include "ssd1306/ssd1306.h"

#include <stdlib.h>
#include <stdbool.h>


#define SDA 0
#define SCL 1

volatile bool trafficflag = false;


const int bi = 6;
const int fi = 7;
const int pwmpin = 7;

// group of interrupts ("events") and there corresponding bits
//EventGroupHandle_t GroupEventHandle_t;
//EventBits_t buttonpress = (1 << 0);

// set the bits within the ISR HANDLER
void set_button_handler(uint gpio, uint32_t event_mask){
       // xEventGroupSetBitsFromISR(
            //                    GroupEventHandle_t,   /* The event group being updated. */
           //                     buttonpress, /* The bits being set. */
           //                     pdFALSE );
}


void pwm_set_freq_duty(uint gpio, float freq){

    gpio_set_function(gpio, GPIO_FUNC_PWM);    
    uint slice_num = pwm_gpio_to_slice_num(gpio);
    uint channel = pwm_gpio_to_channel(gpio);
    float clock_freq = 150000000.0f; // Pico's default clock frequency
    float divider = clock_freq/(freq*65536);
    //int remainder = (int)divider % 16;
    pwm_set_clkdiv(slice_num, divider); // setting a frequency of 50Hz
    
    pwm_set_wrap(slice_num, 65535); // 16-bit resolution (0-65535)
    pwm_set_enabled(slice_num,true);
    }


void initDisplay(void) {
    i2c_init(i2c0, 400000); // default i2c bus
    gpio_set_function(SDA, GPIO_FUNC_I2C);
    gpio_set_function(SCL, GPIO_FUNC_I2C);
    gpio_pull_up(SDA); // i2c is open drain so pull up resistors are needed
    gpio_pull_up(SCL);
    bi_decl(bi_2pins_with_func(SDA, SCL, GPIO_FUNC_I2C));
    bi_decl(bi_program_description("SSD1306 OLED driver I2C example for the Raspberry Pi Pico"));
    
    SSD1306_init();
    
    struct render_area frame_area = {
        start_col: 0,
        end_col : SSD1306_WIDTH - 1,
        start_page : 0,
        end_page : SSD1306_NUM_PAGES - 1
        };

    calc_render_area_buflen(&frame_area);

    // zero the entire display
    uint8_t buf[SSD1306_BUF_LEN];
    memset(buf, 0, SSD1306_BUF_LEN);
    render(buf, &frame_area);

    // intro sequence: flash the screen 3 times
    for (int i = 0; i < 3; i++) {
        SSD1306_send_cmd(SSD1306_SET_ALL_ON);    // Set all pixels on
        sleep_ms(1000);
        SSD1306_send_cmd(SSD1306_SET_ENTIRE_ON); // go back to following RAM for pixel state
        sleep_ms(1000);
    }
  char *text[] = {
        "A long time ago",
        "  on an OLED ",
        "   display",
        " far far away",
        "Lived a small",
        "red raspberry",
        "by the name of",
        "     PICO"
    };
    int y = 0;
    for (uint i = 0 ;i < count_of(text); i++){
        WriteString(buf, 5, y, text[i]);
        y+=8;
    }    render(buf, &frame_area);
}


int main(){

 /* 
    gpio_init(fi);
    gpio_init(bi);
    gpio_init(pwmpin);
    
    gpio_set_dir(pwmpin, GPIO_OUT);
    gpio_set_dir(bi,GPIO_OUT);
    gpio_set_dir(fi,GPIO_OUT);
    
    
    // Set the duty cycle (0.0 to 1.0)
    // Creates a dynamically allocated Queue that can hold 3 uint32_t data types


  pwm_set_freq_duty(fi, 20000);
  
  while (true){
    
    pwm_set_gpio_level(fi, 0.08*65535);

  //display_setup();
  */
    stdio_init_all();

    initDisplay();
    


    return 0;
 }

