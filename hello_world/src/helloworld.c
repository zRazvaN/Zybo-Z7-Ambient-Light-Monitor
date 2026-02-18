#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "xil_printf.h"
#include "xparameters.h"
#include "xspips.h"
#include "xuartps.h"
#include "sleep.h"

// ID-urile hardcodate la 0
#define SPI_DEVICE_ID 0
#define UART_DEVICE_ID 0

XSpiPs SpiInstance;
XUartPs EspUart;
u8 SpiSend[2], SpiRecv[2];

int InitSPI() {
    int Status;
    XSpiPs_Config *SpiConfig;

    SpiConfig = XSpiPs_LookupConfig(SPI_DEVICE_ID);
    if (!SpiConfig) return XST_FAILURE;

    Status = XSpiPs_CfgInitialize(&SpiInstance, SpiConfig, SpiConfig->BaseAddress);
    if (Status != XST_SUCCESS) return XST_FAILURE;

    XSpiPs_SetOptions(&SpiInstance, XSPIPS_MASTER_OPTION | XSPIPS_FORCE_SSELECT_OPTION);
    XSpiPs_SetClkPrescaler(&SpiInstance, XSPIPS_CLK_PRESCALE_64);
    XSpiPs_SetSlaveSelect(&SpiInstance, 0x00);
    
    return XST_SUCCESS;
}

int ALS_GetLight() {
    int light;
    SpiSend[0] = 0x00; 
    SpiSend[1] = 0x00;
    
    XSpiPs_SetSlaveSelect(&SpiInstance, 0x00);
    XSpiPs_PolledTransfer(&SpiInstance, SpiSend, SpiRecv, 2);
    
    light = (SpiRecv[0] << 8) | SpiRecv[1];
    return light >> 4;
}

void ESP_Send(char *str) {
    while (*str) {
        XUartPs_SendByte(EspUart.Config.BaseAddress, *str);
        str++;
    }
}

int Init_ESP32() {
    int Status;
    XUartPs_Config *Config;

    Config = XUartPs_LookupConfig(UART_DEVICE_ID);
    if (NULL == Config) return XST_FAILURE;

    Status = XUartPs_CfgInitialize(&EspUart, Config, Config->BaseAddress);
    if (Status != XST_SUCCESS) return XST_FAILURE;

    XUartPs_SetBaudRate(&EspUart, 115200);
    XUartPs_SetOperMode(&EspUart, XUARTPS_OPER_MODE_NORMAL);

    print("Configurare ESP32...\r\n");
    ESP_Send("AT+RST\r\n");
    sleep(1); 
    ESP_Send("AT+CWMODE=2\r\n"); // Mod Access Point
    usleep(100000);
    ESP_Send("AT+CIPMUX=1\r\n"); // Conexiuni multiple
    usleep(100000);
    ESP_Send("AT+CIPSERVER=1,80\r\n"); // Server port 80
    usleep(100000);
    
    return XST_SUCCESS;
}

void Check_Web_Requests(int luxVal) {
    if (XUartPs_IsReceiveData(EspUart.Config.BaseAddress)) {
        int max_loop = 100;
        while(XUartPs_IsReceiveData(EspUart.Config.BaseAddress) && max_loop > 0) {
            XUartPs_RecvByte(EspUart.Config.BaseAddress);
            max_loop--;
        }

        char htmlBody[200];
        char sendCmd[50];

        sprintf(htmlBody, 
            "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
            "<html><head><meta http-equiv='refresh' content='2'></head>"
            "<body><h1>Senzor: %d</h1></body></html>", 
            luxVal);

        sprintf(sendCmd, "AT+CIPSEND=0,%d\r\n", strlen(htmlBody));
        ESP_Send(sendCmd);
        usleep(50000); 

        ESP_Send(htmlBody);
        usleep(100000);

        ESP_Send("AT+CIPCLOSE=0\r\n");
    }
}

int main() {
    init_platform();
    
    print("\r\nSTART SISTEM MONITORIZARE v2\r\n");

    if (InitSPI() != XST_SUCCESS) {
        print("Eroare Init SPI\r\n");
    } else {
        print("SPI OK.\r\n");
    }

    if (Init_ESP32() != XST_SUCCESS) {
        print("Eroare Init ESP32 UART\r\n");
    } else {
        print("ESP32 Configurat. Verifica reteaua Wi-Fi.\r\n");
    }

    int lux;

    while(1) {
        lux = ALS_GetLight();
        
        xil_printf("Senzor: %d\r\n", lux);
        
        Check_Web_Requests(lux);

        usleep(200000); 
    }

    cleanup_platform();
    return 0;
}