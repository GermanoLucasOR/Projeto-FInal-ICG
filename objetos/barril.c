#include "barril.h"
#include "colisoes.h"

#include <math.h>

// Caracteristicas do barril
#define BARRIL_ALTURA 1.20
#define BARRIL_RAIO_BASE 0.40
#define BARRIL_CURVATURA 0.10
#define BARRIL_NUM_RIPAS 16
#define BARRIL_DIVISOES_POR_RIPA 4
#define BARRIL_DIVISOES_ANGULARES (BARRIL_NUM_RIPAS * BARRIL_DIVISOES_POR_RIPA)
#define BARRIL_DIVISOES_VERTICAIS 24
#define BARRIL_ESPESSURA 0.04
#define BARRIL_NUM_AROS 4
#define BARRIL_LARGURA_ARO 0.065
#define BARRIL_ESPESSURA_ARO 0.015

// Posicao do barril
static GLfloat barrilX = -1.8;
static GLfloat barrilY = 0.0;
static GLfloat barrilZ = -1.0;

static GLfloat calcularRaioBarril(GLfloat t){
    return BARRIL_RAIO_BASE + BARRIL_CURVATURA * sinf(pi * t);
}

static void desenharInteriorBarril(void){
    int i, j;
    // Madeira interna um pouco mais escura
    glColor3f(0.40, 0.23, 0.10);

    for (i = 0; i < BARRIL_DIVISOES_VERTICAIS; ++i){
        GLfloat y1 = BARRIL_ESPESSURA + (BARRIL_ALTURA - BARRIL_ESPESSURA) * (GLfloat)i / BARRIL_DIVISOES_VERTICAIS;
        GLfloat y2 = BARRIL_ESPESSURA + (BARRIL_ALTURA - BARRIL_ESPESSURA) * (GLfloat)(i + 1) / BARRIL_DIVISOES_VERTICAIS;

        GLfloat t1 = y1 / BARRIL_ALTURA;
        GLfloat t2 = y2 / BARRIL_ALTURA;

        GLfloat r1 = calcularRaioBarril(t1) - BARRIL_ESPESSURA;
        GLfloat r2 = calcularRaioBarril(t2) - BARRIL_ESPESSURA;

        GLfloat dr1 = BARRIL_CURVATURA * pi * cosf(pi * t1) / BARRIL_ALTURA;
        GLfloat dr2 = BARRIL_CURVATURA * pi * cosf(pi * t2) / BARRIL_ALTURA;

        glBegin(GL_QUAD_STRIP);
        for (j = 0; j <= BARRIL_DIVISOES_ANGULARES; ++j){
            GLfloat u = (GLfloat)j / BARRIL_DIVISOES_ANGULARES;

            GLfloat angulo = 2.0f * pi * u;

            GLfloat c = cosf(angulo);
            GLfloat s = sinf(angulo);

            GLfloat n1 = sqrtf(1.0f + dr1 * dr1);
            GLfloat n2 = sqrtf(1.0f + dr2 * dr2);

            // Vertice superior
            glNormal3f(-c / n2, dr2 / n2, -s / n2);
            glTexCoord2f(u, t2);
            glVertex3f(r2 * c, y2, r2 * s);

            // Vertice inferior
            glNormal3f(-c / n1, dr1 / n1, -s / n1);
            glTexCoord2f(u, t1);
            glVertex3f(r1 * c, y1, r1 * s);
        } 
        glEnd();
    }
}

static void desenharBordaBarril(void){
    int j;
    GLfloat raioExterno = calcularRaioBarril(1.0f);
    GLfloat raioInterno = raioExterno - BARRIL_ESPESSURA;

    glColor3f(0.65f, 0.40f, 0.20f);
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);

    for (j = 0; j <= BARRIL_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / BARRIL_DIVISOES_ANGULARES;
        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        // Extremidade interna
        glTexCoord2f(u, 0.0f);
        glVertex3f(raioInterno * c, BARRIL_ALTURA, raioInterno * s);

        // Extremidade externa
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioExterno * c, BARRIL_ALTURA, raioExterno * s);
    }
    glEnd();
}

static void desenharFundoBarril(void){
    int j;
    GLfloat y = BARRIL_ESPESSURA;

    GLfloat raio = calcularRaioBarril(y / BARRIL_ALTURA) - BARRIL_ESPESSURA;

    glColor3f(0.40, 0.23, 0.10);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0, 1.0, 0.0);

    // Centro do fundo
    glTexCoord2f(0.5, 0.5);
    glVertex3f(0.0, y, 0.0);

    for (j = BARRIL_DIVISOES_ANGULARES; j >= 0; --j){
        GLfloat angulo = 2.0f * pi * (GLfloat)j / BARRIL_DIVISOES_ANGULARES;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(0.5 + 0.5 * c, 0.5 + 0.5 * s);
        glVertex3f(raio * c, y, raio * s);
    }
    glEnd();
}

