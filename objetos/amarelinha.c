#include "configuracoes.h"
#include "amarelinha.h"
#include "splines.h"

#include <math.h>

// Desenha uma curva de Bezier com espessura no plano XZ
static void desenharCurvaPlana(PontoSpline p0, PontoSpline p1, PontoSpline p2, PontoSpline p3, GLfloat espessura, int segmentos){
    PontoSpline anterior = p0;

    glBegin(GL_QUADS);

    glNormal3f(0.0, 1.0, 0.0);

    for(int i = 1; i <= segmentos; i++){
        GLfloat t = (GLfloat)i / segmentos;

        PontoSpline atual = calcularBezier(p0, p1, p2, p3, t);

        // Direcao do segmento
        GLfloat dx = atual.x - anterior.x;
        GLfloat dz = atual.z - anterior.z;

        GLfloat comprimento = sqrtf(dx * dx + dz * dz);

        if(comprimento > 0.000001){
            // Deslocamento perpendicular ao segmento
            GLfloat nx = -dz / comprimento * espessura / 2.0;
            GLfloat nz = dx / comprimento * espessura / 2.0;

            // Quadrilatero que representa o segmento
            glVertex3f(anterior.x + nx, anterior.y, anterior.z + nz);
            glVertex3f(atual.x + nx, atual.y, atual.z + nz);
            glVertex3f(atual.x - nx, atual.y, atual.z - nz);
            glVertex3f(anterior.x - nx, anterior.y, anterior.z - nz);
        }

        anterior = atual;
    }

    glEnd();
}

// Desenha um segmento reto utilizando Bezier cubica
static void desenharRetaPlana(GLfloat x1, GLfloat z1, GLfloat x2, GLfloat z2, GLfloat espessura){
    PontoSpline p0 = {x1, 0.0, z1};

    PontoSpline p1 = {
        x1 + (x2 - x1) / 3.0,
        0.0,
        z1 + (z2 - z1) / 3.0
    };

    PontoSpline p2 = {
        x1 + 2.0 * (x2 - x1) / 3.0,
        0.0,
        z1 + 2.0 * (z2 - z1) / 3.0
    };

    PontoSpline p3 = {x2, 0.0, z2};

    desenharCurvaPlana(p0, p1, p2, p3, espessura, 1);
}

// Desenha as divisoes da amarelinha
static void desenharDivisoes(void){
    GLfloat espessura = 0.020;

    // Quadrados 1 e 2
    desenharRetaPlana(-0.225, 0.00, 0.225, 0.00, espessura);
    desenharRetaPlana(-0.225, 0.00, -0.225, -0.90, espessura);
    desenharRetaPlana(0.225, 0.00, 0.225, -0.90, espessura);
    desenharRetaPlana(-0.225, -0.45, 0.225, -0.45, espessura);

    // Quadrados 3 e 4
    desenharRetaPlana(-0.45, -0.90, 0.45, -0.90, espessura);
    desenharRetaPlana(-0.45, -0.90, -0.45, -1.35, espessura);
    desenharRetaPlana(0.45, -0.90, 0.45, -1.35, espessura);
    desenharRetaPlana(0.0, -0.90, 0.0, -1.35, espessura);
    desenharRetaPlana(-0.45, -1.35, 0.45, -1.35, espessura);

    // Quadrado 5
    desenharRetaPlana(-0.225, -1.35, -0.225, -1.80, espessura);
    desenharRetaPlana(0.225, -1.35, 0.225, -1.80, espessura);

    // Quadrados 6 e 7
    desenharRetaPlana(-0.45, -1.80, 0.45, -1.80, espessura);
    desenharRetaPlana(-0.45, -1.80, -0.45, -2.25, espessura);
    desenharRetaPlana(0.45, -1.80, 0.45, -2.25, espessura);
    desenharRetaPlana(0.0, -1.80, 0.0, -2.25, espessura);
    desenharRetaPlana(-0.45, -2.25, 0.45, -2.25, espessura);

    // Quadrado 8
    desenharRetaPlana(-0.225, -2.25, -0.225, -2.70, espessura);
    desenharRetaPlana(0.225, -2.25, 0.225, -2.70, espessura);

    // Quadrados 9 e 10
    desenharRetaPlana(-0.45, -2.70, 0.45, -2.70, espessura);
    desenharRetaPlana(-0.45, -2.70, -0.45, -3.15, espessura);
    desenharRetaPlana(0.45, -2.70, 0.45, -3.15, espessura);
    desenharRetaPlana(0.0, -2.70, 0.0, -3.15, espessura);
    desenharRetaPlana(-0.45, -3.15, 0.45, -3.15, espessura);
}

