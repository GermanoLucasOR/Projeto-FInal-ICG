#ifndef BARRIL_H
#define BARRIL_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Interface publica do barril
void desenharBarril(void);
int colisaoBarril(GLfloat x, GLfloat z, GLfloat pes);

#endif