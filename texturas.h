#ifndef TEXTURAS_H
#define TEXTURAS_H

#include <GL/freeglut.h>

// Texturas do cenario
extern GLuint texturaChao;
extern GLuint texturaPisoMadruga;
extern GLuint texturaPisoFlorinda;
extern GLuint texturaPisoClotilde;
extern GLuint texturaReboco;
extern GLuint texturaPortao;

// Texturas dos quadros
extern GLuint texturaQuadroMadruga1;
extern GLuint texturaQuadroMadruga2;
extern GLuint texturaQuadroMadruga3;
extern GLuint texturaQuadroFlorinda1;
extern GLuint texturaQuadroFlorinda2;
extern GLuint texturaQuadroFlorinda3;
extern GLuint texturaQuadroFlorinda4;
extern GLuint texturaQuadroClotilde1;
extern GLuint texturaQuadroClotilde2;
extern GLuint texturaQuadroClotilde3;
extern GLuint texturaTelaMadruga;
extern GLuint texturaTelaFlorinda;

// Carregamento de texturas
GLuint carregarTextura(const char *caminho);

// Ativacao e desativacao de texturas
void ativarTextura(GLuint textura);
void desativarTextura(void);

// Liberacao de texturas
void liberarTextura(GLuint textura);

#endif