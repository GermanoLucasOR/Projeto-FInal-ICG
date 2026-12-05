#include "configuracoes.h"
#include "vassoura.h"
#include "geometria.h"
#include "splines.h"

#include <math.h>

// Variaveis de controle da animacao
static int curvaAtual = 0;
static GLfloat parametroT = 0.0;
static int tempoAnterior = -1;

static const GLfloat duracaoVolta = 15.0;

// Desenha o cabo de madeira da vassoura
static void desenharCabo(void){
    glColor3f(0.45, 0.28, 0.12);

    desenharCilindroEntrePontos(-0.40, 0.0, 0.0, 0.70, 0.0, 0.0, 0.035, 0.025, 16);

    // Extremidade arredondada do cabo
    glPushMatrix();
    glTranslatef(0.70, 0.0, 0.0);
    glutSolidSphere(0.025, 16, 16);
    glPopMatrix();
}

// Desenha as cerdas de palha da vassoura
static void desenharCerdas(void){
    // Corpo principal das cerdas
    glColor3f(0.65, 0.45, 0.20);

    desenharCilindroEntrePontos(-0.28, 0.0, 0.0, -0.68, 0.0, 0.0, 0.065, 0.15, 20);

    // Feixes externos de palha
    for(int i = 0; i < 24; i++){
        GLfloat angulo = 2.0 * pi * i / 24;

        GLfloat y1 = 0.055 * cosf(angulo);
        GLfloat z1 = 0.055 * sinf(angulo);

        GLfloat y2 = 0.15 * cosf(angulo);
        GLfloat z2 = 0.15 * sinf(angulo);

        GLfloat x2 = -0.70 - 0.015 * (i % 3);

        // Variacao de tonalidade da palha
        if(i % 2 == 0)
            glColor3f(0.75, 0.55, 0.25);
        else
            glColor3f(0.55, 0.38, 0.16);

        desenharCilindroEntrePontos(-0.30, y1, z1, x2, y2, z2, 0.018, 0.008, 8);
    }

    // Fecha a extremidade traseira das cerdas
    glColor3f(0.60, 0.40, 0.18);

    glPushMatrix();
    glTranslatef(-0.68, 0.0, 0.0);
    glScalef(0.025, 0.15, 0.15);
    glutSolidSphere(1.0, 20, 12);
    glPopMatrix();
}

// Desenha as cordas que prendem as cerdas ao cabo
static void desenharAmarracao(void){
    glColor3f(0.30, 0.20, 0.10);

    // Primeiro anel
    glPushMatrix();
    glTranslatef(-0.30, 0.0, 0.0);
    glRotatef(90.0, 0.0, 1.0, 0.0);
    glutSolidTorus(0.012, 0.070, 8, 24);
    glPopMatrix();

    // Segundo anel
    glPushMatrix();
    glTranslatef(-0.35, 0.0, 0.0);
    glRotatef(90.0, 0.0, 1.0, 0.0);
    glutSolidTorus(0.012, 0.082, 8, 24);
    glPopMatrix();
}

// Desenha todos os componentes da vassoura
static void desenharModeloVassoura(void){
    desenharCabo();
    desenharCerdas();
    desenharAmarracao();
}

// Pontos de controle da trajetoria fechada da vassoura
static const PontoSpline trajetoria[4][4] = {
    // Primeira curva
    {
        {11.65, 2.00, -11.50},
        {11.65, 2.15, -12.218},
        {11.247, 2.30, -12.80},
        {10.75, 2.30, -12.80}
    },

    // Segunda curva
    {
        {10.75, 2.30, -12.80},
        {10.253, 2.30, -12.80},
        {9.85, 2.15, -12.218},
        {9.85, 2.00, -11.50}
    },

    // Terceira curva
    {
        {9.85, 2.00, -11.50},
        {9.85, 1.85, -10.782},
        {10.253, 1.70, -10.20},
        {10.75, 1.70, -10.20}
    },

    // Quarta curva
    {
        {10.75, 1.70, -10.20},
        {11.247, 1.70, -10.20},
        {11.65, 1.85, -10.782},
        {11.65, 2.00, -11.50}
    }
};

// Calcula a posicao da vassoura em uma curva da trajetoria
static PontoSpline calcularPosicaoVassoura(int curva, GLfloat t){
    return calcularBezier(trajetoria[curva][0], trajetoria[curva][1], trajetoria[curva][2], trajetoria[curva][3], t);
}

// Calcula a direcao instantanea do voo
static PontoSpline calcularTangenteVassoura(int curva, GLfloat t){
    return calcularTangenteBezier(trajetoria[curva][0], trajetoria[curva][1], trajetoria[curva][2], trajetoria[curva][3], t);
}

// Orienta a vassoura de acordo com a tangente da trajetoria
static void orientarVassoura(PontoSpline tangente){
    GLfloat comprimentoHorizontal = sqrtf(tangente.x * tangente.x + tangente.z * tangente.z);

    // Rotacao horizontal
    GLfloat rotacaoY = atan2f(-tangente.z, tangente.x) * 180.0 / pi;

    // Inclinacao vertical
    GLfloat rotacaoZ = atan2f(tangente.y, comprimentoHorizontal) * 180.0 / pi;

    glRotatef(rotacaoY, 0.0, 1.0, 0.0);
    glRotatef(rotacaoZ, 0.0, 0.0, 1.0);
}

// Atualiza a animacao da vassoura
void atualizarVassoura(void){
    int tempoAtual = glutGet(GLUT_ELAPSED_TIME);

    if(tempoAnterior < 0){
        tempoAnterior = tempoAtual;
        return;
    }

    GLfloat deltaTempo = (tempoAtual - tempoAnterior) / 1000.0;

    tempoAnterior = tempoAtual;

    // Avanca o parametro da curva
    parametroT += deltaTempo * 4.0 / duracaoVolta;

    // Transicao entre as curvas
    while(parametroT >= 1.0){
        parametroT -= 1.0;
        curvaAtual = (curvaAtual + 1) % 4;
    }
}

// Desenha a vassoura na posicao atual da trajetoria
void desenharVassoura(void){
    PontoSpline posicao = calcularPosicaoVassoura(curvaAtual, parametroT);

    PontoSpline tangente = calcularTangenteVassoura(curvaAtual, parametroT);

    glPushMatrix();

    glTranslatef(posicao.x, posicao.y, posicao.z);

    orientarVassoura(tangente);

    desenharModeloVassoura();

    glPopMatrix();
}