#include "geometria.h"

#include <GL/glu.h>
#include <stdlib.h>
#include <math.h>

// Caixa posicionada por limites
void desenharBloco(GLfloat xa, GLfloat xb, GLfloat ya, GLfloat yb, GLfloat za, GLfloat zb){
    glPushMatrix();
    glTranslatef((xa+xb)*0.5f, (ya+yb)*0.5f, (za+zb)*0.5f);
    glScalef(xb-xa, yb-ya, zb-za);
    glutSolidCube(1.0);
    glPopMatrix();
}

// Cilindro entre dois pontos
void desenharCilindroEntrePontos(GLfloat x1, GLfloat y1, GLfloat z1, GLfloat x2, GLfloat y2, GLfloat z2, GLfloat raioInicial, GLfloat raioFinal, int divisoes){
    GLfloat dx = x2 - x1;
    GLfloat dy = y2 - y1;
    GLfloat dz = z2 - z1;

    GLfloat comprimento = sqrtf(dx * dx + dy * dy + dz * dz);

    GLfloat angulo;
    GLfloat eixoX, eixoY;

    GLUquadric *cilindro;

    // Evitar cilindros de comprimento nulo
    if (comprimento < 0.0001f)
        return;

    // Normalizar o vetor de direcao
    dx /= comprimento;
    dy /= comprimento;
    dz /= comprimento;

    // Calcular o angulo de rotacao
    angulo = acosf(fmaxf(-1.0f, fminf(1.0f, dz))) * 180.0f / pi;

    // Eixo de rotacao
    eixoX = -dy;
    eixoY = dx;

    cilindro = gluNewQuadric();

    if (cilindro == NULL)
        return;

    gluQuadricNormals(cilindro, GLU_SMOOTH);
    gluQuadricTexture(cilindro, GL_TRUE);

    glPushMatrix();
    glTranslatef(x1, y1, z1);

    // Orientar o cilindro
    if (fabsf(dx) > 0.00001f || fabsf(dy) > 0.00001f){
        glRotatef(angulo, eixoX, eixoY, 0.0f);
    }
    else if (dz < 0.0f){
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    }

    gluCylinder(cilindro, raioInicial, raioFinal, comprimento, divisoes, 1);

    glPopMatrix();

    gluDeleteQuadric(cilindro);
}

// Disco horizontal
void desenharDiscoHorizontal(GLfloat raio, int divisoes){
    int i;

    glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 1.0f, 0.0f);

        glTexCoord2f(0.5f, 0.5f);
        glVertex3f(0.0f, 0.0f, 0.0f);

        for (i = 0; i <= divisoes; ++i){
            GLfloat angulo = -2.0f * pi * i / divisoes;
            GLfloat c = cosf(angulo);
            GLfloat s = sinf(angulo);

            glTexCoord2f(0.5f + 0.5f * c, 0.5f + 0.5f * s);
            glVertex3f(raio * c, 0.0f, raio * s);
        }
    glEnd();
}