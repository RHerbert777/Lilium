// Arquitetura baseada em eventos, todo o codigo fica preso a verificaçoes, tomará decisoes apartir de mudança nessas
// verificaçoes, Porém é necesario definir se trataremos como interupção as alteraçoes, variaveis vão armazenar o estado
// se a verificação encontrar diferença entre o antigo e o novo toma a decisão
//

#include "c_library_v2/common/mavlink.h"
#include <power.h>
#include <code/inc/common.h>

#define UART_PORTA    "/dev/ttyS1"
#define UART_BAUDRATE B115200

//variavel de inicialização
static uint8_t init = 0;

rc_comando_t rc = {0};

int main(){
    rc_comando_t rc = {0};
    uint64_t ultimo_hb_ms = 0;
    //inicializa a comunicação serial
    while (COMMS_INIT(UART_PORTA, UART_BAUDRATE) == false) {
        sleep(1);
    }
    
    //handshake pre-voo, espera o sinal do controle remoto
    //uint64_t ultimo_hb = 0;
    while (COMMS_IS_SIGNAL_LOST()) {
        COMMS_UPDATE(&rc);

        uint64_t agora = TIMER_NOW_MS();
        if (agora - ultimo_hb_ms >= 1000) {
            COMMS_SEND_HEARTBEAT(MAV_STATE_STANDBY);
            ultimo_hb_ms = agora;
        }

        usleep(20000);
    }

    COMMS_INIT(UART_PORTA, UART_BAUDRATE);

    while (1){
        COMMS_UPDATE(&rc);
        
        if (COMMS_IS_SIGNAL_LOST()) {
            RETURN_HOME(); //sinal se perdeu retornar para casa
        }else{
            //VOO Normal - continua pid
        }
        
    }
    return 0;
}