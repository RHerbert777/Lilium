#ifndef POWER_H
#define POWER_H

/*
    Definiçoes do hardware de potência, PWM, GPIO.
*/ 
typedef enum {
    ERRO_OK = 0,
    ERRO_FAIL = -1,
    ERRO_PARAMETRO_INVALIDO = -2
} erro_t;

/* Definições de canais PWM */
#define PWM_CANAL_MOTOR   0
#define PWM_CANAL_SERVO_1 1
#define PWM_CANAL_SERVO_2 2
#define PWM_CANAL_SERVO_3 3
#define PWM_CANAL_SERVO_4 4

/* Definição taxa padrão de frequencia: 20ms (50hz)*/
#define PERIOD            20000000

/* Definição DUTY_CYCLE MAX e MIN NEEBRC */
#define NEEBRC_SERVO_PULSO_BASE  500000    //base soma range
#define NEEBRC_SERVO_PULSO_MIN   500000    // 0° (500 µs)
#define NEEBRC_SERVO_PULSO_MAX   2500000   // 180° (2500 µs)

/* Definição DUTY_CYCLE MAX e MIN NEEBRC */
#define MG996R_SERVO_PULSO_BASE  1000000   //base para soma do range
#define MG996R_SERVO_PULSO_MIN   1000000   // 1000 µs
#define MG996R_SERVO_PULSO_MAX   2000000   // 2000 µs

/* Definição DUTY_CYCLE MAX e MIN MOTOR*/
#define MOTOR_PULSO_BASE  1100000
#define MOTOR_PULSO_MIN   1100000
#define MOTOR_PULSO_MAX   1940000

/* ============================================================================
 * Descrição: altera parametros servo
 * Recebe: range 0 - 1000000
 * Retorna: erro_t
===============================================================================*/
erro_t MG996R_SET_POSICAO(uint32_t range);

/* ============================================================================
 * Descrição: altera parametro servo
 * Recebe: range 0 - 2000000
 * Retorna: eroo_t
===============================================================================*/
erro_t NEEBRC_SET_POSICAO(uint32_t range);

/* ============================================================================
 * Descrição: Seta a potencia do motor
 * Recebe: 0 - 840000
 * Retorna: erro_t
===============================================================================*/
erro_t MOTOR_SET_POWER(uint32_t range);

#endif