#ifndef COMMS_H
#define COMMS_H

/*
    Cabeçalho da camada de abstração de comunicação serial
*/

#include <inc/common.h>

typedef struct{
    float roll;     // -1.0 a 1.0
    float pitch;    // -1.0 a 1.0
    float yaw;      // -1.0 a 1.0
    float throttle; // 0.0 a 100.0 conferir se é 0 a 100 ou 0 a 1
} rc_comand_t;

// Abre a UART (/dev/tty...) e configura baudrate
erro_t COMMS_INIT(const char *uart_path, uint32_t baudrate);


#endif