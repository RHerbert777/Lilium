#ifndef COMMS_H
#define COMMS_H

/*
    Cabeçalho da camada de abstração de comunicação serial
*/

#include <code/inc/common.h>

#define MICHAUXII_SYSTEM_ID 1

typedef struct{
    float roll;     // -1.0 a 1.0
    float pitch;    // -1.0 a 1.0
    float yaw;      // -1.0 a 1.0
    float throttle; // 0.0 a 100.0 conferir se é 0 a 100 ou 0 a 1
} rc_comando_t;

// Abre a UART (/dev/tty...) e configura baudrate
erro_t COMMS_INIT(const char *uart_path, uint32_t baudrate);

// Lê bytes disponíveis da UART, passa no parser do MAVLink e retorna a cmd_out as alteraçoes
erro_t COMMS_UPDATE(rc_comando_t *cmd_out);

//Alimenta o watchdog do HEADBEAT interno
static void COMMS_FEED_WATCHDOG(void);

//Verifica se o headbeat não estrapolou os 1,5s
bool COMMS_IS_SIGNAL_LOST(void);

// Empacota e envia dado do heartbeat e sistem status
erro_t COMMS_SEND_HEARTBEAT(uint8_t system_status);
erro_t COMMS_SEND_ATTITUDE(float roll, float pitch, float yaw);

//Empacota e envia dados com o tipo de severidade e flag especifica definida
erro_t COMMS_SEND_ALERTA(uint8_t severidade, const char *texto);
#endif