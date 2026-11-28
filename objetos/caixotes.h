#ifndef CAIXOTES_H
#define CAIXOTES_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Interface publica dos caixotes
void desenharCaixotes(void);
int colisaoCaixotes(GLfloat x, GLfloat z, GLfloat pes);

#endif