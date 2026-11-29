#ifndef POWER_H
#define POWER_H

/*
    Definição da camada de abstração pid motores e servos
*/ 
#include <inc/common.h>

typedef enum {
    SERVO_AILERON_ESQ = 0,
    SERVO_AILERON_DIR,
    SERVO_VTAIL_ESQ,
    SERVO_VTAIL_DIR,
    SERVO_QTD // Total de servos
} servo_id_t;

typedef struct {
    uint8_t  canal_pwm;
    int32_t  pulso_min;
    int32_t  pulso_max;
    int32_t  pulso_center;
    int32_t  trim_ns;
    bool     inverter;
} servo_config_t;

/* Definições de canais gerais */
#define PWM_CANAL_MOTOR   0
#define PWM_CANAL_SERVO_1 1 //Aerelon Esquerdo 
#define PWM_CANAL_SERVO_2 2 //Aerelon Direito 
#define PWM_CANAL_SERVO_3 3 //Vtail   Esquerdo
#define PWM_CANAL_SERVO_4 4 //Vtail   Direito


/* Definição taxa padrão de frequencia: 20ms (50hz)*/
#define PERIOD            20000000

/* Definição DUTY_CYCLE MAX e MIN NEEBRC */
#define NEEBRC_SERVO_PULSO_MIN   500000    // 0° (500 µs)
#define NEEBRC_SERVO_PULSO_MAX   2500000   // 180° (2500 µs)

/* Definição DUTY_CYCLE MAX e MIN NEEBRC */
#define MG996R_SERVO_PULSO_MIN         1000000   // 1000 µs
#define MG996R_SERVO_PULSO_MAX         2000000   // 2000 µs


/* Definição DUTY_CYCLE MAX e MIN MOTOR*/
//#define MOTOR_PULSO_BASE  1100000
#define MOTOR_PULSO_MIN   1100000
#define MOTOR_PULSO_MAX   1940000


erro_t SERVO_SET_POSICAO(servo_id_t id, float comando);



//    /* ============================================================================
//    * Descrição: camada de abstração pid para o hardwere servos
//    * Recebe: -1.0 min e 1.0 max
//    * Retorna: erro_t
//    ===============================================================================*/
//    erro_t MG996R_SET_POSICAO(float comando);
//
//    /* ============================================================================
//    * Descrição: camada de abstração pid para o hardwere servos
//    * Recebe: -1.0 min e 1.0 max
//    * Retorna: eroo_t
//    ===============================================================================*/
//    erro_t NEEBRC_SET_POSICAO(float comando);
//
//    /* ============================================================================
//    * Descrição: Seta a potencia do motor
//    * Recebe: 0.0 desligado e 100.0 max
//    * Retorna: erro_t
//    ===============================================================================*/
//    //! NOTA: o motor ainda tem mais uma camada de abstração para travar o eixo do motor
//    //! quando receber 0.0
//    erro_t MOTOR_SET_POWER(uint32_t potencia);

#endif