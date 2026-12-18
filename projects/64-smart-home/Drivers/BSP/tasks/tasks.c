#include "tasks.h"
#include "stdio.h"
#include "adc.h"
#include "beep.h"
#include "fan.h"
#include "led.h"
#include "bluetooth.h"
#include "voice.h"
#include "dht11.h"
#include "string.h"
#include "onenet.h"

uint32_t task1_cnt = 0;
uint32_t task2_cnt = 0;
uint32_t task3_cnt = 0;

uint8_t task1_flag = 0;
uint8_t task2_flag = 0;
uint8_t task3_flag = 0;

uint16_t adc_value[2] = {0};
uint8_t led_status = 0, voice_status_new = 0, voice_status_old = 0;

void timer_isr(void)
{
    if (task1_cnt < 1)
        task1_cnt++;
    else
    {
        task1_flag = 1;
        task1_cnt = 0;
    }

    if (task2_cnt < 2)
        task2_cnt++;
    else
    {
        task2_flag = 1;
        task2_cnt = 0;
    }
    
    if (task3_cnt < 20)
        task3_cnt++;
    else
    {
        task3_flag = 1;
        task3_cnt = 0;
    }
    
    task_light_control();
    task_gas_alarm();
    task_env_upload();
    
    adc_result_get(adc_value);
//    printf("value1:%.2f, value2:%.2f\r\n", (float)adc_value[0]/4096*3.3, (float)adc_value[1]/4096*3.3);
}

void task_light_control(void)
{
    if(task1_flag == 0)
        return;
    
    task1_flag = 0;
    
    led_status = bt_value_get();
    
    voice_status_new = voice_value_get();
    if(voice_status_old != voice_status_new)
    {
        led_status = voice_status_new;
        voice_status_old = voice_status_new;
    }
    
    switch(led_status)
    {
        case 0:
            led_living_off();
            break;
        
        case 1:
            led_living_low();
            break;
        
        case 2:
            led_living_medium();
            break;
        
        case 3:
            led_living_high();
            break;
        
        case 4:
            led_bedroom_on();
            break;
        
        case 5:
            led_bedroom_off();
            break;
        
        default:
            break;
    }
}

void task_gas_alarm(void)
{
    if(task2_flag == 0)
        return;
    
    task2_flag = 0;
    
    float gas_value = (float)adc_value[0]/4096*3.3;
    printf("燃气值：%.2f\r\n", gas_value);
    if(gas_value > 1.0)
    {
        beep_on();
        fan_on();
    }
    else
    {
        beep_off();
        fan_off();
    }
}

void task_env_upload(void)
{
    if(task3_flag == 0)
        return;
    
    task3_flag = 0;
    
    uint8_t dht11_data[4];
    uint8_t data_send_buf[512];
    
    dht11_read(dht11_data);
    printf("Humidity: %d.%dRH ,", dht11_data[0], dht11_data[1]);
    printf("Temperature: %d.%d C\r\n", dht11_data[2], dht11_data[3]);
    
    float light_value = (float)adc_value[1]/4096*3.3;
    memset(data_send_buf, 0, sizeof(data_send_buf));
    sprintf((char *)data_send_buf, "{\"id\":\"1\",\"version\":\"1.0\",\"params\":{\"CurrentTemperature\":{\"value\":%d.%d},\"RelativeHumidity\":{\"value\":%d.%d},\"LightLuxValue\":{\"value\":%.1f}}}"
        , dht11_data[2], dht11_data[3], dht11_data[0], dht11_data[1], light_value);
    
    mqtt_publish_data(POST_TOPIC, (char *)data_send_buf, 0);
}
