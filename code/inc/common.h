#ifndef common_h
#define common_h

//Bibliotecas padroes C
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

//Outras bibliotecas
#include <timer.h>
#include <comms.h>
#include <power.h>
#include "c_library_v2/common/mavlink.h"

typedef enum {
    ERRO_OK = 0,
    ERRO_FAIL = -1,
    ERRO_PARAMETRO_INVALIDO = -2
} erro_t;

#endif