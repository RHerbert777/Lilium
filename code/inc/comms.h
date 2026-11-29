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

// Lê bytes disponíveis da UART, passa no parser do MAVLink e atualiza os comandos
erro_t COMMS_UPDATE(rc_comand_t *cmd_out);

// Empacota e envia telemetria (ex: Heartbeat, temperaturas, atitude)
erro_t COMMS_SEND_HEARTBEAT(void);
erro_t COMMS_SEND_ATTITUDE(float roll, float pitch, float yaw);
#endif