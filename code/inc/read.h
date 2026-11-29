#ifndef READ_H
#define READ_H

/* Cabeçalho esclusicvo para a busca e decodificação de pacotes recebidos na uart*/

#include <code/inc/common.h>

MAVLINK_HELPER uint8_t mavlink_parse_char();

#endif