#include <code/inc/common.h>
#include <code/inc/power.h>
static const servo_config_t servos[SERVO_QTD] = {
    [SERVO_AILERON_ESQ] = {
        .canal_pwm    = PWM_CANAL_SERVO_1,
        .pulso_min    = NEEBRC_SERVO_PULSO_MIN,
        .pulso_max    = NEEBRC_SERVO_PULSO_MAX,
        .pulso_center = (NEEBRC_SERVO_PULSO_MAX + NEEBRC_SERVO_PULSO_MIN)/2,
        .trim_ns      = 0,
        .inverter     = false
    },
    [SERVO_AILERON_DIR] = {
        .canal_pwm    = PWM_CANAL_SERVO_2,
        .pulso_min    = NEEBRC_SERVO_PULSO_MIN,
        .pulso_max    = NEEBRC_SERVO_PULSO_MAX,
        .pulso_center = (NEEBRC_SERVO_PULSO_MAX + NEEBRC_SERVO_PULSO_MIN)/2,
        .trim_ns      = 0,  // Ajuste fino só da asa direita
        .inverter     = false  // Espelhado, se necessário
    },
        [SERVO_VTAIL_ESQ] = {
        .canal_pwm    = PWM_CANAL_SERVO_3,
        .pulso_min    = MG996R_SERVO_PULSO_MIN,
        .pulso_max    = MG996R_SERVO_PULSO_MAX,
        .pulso_center = (MG996R_SERVO_PULSO_MAX + MG996R_SERVO_PULSO_MIN) / 2,
        .trim_ns      = 0,
        .inverter     = false
    },
    [SERVO_VTAIL_DIR] = {
        .canal_pwm    = PWM_CANAL_SERVO_4,
        .pulso_min    = MG996R_SERVO_PULSO_MIN,
        .pulso_max    = MG996R_SERVO_PULSO_MAX,
        .pulso_center = (MG996R_SERVO_PULSO_MAX + MG996R_SERVO_PULSO_MIN) / 2,
        .trim_ns      = 0,
        .inverter     = false
    }
};

//escreve no arquivo aberto o duty_cycle
//!ignorar 
static erro_t pwm_write_duty(servo_id_t id, uint32_t duty_ns) {
    char buf[16];
    int len = snprintf(buf, sizeof(buf), "%u", duty_ns);

    //if (pwrite(pwm_fds[id], buf, len, 0) != len) {
    //    return ERRO_FAIL;
    //}
    return ERRO_OK;
}

erro_t SERVO_SET_POSICAO(servo_id_t id, float comando){
    //Validar id
    if (id >= SERVO_QTD) return ERRO_PARAMETRO_INVALIDO;
    
    //Aponta direção servo 
    const servo_config_t *cfg = &servos[id];

    //Trava evitar overflow pid
    if (comando < -1.0) comando = -1.0;
    if (comando >  1.0) comando =  1.0;
    
    //inversão se tiver variavel de inversão
    if (cfg->inverter == true) comando = -comando;

    int32_t half_range = (cfg->pulso_max - cfg->pulso_min) / 2;
    int32_t duty_ns    = (cfg->pulso_center + cfg->trim_ns) + (int32_t)(comando * half_range);
    
    if (duty_ns < cfg->pulso_min) duty_ns = cfg->pulso_min;
    if (duty_ns > cfg->pulso_max) duty_ns = cfg->pulso_max;
    
    //continuar em escrever arquivo
    
}