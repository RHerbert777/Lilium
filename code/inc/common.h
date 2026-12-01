#ifndef common_h
#define common_h

//Bibliotecas padroes C
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>
#include <fcntl.h>      // Para open() e as flags O_RDWR, O_NOCTTY, O_NONBLOCK
#include <termios.h>    // Para struct termios, tcgetattr(), cfmakeraw(), cfset*speed(), tcsetattr()
#include <unistd.h>     // Para close()

//Outras bibliotecas
#include <timer.h>
#include <comms.h>
#include <power.h>
#include "c_library_v2/common/mavlink.h"


//#define _DEFAULT_SOURCE // Libera a função cfmakeraw() na glibc do Linux

typedef enum {
    ERRO_OK = 0,
    ERRO_FAIL = -1,
    ERRO_PARAMETRO_INVALIDO = -2
} erro_t;

#endif