// Desenha o semicirculo do ceu utilizando duas curvas de Bezier
static void desenharCeu(void){
    GLfloat espessura = 0.020;
    GLfloat raio = 0.45;
    GLfloat centroZ = -3.15;
    GLfloat d = raio * 0.55228475;

    // Metade esquerda do semicirculo
    PontoSpline p0 = {-raio, 0.0, centroZ};
    PontoSpline p1 = {-raio, 0.0, centroZ - d};
    PontoSpline p2 = {-d, 0.0, centroZ - raio};
    PontoSpline p3 = {0.0, 0.0, centroZ - raio};

    desenharCurvaPlana(p0, p1, p2, p3, espessura, 24);

    // Metade direita do semicirculo
    PontoSpline p4 = {d, 0.0, centroZ - raio};
    PontoSpline p5 = {raio, 0.0, centroZ - d};
    PontoSpline p6 = {raio, 0.0, centroZ};

    desenharCurvaPlana(p3, p4, p5, p6, espessura, 24);
}

// Desenha uma curva de Bezier de um algarismo
static void desenharCurvaAlgarismo(GLfloat x0, GLfloat z0, GLfloat x1, GLfloat z1, GLfloat x2, GLfloat z2, GLfloat x3, GLfloat z3){
    PontoSpline p0 = {x0, 0.0, z0};
    PontoSpline p1 = {x1, 0.0, z1};
    PontoSpline p2 = {x2, 0.0, z2};
    PontoSpline p3 = {x3, 0.0, z3};

    desenharCurvaPlana(p0, p1, p2, p3, 0.065, 24);
}

static void desenharAlgarismo0(void){
    // Curva superior esquerda
    desenharCurvaAlgarismo(0.30, -1.00, 0.162, -1.00, 0.05, -0.776, 0.05, -0.50);

    // Curva inferior esquerda
    desenharCurvaAlgarismo(0.05, -0.50, 0.05, -0.224, 0.162, 0.00, 0.30, 0.00);

    // Curva inferior direita
    desenharCurvaAlgarismo(0.30, 0.00, 0.438, 0.00, 0.55, -0.224, 0.55, -0.50);

    // Curva superior direita
    desenharCurvaAlgarismo(0.55, -0.50, 0.55, -0.776, 0.438, -1.00, 0.30, -1.00);
}

static void desenharAlgarismo1(void){
    // Traco inclinado
    desenharRetaPlana(0.10, -0.75, 0.30, -1.00, 0.065);

    // Traco vertical
    desenharRetaPlana(0.30, -1.00, 0.30, 0.00, 0.065);

    // Base horizontal
    desenharRetaPlana(0.05, 0.00, 0.55, 0.00, 0.065);
}

static void desenharAlgarismo2(void){
    // Curva superior
    desenharCurvaAlgarismo(0.05, -0.75, 0.05, -1.10, 0.55, -1.10, 0.55, -0.75);

    // Curva descendente
    desenharCurvaAlgarismo(0.55, -0.75, 0.55, -0.50, 0.05, -0.25, 0.05, 0.00);

    // Base horizontal
    desenharRetaPlana(0.05, 0.00, 0.55, 0.00, 0.065);
}

static void desenharAlgarismo3(void){
    // Parte superior
    desenharCurvaAlgarismo(0.05, -0.90, 0.20, -1.08, 0.55, -1.05, 0.55, -0.75);

    // Curva em direcao ao centro
    desenharCurvaAlgarismo(0.55, -0.75, 0.55, -0.58, 0.40, -0.50, 0.25, -0.50);

    // Curva do centro para a direita
    desenharCurvaAlgarismo(0.25, -0.50, 0.40, -0.50, 0.55, -0.42, 0.55, -0.25);

    // Parte inferior
    desenharCurvaAlgarismo(0.55, -0.25, 0.55, 0.05, 0.20, 0.08, 0.05, -0.10);
}

static void desenharAlgarismo4(void){
    // Traco inclinado
    desenharRetaPlana(0.35, -1.00, 0.05, -0.40, 0.065);

    // Traco horizontal
    desenharRetaPlana(0.05, -0.40, 0.55, -0.40, 0.065);

    // Traco vertical
    desenharRetaPlana(0.43, -0.75, 0.43, 0.00, 0.065);
}

static void desenharAlgarismo5(void){
    // Traco horizontal superior
    desenharRetaPlana(0.55, -1.00, 0.05, -1.00, 0.065);

    // Traco vertical superior
    desenharRetaPlana(0.05, -1.00, 0.05, -0.55, 0.065);

    // Curva central
    desenharCurvaAlgarismo(0.05, -0.55, 0.25, -0.65, 0.55, -0.60, 0.55, -0.35);

    // Curva inferior direita
    desenharCurvaAlgarismo(0.55, -0.35, 0.55, -0.15, 0.45, 0.00, 0.30, 0.00);

    // Curva inferior esquerda
    desenharCurvaAlgarismo(0.30, 0.00, 0.18, 0.00, 0.10, -0.05, 0.05, -0.15);
}

