#ifndef TIPOS_H
#define TIPOS_H

#include "configuracoes.h"
#include <GL/freeglut.h>

#define NUM_LAMPADAS 3
#define MAX_REGIOES 2

typedef struct{
    // Posicao da lampada
    GLfloat x, y, z;

    // Posicao do interruptor
    GLfloat interruptorX;
    GLfloat interruptorY;
    GLfloat interruptorZ;

    // Orientacao do interruptor
    GLfloat rotacaoInterruptor;

    // Estado da lampada
    int ligada;

    // Cor da luz
    GLfloat cor[3];

    // Intensidade da luz
    GLfloat intensidade;

    // Quantidade de regioes iluminadas
    int numRegioes;

    // Limites das regioes iluminadas
    GLfloat limiteMin[MAX_REGIOES][3];
    GLfloat limiteMax[MAX_REGIOES][3];

} Lampada;

#endif
