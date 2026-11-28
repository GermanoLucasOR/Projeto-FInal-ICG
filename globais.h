#ifndef GLOBAIS_H
#define GLOBAIS_H

#include "configuracoes.h"
#include "tipos.h"
#include <GL/freeglut.h>

// Shadow Mapping
extern GLuint shadowMap;

extern GLfloat matrizProjecaoSol[16];
extern GLfloat matrizVisaoSol[16];

// Matrizes da camera
extern GLfloat matrizVisaoCamera[16];
extern GLfloat inversaVisaoCamera[16];

// Raio de colisao da camera
extern const GLfloat raioCamera;

// Posicao da camera
extern GLfloat cameraX;
extern GLfloat cameraY;
extern GLfloat cameraZ;

// Direcao da camera
extern GLfloat direcaoX;
extern GLfloat direcaoY;
extern GLfloat direcaoZ;

// Angulos de orientacao da camera
extern GLfloat yaw;
extern GLfloat pitch;

// Altura dos olhos
extern const GLfloat alturaOlhos;

// Estado do personagem
extern int noChao;

// Lampadas do cenario
extern Lampada lampadas[NUM_LAMPADAS];

#endif