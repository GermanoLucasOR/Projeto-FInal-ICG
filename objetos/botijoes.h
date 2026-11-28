#ifndef BOTIJOES_H
#define BOTIJOES_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Interface publica dos botijoes
void desenharBotijoes(void);
int colisaoBotijoes(GLfloat x, GLfloat z, GLfloat pes);

#endif