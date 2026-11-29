#include <comms.h>

#define TIMEOUT_SINAL_MS 1500

static uint64_t ultimo_pacote_ms = 0;

//Descritor de arquivo
static int uart_fd = -1;

//camada de transporte/ recepção
static mavlink_message_t status;
static mavlink_message_t msg;
int chan = MAVLINK_COMM_0;

static void COMMS_FEED_WATCHDOG(void){
    ultimo_pacote_ms = TIME_NOW_MS();
}

bool COMMS_IS_SIGNAL_LOST(void) {
    if (ultimo_pacote_ms == 0) {
        return true;
    }
    return (TIMER_NOW_MS() - ultimo_pacote_ms) > TIMEOUT_SINAL_MS;
}

erro_t COMMS_UPDATE(rc_comando_t *cmd_out){
    uint8_t buf[256];
    
    ssize_t n = read(uart_fd, buf, sizeof(buf));
    if (n <= 0) {
        return ERRO_OK; // Sem dados novos neste ciclo, segue o voo normal
    }
    
    for (ssize_t i = 0; i < n; i++) {
        if (mavlink_parse_char(MAVLINK_COMM_0, buf[i], &msg, &status)) {
            switch (msg.msgid) {
                case MAVLINK_MSG_ID_HEARTBEAT:
                    COMMS_FEED_WATCHDOG();
                    break;
                case MAVLINK_MSG_ID_MANUAL_CONTROL:// Decodifica roll, pitch, yaw, throttle para cmd_out
                    COMMS_FEED_WATCHDOG();
                    
                    break;
                case MAVLINK_MSG_ID_PARAM_SET:
                    COMMS_FEED_WATCHDOG();
                    //permite alterar KP KI E KD do pid pelo Qgroundcontrol
                break;
            }
        }
    }
    return ERRO_OK;
}

//*Tirado de IA verificar
// erro_t COMMS_SEND_ALERTA(uint8_t severidade, const char *texto) {
//     mavlink_message_t msg;
//     uint8_t buf[MAVLINK_MAX_PACKET_LEN];
// 
//     mavlink_msg_statustext_pack(
//         1,                      // ID do sistema (seu avião)
//         MAV_COMP_ID_AUTOPILOT1, // ID do componente (piloto automático)
//         &msg,                   // Struct onde a mensagem será montada
//         severidade,             // Nível (ex: MAV_SEVERITY_CRITICAL)
//         texto,                  // Frase que o QGC vai falar (máx. 50 caracteres)
//         0,                      // id (0 = mensagem simples, sem divisão)
//         0                       // chunk_seq (0 = primeiro e único pedaço)
//     );
// 
//     uint16_t len = mavlink_msg_to_send_buffer(buf, &msg);
// 
//     if (write(uart_fd, buf, len) != len) {
//         return ERRO_FAIL;
//     }
// 
//     return ERRO_OK;
// }