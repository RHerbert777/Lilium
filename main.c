// Arquitetura baseada em eventos, todo o codigo fica preso a verificaçoes, tomará decisoes apartir de mudança nessas
// verificaçoes, Porém é necesario definir se trataremos como interupção as alteraçoes, variaveis vão armazenar o estado
// se a verificação encontrar diferença entre o antigo e o novo toma a decisão
//

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "common/mavlink.h"

#include <power.h>

uint16_t canais[4] = {};

void processar_dados_mavlink(uint8_t byte){
    // Processar a mensagem MAVLink recebida
    static mavlink_message_t msg;
    static mavlink_status_t status;

}


int main(){
    
    int file;
    //Variaveis de verificação
    uint8_t power_verf = 0;

    printf("Iniciando cheklist\n");
    void checklist();

    while (1){
        //Função retorna ok quando o pacote chegou completo.
        mavlink_parse_char();
        


    }
    return 0;
}