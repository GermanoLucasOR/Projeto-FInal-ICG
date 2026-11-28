#ifndef TANQUES_H
#define TANQUES_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Interface publica dos tanques
void desenharTanques(void);
int colisaoTanques(GLfloat x, GLfloat z, GLfloat pes);

#endif