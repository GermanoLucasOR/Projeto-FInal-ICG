#include "fisica.h"
#include "globais.h"

// Fisica do personagem
static GLfloat velocidadeVertical = 0.0;
static const GLfloat gravidade = 0.015;
static const GLfloat impulsoPulo = 0.25;

static GLfloat obterAlturaChao(GLfloat x, GLfloat z){
    // Verifica se o personagem está na largura da escada
    if (x >= -5.0 && x <= -3.5)
    {
        // 1º degrau
        if (z >= -1.25 && z <= -0.75)
            return 0.3;

        // 2º degrau
        if (z >= -1.75 && z < -1.25)
            return 0.6;

        // 3º degrau
        if (z >= -2.25 && z < -1.75)
            return 0.9;

        // 4º degrau
        if (z >= -2.75 && z < -2.25)
            return 1.2;

        // 5º degrau - patamar
        if (z >= -3.75 && z < -2.75)
            return 1.5;

        // 6º degrau
        if (z >= -4.25 && z < -3.75)
            return 1.8;

        // 7º degrau
        if (z >= -4.75 && z < -4.25)
            return 2.1;

        // 8º degrau
        if (z >= -5.25 && z < -4.75)
            return 2.4;

        // 9º degrau
        if (z >= -5.75 && z < -5.25)
            return 2.7;
    }

    // Patamar superior
    if (x >= -5.0 && x <= -2.0 &&
        z >= -9.0 && z < -5.75)
        return 3.0;

    // Piso interno da Gloria: continua o patamar alem da porta.
    if (x >= -5.0f && x <= -2.0f && z >= -12.0f && z < -9.0f)
        return 3.0f;

    // Fora da escada
    return 0.0;
}

void atualizarFisica(void){
    // Descobre a altura da superfície abaixo do personagem
    GLfloat alturaChao = obterAlturaChao(cameraX, cameraZ);

    // Calcula a altura dos pés do personagem
    GLfloat alturaPes = cameraY - alturaOlhos;

    // Permite subir degraus de até 0.3 unidade
    if (noChao && alturaChao > alturaPes &&
        alturaChao - alturaPes <= 0.31)
    {
        cameraY = alturaChao + alturaOlhos;
        velocidadeVertical = 0.0;
        return;
    }

    // Aplica a gravidade
    velocidadeVertical -= gravidade;

    // Atualiza a posição vertical
    cameraY += velocidadeVertical;

    // Atualiza a posição dos pés
    alturaPes = cameraY - alturaOlhos;

    // Verifica se o personagem atingiu uma superfície
    if (alturaPes <= alturaChao && velocidadeVertical <= 0.0)
    {
        cameraY = alturaChao + alturaOlhos;
        velocidadeVertical = 0.0;
        noChao = 1;
    }
    else
    {
        noChao = 0;
    }
}

// Aplicar o impulso vertical do personagem
void pular(void){
    if (noChao){
        velocidadeVertical = impulsoPulo;
        noChao = 0;
    }
}

