#include "e840.h"
#include "stdio.h"
#include "string.h"
#include "delay.h"
#include "stdarg.h"

uint8_t e840_rx_buf[E840_RX_BUF_SIZE];
uint8_t e840_tx_buf[E840_TX_BUF_SIZE];
uint16_t e840_cnt = 0, e840_cntPre = 0;

UART_HandleTypeDef e840_handle = {0};
void e840_uart_init(uint32_t baudrate)
{
    e840_handle.Instance = USART2;
    e840_handle.Init.BaudRate = baudrate;
    e840_handle.Init.WordLength = UART_WORDLENGTH_8B;
    e840_handle.Init.StopBits = UART_STOPBITS_1;
    e840_handle.Init.Parity = UART_PARITY_NONE;
    e840_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    e840_handle.Init.Mode = UART_MODE_TX_RX;
    HAL_UART_Init(&e840_handle);
}

void USART2_IRQHandler(void)
{
    uint8_t receive_data = 0;
    if(__HAL_UART_GET_FLAG(&e840_handle, UART_FLAG_RXNE) != RESET)
    {
        if(e840_cnt >= sizeof(e840_rx_buf))
            e840_cnt = 0;
        HAL_UART_Receive(&e840_handle, &receive_data, 1, 1000);
        e840_rx_buf[e840_cnt++] = receive_data;
        //uart1_cnt++;
        //HAL_UART_Transmit(&uart1_handle, &receive_data, 1, 1000);
    }
}

uint8_t e840_wait_receive(void)
{
    if(e840_cnt == 0)
        return E840_ERROR;
    
    if(e840_cnt == e840_cntPre)
    {
        e840_cnt = 0;
        return E840_EOK;
    }
    
    e840_cntPre = e840_cnt;
    return E840_ERROR;
}

void e840_rx_clear(void)
{
    memset(e840_rx_buf, 0, sizeof(e840_rx_buf));
    e840_cnt = 0;
}

uint16_t e840_receive_data(char *recv_data)
{
    if(e840_wait_receive() == E840_EOK)
    {
        printf("e840 recv: %s\r\n", e840_rx_buf);
        memcpy(recv_data, e840_rx_buf, strlen((const char *)e840_rx_buf));
        e840_rx_clear();
        return strlen((const char *)recv_data);
    }
    
    return 0;
}

void e840_send_data(char *fmt, ...)
{
    va_list ap;
    uint16_t len;
    
    va_start(ap, fmt);
    vsprintf((char *)e840_tx_buf, fmt, ap);
    va_end(ap);
    
    len = strlen((const char *)e840_tx_buf);
    HAL_UART_Transmit(&e840_handle, e840_tx_buf, len, 100);
}

void e840_init(uint32_t baudrate)
{
    e840_uart_init(baudrate);
}

void e840_test(void)
{
    e840_send_data("this is from esp8266\r\n");
//    esp8266_receive_data();
}
