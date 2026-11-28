#ifndef GEOMETRIA_H
#define GEOMETRIA_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Primitivas geometricas
void desenharBloco(GLfloat xa, GLfloat xb, GLfloat ya, GLfloat yb, GLfloat za, GLfloat zb);

void desenharCilindroEntrePontos(GLfloat x1, GLfloat y1, GLfloat z1, GLfloat x2, GLfloat y2, GLfloat z2, GLfloat raioInicial, GLfloat raioFinal, int divisoes);

void desenharDiscoHorizontal(GLfloat raio, int divisoes);

#endif