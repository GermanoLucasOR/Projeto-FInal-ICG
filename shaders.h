#ifndef SHADERS_H
#define SHADERS_H

#include "configuracoes.h"
#include <GL/freeglut.h>

// Inicializacao dos shaders
void inicializarShaders(void);

// Verificacao da disponibilidade dos shaders
int shadersDisponiveis(void);

// Controle do programa de renderizacao
void ativarSombras(void);
void desativarSombras(void);

// Controle da emissao luminosa
void definirEmissao(GLfloat valor);

// Controle da texturizacao
void definirUsoTextura(int estado);

#endif