static void desenharRipasBarril(void){
    int i, j, k;

    GLfloat tonalidades[4][3] = {
        {0.55f, 0.32f, 0.15f},
        {0.59f, 0.35f, 0.17f},
        {0.51f, 0.29f, 0.13f},
        {0.57f, 0.33f, 0.16f}
    };

    GLfloat larguraAngular = 2.0f * pi / BARRIL_NUM_RIPAS;

    for (k = 0; k < BARRIL_NUM_RIPAS; ++k){
        int cor = k % 4;

        GLfloat inicio = k * larguraAngular;

        for (i = 0; i < BARRIL_DIVISOES_VERTICAIS; ++i){
            GLfloat t1 = (GLfloat)i / BARRIL_DIVISOES_VERTICAIS;

            GLfloat t2 = (GLfloat)(i + 1) / BARRIL_DIVISOES_VERTICAIS;

            GLfloat y1 = t1 * BARRIL_ALTURA;
            GLfloat y2 = t2 * BARRIL_ALTURA;

            GLfloat r1 = calcularRaioBarril(t1);
            GLfloat r2 = calcularRaioBarril(t2);

            GLfloat dr1 = BARRIL_CURVATURA * pi * cosf(pi * t1) / BARRIL_ALTURA;

            GLfloat dr2 = BARRIL_CURVATURA * pi * cosf(pi * t2) / BARRIL_ALTURA;

            GLfloat n1 = sqrtf(1.0f + dr1 * dr1);
            GLfloat n2 = sqrtf(1.0f + dr2 * dr2);

            glBegin(GL_QUAD_STRIP);

            for (j = 0; j <= BARRIL_DIVISOES_POR_RIPA; ++j){
                GLfloat u = (GLfloat)j / BARRIL_DIVISOES_POR_RIPA;

                GLfloat angulo = inicio + u * larguraAngular;

                GLfloat c = cosf(angulo);
                GLfloat s = sinf(angulo);

                GLfloat fator = 1.0f;

                // Escurecer as extremidades das ripas
                if (j == 0 || j == BARRIL_DIVISOES_POR_RIPA)
                    fator = 0.55f;

                glColor3f(tonalidades[cor][0] * fator, tonalidades[cor][1] * fator, tonalidades[cor][2] * fator);

                // Vertice inferior
                glNormal3f(c / n1, -dr1 / n1, s / n1);
                glTexCoord2f(u, t1);
                glVertex3f(r1 * c, y1, r1 * s);

                // Vertice superior
                glNormal3f(c / n2, -dr2 / n2, s / n2);
                glTexCoord2f(u, t2);
                glVertex3f(r2 * c, y2, r2 * s);
            }
            glEnd();
        }
    }
}

static void desenharAroBarril(GLfloat altura){
    int j;

    GLfloat y1 = altura - BARRIL_LARGURA_ARO * 0.5f;
    GLfloat y2 = altura + BARRIL_LARGURA_ARO * 0.5f;

    GLfloat t1 = y1 / BARRIL_ALTURA;
    GLfloat t2 = y2 / BARRIL_ALTURA;

    // Raios internos do aro
    GLfloat ri1 = calcularRaioBarril(t1) - 0.002f;
    GLfloat ri2 = calcularRaioBarril(t2) - 0.002f;

    // Raios externos do aro
    GLfloat re1 = calcularRaioBarril(t1) + BARRIL_ESPESSURA_ARO;

    GLfloat re2 = calcularRaioBarril(t2) + BARRIL_ESPESSURA_ARO;

    // Inclinacao da superficie externa
    GLfloat dr = (re2 - re1) / (y2 - y1);
    GLfloat n = sqrtf(1.0f + dr * dr);

    // Cor do metal
    glColor3f(0.22f, 0.22f, 0.23f);

    // Superficie externa do aro
    glBegin(GL_QUAD_STRIP);

    for (j = 0; j <= BARRIL_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / BARRIL_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glNormal3f(c / n, -dr / n, s / n);

        glTexCoord2f(u, 0.0f);
        glVertex3f(re1 * c, y1, re1 * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(re2 * c, y2, re2 * s);
    }
    glEnd();

    // Superficie superior do aro
    glColor3f(0.30f, 0.30f, 0.31f);

    glBegin(GL_QUAD_STRIP);

    glNormal3f(0.0f, 1.0f, 0.0f);

    for (j = 0; j <= BARRIL_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / BARRIL_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(ri2 * c, y2, ri2 * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(re2 * c, y2, re2 * s);
    }
    glEnd();

    // Superficie inferior do aro
    glColor3f(0.18f, 0.18f, 0.19f);

    glBegin(GL_QUAD_STRIP);

    glNormal3f(0.0f, -1.0f, 0.0f);

    for (j = 0; j <= BARRIL_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / BARRIL_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(re1 * c, y1, re1 * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(ri1 * c, y1, ri1 * s);
    }
    glEnd();
}

static void desenharArosBarril(void){
    int i;
    GLfloat alturas[BARRIL_NUM_AROS] = {0.12, 0.42, 0.78, 1.08};

    for (i = 0; i < BARRIL_NUM_AROS; ++i){
        desenharAroBarril(alturas[i]);
    }
}

void desenharBarril(void){
    glPushMatrix();
    // Posicionamento no mundo
    glTranslatef(barrilX, barrilY, barrilZ);

    // Superficie externa de madeira
    desenharRipasBarril();

    // Superficie interna
    desenharInteriorBarril();

    // Borda superior
    desenharBordaBarril();

    // Fundo interno
    desenharFundoBarril();

    // Aros metalicos
    desenharArosBarril();
    glPopMatrix();
}

int colisaoBarril(GLfloat x, GLfloat z, GLfloat pes){
    GLfloat raio = BARRIL_RAIO_BASE + BARRIL_CURVATURA + BARRIL_ESPESSURA_ARO;

    return colisaoCilindro(x, z, pes, barrilX, barrilZ, barrilY, barrilY + BARRIL_ALTURA, raio);
}

