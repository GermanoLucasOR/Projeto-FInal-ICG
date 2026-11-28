#include "controles.h"
#include "globais.h"
#include "camera.h"
#include "colisoes.h"
#include "fisica.h"
#include "iluminacao.h"

#include "objetos/portas.h"
#include "objetos/janelas.h"

#include <math.h>

// Controle do mouse
static int arrastando = 0;
static int ultimoX = 0;
static int ultimoY = 0;

// Velocidade de movimentacao
static const GLfloat velocidade = 0.2;

// Sensibilidade do mouse
static const GLfloat sensibilidade = 0.3;

void mouseBotao(int botao, int estado, int x, int y){
    if (botao == GLUT_LEFT_BUTTON)
    {
        if (estado == GLUT_DOWN)
        {
            arrastando = 1;
            ultimoX = x;
            ultimoY = y;
        }
        else
        {
            arrastando = 0;
        }
    }
}

void movimentoMouse(int x, int y){
    if (arrastando)
    {
        int deltaX = x - ultimoX;
        int deltaY = y - ultimoY;

        yaw += deltaX * sensibilidade;
        pitch -= deltaY * sensibilidade;

        // Limita a inclinação vertical
        if (pitch > 89.0)
            pitch = 89.0;

        if (pitch < -89.0)
            pitch = -89.0;

        ultimoX = x;
        ultimoY = y;

        atualizarDirecao();
        glutPostRedisplay();
    }
}

void teclado(unsigned char tecla, int x, int y){
    (void)x;
    (void)y;
    GLfloat rad = yaw * pi / 180.0;
    GLfloat frenteX = sin(rad), frenteZ = -cos(rad);
    GLfloat direitaX = cos(rad), direitaZ = sin(rad);

    switch (tecla)
    {
        case 'w': case 'W':
            moverComColisao(frenteX * velocidade, frenteZ * velocidade);
            break;
        case 's': case 'S':
            moverComColisao(-frenteX * velocidade, -frenteZ * velocidade);
            break;
        case 'a': case 'A':
            moverComColisao(-direitaX * velocidade, -direitaZ * velocidade);
            break;
        case 'd': case 'D':
            moverComColisao(direitaX * velocidade, direitaZ * velocidade);
            break;
        case 'e': case 'E':
            interagirPorta();
            break;
        case 'f': case 'F':
            interagirJanela();
            break;
        case 'l': case 'L':
            acionarInterruptores();
            break;
        case ' ':
            pular();
            break;
        case 27:
            exit(0);
            break;
        default:
            break;
    }
    glutPostRedisplay();
}

