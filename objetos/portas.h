#ifndef PORTAS_H
#define PORTAS_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Modelagem
void desenharPorta(void);
void desenharMolduraPorta(void);
void desenharMacaneta(void);

// Colisao
int colisaoPortas(GLfloat x, GLfloat z, GLfloat pes);

// Interacao
void interagirPorta(void);

// Animacao
void atualizarPortas(void);

#endif