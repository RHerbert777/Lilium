// Arquitetura baseada em eventos, todo o codigo fica preso a verificaçoes, tomará decisoes apartir de mudança nessas
// verificaçoes, Porém é necesario definir se trataremos como interupção as alteraçoes, variaveis vão armazenar o estado
// se a verificação encontrar diferença entre o antigo e o novo toma a decisão
//

#include "c_library_v2/common/mavlink.h"
#include <power.h>

//Função de inicialização e configuração inicial
void INIT_VANT(){

}
rc_comando_t rc = {0};

int main(){
    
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