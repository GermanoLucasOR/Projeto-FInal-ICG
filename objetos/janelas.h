#ifndef JANELAS_H
#define JANELAS_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Modelagem
void desenharJanela(void);
void desenharMolduraJanela(void);
void desenharVidros(void);

// Colisao
int colisaoJanelas(GLfloat x, GLfloat z, GLfloat pes);

// Interacao
void interagirJanela(void);

// Animacao
void atualizarJanelas(void);

#endif