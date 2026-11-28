#ifndef COLISOES_H
#define COLISOES_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Primitivas de colisao
int colisaoCaixa(GLfloat x, GLfloat z, GLfloat pes, GLfloat xMin, GLfloat xMax, GLfloat yMin, GLfloat yMax, GLfloat zMin, GLfloat zMax);

int colisaoCaixaOrientada(GLfloat x, GLfloat z, GLfloat pes, GLfloat centroX, GLfloat centroZ, GLfloat rotacao, GLfloat metadeX, GLfloat metadeZ, GLfloat yMin, GLfloat yMax);

int colisaoCilindro(GLfloat x, GLfloat z, GLfloat pes, GLfloat centroX, GLfloat centroZ, GLfloat yMin, GLfloat yMax, GLfloat raio);

// Verificacao geral de colisoes
int verificarColisoes(GLfloat x, GLfloat z, GLfloat pes);

// Movimentacao do personagem
void moverComColisao(GLfloat dx, GLfloat dz);

#endif