static void desenharAlgarismo6(void){
    // Curva superior
    desenharCurvaAlgarismo(0.50, -0.95, 0.20, -1.15, 0.05, -0.80, 0.05, -0.35);

    // Curva inferior esquerda
    desenharCurvaAlgarismo(0.05, -0.35, 0.05, -0.15, 0.12, 0.00, 0.30, 0.00);

    // Curva inferior direita
    desenharCurvaAlgarismo(0.30, 0.00, 0.48, 0.00, 0.55, -0.15, 0.55, -0.30);

    // Curva superior direita do contorno
    desenharCurvaAlgarismo(0.55, -0.30, 0.55, -0.48, 0.45, -0.60, 0.30, -0.60);

    // Fechamento do contorno
    desenharCurvaAlgarismo(0.30, -0.60, 0.15, -0.60, 0.05, -0.50, 0.05, -0.35);
}

static void desenharAlgarismo7(void){
    // Traco horizontal superior
    desenharRetaPlana(0.05, -1.00, 0.55, -1.00, 0.065);

    // Traco inclinado
    desenharRetaPlana(0.55, -1.00, 0.10, 0.00, 0.065);
}

static void desenharAlgarismo8(void){
    // Contorno superior esquerdo
    desenharCurvaAlgarismo(0.30, -1.00, 0.16, -1.00, 0.08, -0.90, 0.08, -0.75);

    desenharCurvaAlgarismo(0.08, -0.75, 0.08, -0.60, 0.16, -0.50, 0.30, -0.50);

    // Contorno superior direito
    desenharCurvaAlgarismo(0.30, -0.50, 0.44, -0.50, 0.52, -0.60, 0.52, -0.75);

    desenharCurvaAlgarismo(0.52, -0.75, 0.52, -0.90, 0.44, -1.00, 0.30, -1.00);

    // Contorno inferior esquerdo
    desenharCurvaAlgarismo(0.30, -0.50, 0.14, -0.50, 0.05, -0.40, 0.05, -0.25);

    desenharCurvaAlgarismo(0.05, -0.25, 0.05, -0.10, 0.14, 0.00, 0.30, 0.00);

    // Contorno inferior direito
    desenharCurvaAlgarismo(0.30, 0.00, 0.46, 0.00, 0.55, -0.10, 0.55, -0.25);

    desenharCurvaAlgarismo(0.55, -0.25, 0.55, -0.40, 0.46, -0.50, 0.30, -0.50);
}

static void desenharAlgarismo9(void){
    glPushMatrix();

    glTranslatef(0.60, 0.0, -1.00);
    glRotatef(180.0, 0.0, 1.0, 0.0);

    desenharAlgarismo6();

    glPopMatrix();
}

static void desenharAlgarismo(int algarismo){
    switch(algarismo){
        case 0:
            desenharAlgarismo0();
            break;

        case 1:
            desenharAlgarismo1();
            break;

        case 2:
            desenharAlgarismo2();
            break;

        case 3:
            desenharAlgarismo3();
            break;

        case 4:
            desenharAlgarismo4();
            break;

        case 5:
            desenharAlgarismo5();
            break;

        case 6:
            desenharAlgarismo6();
            break;

        case 7:
            desenharAlgarismo7();
            break;

        case 8:
            desenharAlgarismo8();
            break;

        case 9:
            desenharAlgarismo9();
            break;
    }
}

// Desenha um numero centralizado no quadrado
static void desenharNumeroAmarelinha(int numero, GLfloat x, GLfloat z){
    GLfloat escala = 0.20;
    GLfloat largura = numero >= 10 ? 1.30 : 0.60;

    glPushMatrix();

    // Centraliza o numero
    glTranslatef(x - largura * escala / 2.0, 0.0, z + escala / 2.0);

    // Redimensiona os algarismos
    glScalef(escala, 1.0, escala);

    if(numero >= 10){
        desenharAlgarismo(numero / 10);

        glTranslatef(0.70, 0.0, 0.0);

        desenharAlgarismo(numero % 10);
    }
    else{
        desenharAlgarismo(numero);
    }

    glPopMatrix();
}

// Desenha os numeros de todos os quadrados
static void desenharNumeracao(void){
    desenharNumeroAmarelinha(1, 0.000, -0.225);
    desenharNumeroAmarelinha(2, 0.000, -0.675);

    desenharNumeroAmarelinha(3, -0.225, -1.125);
    desenharNumeroAmarelinha(4, 0.225, -1.125);

    desenharNumeroAmarelinha(5, 0.000, -1.575);

    desenharNumeroAmarelinha(6, -0.225, -2.025);
    desenharNumeroAmarelinha(7, 0.225, -2.025);

    desenharNumeroAmarelinha(8, 0.000, -2.475);

    desenharNumeroAmarelinha(9, -0.225, -2.925);
    desenharNumeroAmarelinha(10, 0.225, -2.925);
}

void desenharAmarelinha(void){
    glPushMatrix();

    // Posicionamento no patio
    glTranslatef(0.0, 0.002, 5.0);

    // Cor da pintura
    glColor3f(0.85, 0.85, 0.80);

    // Divisoes dos quadrados
    desenharDivisoes();

    // Semicirculo do ceu
    desenharCeu();

    // Numeracao dos quadrados
    desenharNumeracao();

    glPopMatrix();
}