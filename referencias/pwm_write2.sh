#!/bin/sh

#echo 0 > /sys/class/pwm/pwmchip0/export

MIN_DUTY=1100000  # 0% de aceleração (1.1ms)
MAX_DUTY=1940000  # 100% de aceleração (1.94ms)

PERIOD=$(( 20000000 ))
DUTY_CYCLE=$(( $1 * PERIOD / 100)) 

PORCENTAGEM=$1

# Valida se a entrada é um número e se está no intervalo correto
if ! [[ "$PORCENTAGEM" =~ ^[0-9]+$ ]] || [ "$PORCENTAGEM" -lt 0 ] || [ "$PORCENTAGEM" -gt 100 ]; then
    echo "Erro: A porcentagem deve ser um número inteiro entre 0 e 100."
    exit 1
fi

# Fórmula de interpolação linear: MIN + (PORCENTAGEM * (MAX - MIN) / 100)
LARGURA_PULSO=$(( MIN_DUTY + (PORCENTAGEM * (MAX_DUTY - MIN_DUTY) / 100) ))

# Exibe o resultado na tela
echo "Porcentagem: ${PORCENTAGEM}%"
echo "Valor calculado para o duty_cycle: ${LARGURA_PULSO} ns"

echo "$PERIOD" > /sys/class/pwm/pwmchip0/pwm0/period
echo "$LARGURA_PULSO"  > /sys/class/pwm/pwmchip0/pwm0/duty_cycle
echo 1       > /sys/class/pwm/pwmchip0/pwm0/enable
