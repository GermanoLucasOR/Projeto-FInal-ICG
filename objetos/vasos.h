#ifndef VASOS_H
#define VASOS_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Interface publica dos vasos
void desenharVasos(void);
int colisaoVasos(GLfloat x, GLfloat z, GLfloat pes);

#endif