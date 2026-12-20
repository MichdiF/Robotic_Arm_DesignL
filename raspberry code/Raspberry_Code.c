#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include <stdio.h>
#include <string.h>


int main() {
    //outputs pins
        //serwo
    const uint Serwo_PIN_1 = 15;
    const uint Serwo_PIN_2 = 16;
    const uint Serwo_PIN_3 = 18;
    const uint Serwo_PIN_4 = 20;
    const uint Serwo_PIN_5 = 22;
        //motor
    const uint Motor_Dir_Pin = 13;
    const uint Motor_Step_Pin = 14;

        //Testing purpose
    const uint Board_Diode_PIN = 25;

        //motor data
    const float StepAngle = 1.8f; 


    int PIN_1_angle = 18;
    int PIN_2_angle = 0;
    int PIN_3_angle = 0;
    int PIN_4_angle = 0;
    int PIN_5_angle = 0;

    uint32_t PIN_1_Duty_Percent = 0, PIN_2_Duty_Percent = 0, PIN_3_Duty_Percent = 0,
         PIN_4_Duty_Percent = 0, PIN_5_Duty_Percent = 0;


    float Motor_angle = 0;
    int Motor_angle_required = 180;
    bool Do_step = false;
    bool signal  = false;

    //frequency (hz)
    uint16_t frequency = 60;

    //configuration
    gpio_init(Motor_Dir_Pin);
    gpio_set_dir(Motor_Dir_Pin, GPIO_OUT);
    gpio_init(Motor_Step_Pin);
    gpio_set_dir(Motor_Step_Pin, GPIO_OUT);
    //Testing purpose
    gpio_init(Board_Diode_PIN);
    gpio_set_dir(Board_Diode_PIN, GPIO_OUT);

    gpio_set_function(Serwo_PIN_1, GPIO_FUNC_PWM);
    gpio_set_function(Serwo_PIN_2, GPIO_FUNC_PWM);
    gpio_set_function(Serwo_PIN_3, GPIO_FUNC_PWM);
    gpio_set_function(Serwo_PIN_4, GPIO_FUNC_PWM);
    gpio_set_function(Serwo_PIN_5, GPIO_FUNC_PWM);

    uint slice1 = pwm_gpio_to_slice_num(Serwo_PIN_1);
    uint slice2 = pwm_gpio_to_slice_num(Serwo_PIN_2);
    uint slice3 = pwm_gpio_to_slice_num(Serwo_PIN_3);
    uint slice4 = pwm_gpio_to_slice_num(Serwo_PIN_4);
    uint slice5 = pwm_gpio_to_slice_num(Serwo_PIN_5);


    uint32_t ClockFreq = 125000000;
    uint16_t divider = 64;
    uint32_t counterMax = ClockFreq/(divider*frequency) - 1;


    pwm_set_clkdiv(slice1, divider);
    pwm_set_wrap(slice1, counterMax);

    pwm_set_clkdiv(slice2, divider);
    pwm_set_wrap(slice2, counterMax);

    pwm_set_clkdiv(slice3, divider);
    pwm_set_wrap(slice3, counterMax);

    pwm_set_clkdiv(slice4, divider);
    pwm_set_wrap(slice4, counterMax);

    pwm_set_clkdiv(slice5, divider);
    pwm_set_wrap(slice5, counterMax);


    //start generating pwm
    pwm_set_enabled(slice1, true);
    pwm_set_enabled(slice2, true);
    pwm_set_enabled(slice3, true);
    pwm_set_enabled(slice4, true);
    pwm_set_enabled(slice5, true);

    //activate USB communication
    stdio_init_all();
  
    //buffer for data from USB
    char buffer[128];
    int rx_len = 0;



    int Motor_counter =10;
    uint Motor_counterMax = 10;

    while (true) {
    Motor_counter--;
    //read data from USB
        


   int c;
    while ((c = getchar_timeout_us(0)) != PICO_ERROR_TIMEOUT) {
        if (c == '\r' || c == '\n') {
            if (rx_len > 0) {
                buffer[rx_len] = '\0';
                sscanf(buffer, "%d,%d,%d,%d,%d,%d",&Motor_angle_required, &PIN_1_angle,
                     &PIN_2_angle, &PIN_3_angle, &PIN_4_angle, &PIN_5_angle );
                rx_len = 0;
            }
        } else if (rx_len < (int)sizeof(buffer) - 1) {
            buffer[rx_len++] = (char)c;
        } else {
            rx_len = 0;   // za dluga linia - odrzuc
        }
    }

    Do_step = false;
    float diff = (float)Motor_angle_required - Motor_angle;
    if (diff >= StepAngle * 0.5f || diff <= -StepAngle * 0.5f) {
        Do_step = true;
        if  (Motor_angle <= Motor_angle_required) {
            gpio_put(Motor_Dir_Pin, 0);

        }
        else {
            gpio_put(Motor_Dir_Pin, 1);

            
        }

    }

    if(Motor_counter <= 0 && Do_step == true) {


        signal = !signal;

        gpio_put(Motor_Step_Pin, signal);
        //Testing purpose
        gpio_put(Board_Diode_PIN, signal);

        if (signal == 0 && Motor_angle - Motor_angle_required < 0) {
            Motor_angle += StepAngle;

        }
        else if (signal == 0 && Motor_angle - Motor_angle_required > 0) {
            Motor_angle -= StepAngle;
        }

    }
    if(Motor_counter <= 0) {
        Motor_counter = Motor_counterMax;
    }


    //TODO add calculation of duty value specified to each servo
    PIN_1_Duty_Percent = 3 + (PIN_1_angle * 12) / 180;
    PIN_2_Duty_Percent = 3 + (PIN_2_angle * 12) / 180;
    PIN_3_Duty_Percent = 3 + (PIN_3_angle * 12) / 180;
    PIN_4_Duty_Percent = 3 + (PIN_4_angle * 12) / 180;
    PIN_5_Duty_Percent = 3 + (PIN_5_angle * 12) / 180;


    uint16_t PIN_1_Duty_Value = counterMax * PIN_1_Duty_Percent/100;
    uint16_t PIN_2_Duty_Value = counterMax * PIN_2_Duty_Percent/100;
    uint16_t PIN_3_Duty_Value = counterMax * PIN_3_Duty_Percent/100;
    uint16_t PIN_4_Duty_Value = counterMax * PIN_4_Duty_Percent/100;
    uint16_t PIN_5_Duty_Value = counterMax * PIN_5_Duty_Percent/100;


    pwm_set_gpio_level(Serwo_PIN_1, PIN_1_Duty_Value);
    pwm_set_gpio_level(Serwo_PIN_2, PIN_2_Duty_Value);
    pwm_set_gpio_level(Serwo_PIN_3, PIN_3_Duty_Value);
    pwm_set_gpio_level(Serwo_PIN_4, PIN_4_Duty_Value);
    pwm_set_gpio_level(Serwo_PIN_5, PIN_5_Duty_Value);

    sleep_ms(3);







    }
}
