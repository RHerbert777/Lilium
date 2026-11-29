// Arquitetura baseada em eventos, todo o codigo fica preso a verificaçoes, tomará decisoes apartir de mudança nessas
// verificaçoes, Porém é necesario definir se trataremos como interupção as alteraçoes, variaveis vão armazenar o estado
// se a verificação encontrar diferença entre o antigo e o novo toma a decisão
//

#include "c_library_v2/common/mavlink.h"
#include <power.h>

//Função de inicialização e configuração inicial
void INIT_VANT(){

}

int main(){
    
    int file;
    //Variaveis de verificação
    uint8_t power_verf = 0;

    printf("Iniciando cheklist\n");
    void checklist();

    while (1){

        
    }
    return 0;
}