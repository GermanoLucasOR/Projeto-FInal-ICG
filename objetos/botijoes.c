#include "botijoes.h"
#include "geometria.h"
#include "colisoes.h"

#include <math.h>

#define BOTIJAO_ALTURA 1.30
#define BOTIJAO_RAIO 0.19
#define BOTIJAO_ALTURA_ARO_INFERIOR 0.08
#define BOTIJAO_ALTURA_ARO_SUPERIOR 0.12
#define BOTIJAO_CURVATURA_INFERIOR 0.08
#define BOTIJAO_CURVATURA_SUPERIOR 0.12
#define BOTIJAO_ESPESSURA_ARO 0.015
#define BOTIJAO_DIVISOES_ANGULARES 64
#define BOTIJAO_DIVISOES_CURVATURA 16
#define BOTIJAO_RAIO_ARO_INFERIOR 0.16
#define BOTIJAO_RAIO_ARO_SUPERIOR 0.085
#define BOTIJAO_ALTURA_ABERTURA 0.075
#define BOTIJAO_ANGULO_ABERTURA 100.0

#define BOTIJAO_VALVULA_RAIO_BASE 0.030
#define BOTIJAO_VALVULA_ALTURA_BASE 0.020
#define BOTIJAO_VALVULA_RAIO_CORPO 0.022
#define BOTIJAO_VALVULA_ALTURA_CORPO 0.035
#define BOTIJAO_VALVULA_RAIO_CONEXAO 0.012
#define BOTIJAO_VALVULA_COMPRIMENTO_CONEXAO 0.050
#define BOTIJAO_VALVULA_RAIO_HASTE 0.008
#define BOTIJAO_VALVULA_ALTURA_HASTE 0.018
#define BOTIJAO_VALVULA_RAIO_REGISTRO 0.032
#define BOTIJAO_VALVULA_ALTURA_REGISTRO 0.015
#define BOTIJAO_VALVULA_DIVISOES 24

#define NUM_BOTIJOES 4

typedef struct{
    GLfloat x, y, z;
    GLfloat rotacao;
    GLfloat escala;
} Botijao;

static Botijao botijoes[NUM_BOTIJOES] ={
    // Casa da Dona Florinda
    {-0.25, 0.0, -8.65, 90.0, 1.0},
    {0.25, 0.0, -8.65, 90.0, 1.0},

    // Casa do Seu Madruga
    {5.6, 0.0, 0.0, 180.0, 1.0},
    {5.6, 0.0, -0.55, 180.0, 1.0}
};

static void desenharCorpoBotijao(void){
    int i;
    GLfloat raio = BOTIJAO_RAIO;
    GLfloat yMin = BOTIJAO_ALTURA_ARO_INFERIOR + BOTIJAO_CURVATURA_INFERIOR;
    GLfloat yMax = BOTIJAO_ALTURA - BOTIJAO_ALTURA_ARO_SUPERIOR - BOTIJAO_CURVATURA_SUPERIOR;

    // Cor cinza metalica
    glColor3f(0.62f, 0.63f, 0.64f);
    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= BOTIJAO_DIVISOES_ANGULARES; ++i){
        GLfloat u = (GLfloat)i / BOTIJAO_DIVISOES_ANGULARES;
        GLfloat angulo = 2.0f * pi * u;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);
        GLfloat x = raio * c;
        GLfloat z = raio * s;

        // Normal radial
        glNormal3f(c, 0.0f, s);

        // Vertice inferior
        glTexCoord2f(u, 0.0f);
        glVertex3f(x, yMin, z);

        // Vertice superior
        glTexCoord2f(u, 1.0f);
        glVertex3f(x, yMax, z);
    }
    glEnd();
}

static void desenharExtremidadeInferiorBotijao(void){
    int i, j, k;
    GLfloat raio = BOTIJAO_RAIO;
    GLfloat altura = BOTIJAO_CURVATURA_INFERIOR;
    GLfloat yCentro = BOTIJAO_ALTURA_ARO_INFERIOR + altura;

    // Mesma cor do corpo cilindrico
    glColor3f(0.62f, 0.63f, 0.64f);

    for (i = 0; i < BOTIJAO_DIVISOES_CURVATURA; ++i){
        glBegin(GL_QUAD_STRIP);

        for (j = 0; j <= BOTIJAO_DIVISOES_ANGULARES; ++j){
            GLfloat u = (GLfloat)j / BOTIJAO_DIVISOES_ANGULARES;
            GLfloat angulo = 2.0f * pi * u;

            GLfloat c = cosf(angulo);
            GLfloat s = sinf(angulo);

            for (k = 1; k >= 0; --k){
                GLfloat t = (GLfloat)(i + k) / BOTIJAO_DIVISOES_CURVATURA;
                GLfloat alfa = (pi * 0.5f) * t;

                GLfloat r = raio * cosf(alfa);
                GLfloat y = yCentro - altura * sinf(alfa);

                GLfloat x = r * c;
                GLfloat z = r * s;

                // Calcular a normal da superficie eliptica
                GLfloat nx = cosf(alfa) * c / raio;
                GLfloat ny = -sinf(alfa) / altura;
                GLfloat nz = cosf(alfa) * s / raio;

                // Normalizar o vetor
                GLfloat norma = sqrtf(nx * nx + ny * ny + nz * nz);

                glNormal3f(nx / norma, ny / norma, nz / norma);

                glTexCoord2f(u, 1.0f - t);
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

static void desenharExtremidadeSuperiorBotijao(void){
    int i, j, k;
    GLfloat raio = BOTIJAO_RAIO;
    GLfloat altura = BOTIJAO_CURVATURA_SUPERIOR;
    GLfloat yCentro = BOTIJAO_ALTURA - BOTIJAO_ALTURA_ARO_SUPERIOR - altura;

    // Mesma cor do corpo cilindrico
    glColor3f(0.62f, 0.63f, 0.64f);

    for (i = 0; i < BOTIJAO_DIVISOES_CURVATURA; ++i){
        glBegin(GL_QUAD_STRIP);

        for (j = 0; j <= BOTIJAO_DIVISOES_ANGULARES; ++j){
            GLfloat u = (GLfloat)j / BOTIJAO_DIVISOES_ANGULARES;
            GLfloat angulo = 2.0f * pi * u;

            GLfloat c = cosf(angulo);
            GLfloat s = sinf(angulo);

            for (k = 0; k <= 1; ++k){
                GLfloat t = (GLfloat)(i + k) / BOTIJAO_DIVISOES_CURVATURA;
                GLfloat alfa = (pi * 0.5f) * t;

                GLfloat r = raio * cosf(alfa);
                GLfloat y = yCentro + altura * sinf(alfa);

                GLfloat x = r * c;
                GLfloat z = r * s;

                // Calcular a normal da superficie eliptica
                GLfloat nx = cosf(alfa) * c / raio;
                GLfloat ny = sinf(alfa) / altura;
                GLfloat nz = cosf(alfa) * s / raio;

                // Normalizar o vetor
                GLfloat norma = sqrtf(nx * nx + ny * ny + nz * nz);

                glNormal3f(nx / norma, ny / norma, nz / norma);

                glTexCoord2f(u, t);
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

static void desenharAroInferiorBotijao(void){
    int i;

    GLfloat raioExterno = BOTIJAO_RAIO_ARO_INFERIOR;
    GLfloat raioInterno = raioExterno - BOTIJAO_ESPESSURA_ARO;
    GLfloat yMin = 0.0f;
    GLfloat altura = BOTIJAO_CURVATURA_INFERIOR;
    GLfloat yCentro = BOTIJAO_ALTURA_ARO_INFERIOR + altura;
    GLfloat proporcaoExterna = raioExterno / BOTIJAO_RAIO;
    GLfloat proporcaoInterna = raioInterno / BOTIJAO_RAIO;

    // Alturas de encaixe com a extremidade inferior
    GLfloat yMaxExterno = yCentro - altura * sqrtf(1.0f - proporcaoExterna * proporcaoExterna);
    GLfloat yMaxInterno = yCentro - altura * sqrtf(1.0f - proporcaoInterna * proporcaoInterna);

    // Cor metalica ligeiramente mais escura
    glColor3f(0.52f, 0.53f, 0.54f);

    // Superficie externa do aro
    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= BOTIJAO_DIVISOES_ANGULARES; ++i){
        GLfloat u = (GLfloat)i / BOTIJAO_DIVISOES_ANGULARES;
        GLfloat angulo = 2.0f * pi * u;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glNormal3f(c, 0.0f, s);
        glTexCoord2f(u, 0.0f);
        glVertex3f(raioExterno * c, yMin, raioExterno * s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioExterno * c, yMaxExterno, raioExterno * s);
    }
    glEnd();

    // Superficie interna do aro
    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= BOTIJAO_DIVISOES_ANGULARES; ++i){
        GLfloat u = (GLfloat)i / BOTIJAO_DIVISOES_ANGULARES;
        GLfloat angulo = 2.0f * pi * u;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glNormal3f(-c, 0.0f, -s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioInterno * c, yMaxInterno, raioInterno * s);
        glTexCoord2f(u, 0.0f);
        glVertex3f(raioInterno * c, yMin, raioInterno * s);
    }
    glEnd();

    // Superficie inferior do aro
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, -1.0f, 0.0f);

    for (i = 0; i <= BOTIJAO_DIVISOES_ANGULARES; ++i){
        GLfloat u = (GLfloat)i / BOTIJAO_DIVISOES_ANGULARES;
        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(raioExterno * c, yMin, raioExterno * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(raioInterno * c, yMin, raioInterno * s);
    }
    glEnd();
}

static void desenharSegmentoAroBotijao(GLfloat raioExterno, GLfloat raioInterno, GLfloat yMin, GLfloat yMax, GLfloat anguloInicial, GLfloat anguloFinal){
    int i, divisoes = BOTIJAO_DIVISOES_ANGULARES;

    // Superficie externa
    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= divisoes; ++i){
        GLfloat u = (GLfloat)i / divisoes;
        GLfloat angulo = (anguloInicial + (anguloFinal - anguloInicial) * u) * pi / 180.0f;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glNormal3f(c, 0.0f, s);
        glTexCoord2f(u, 0.0f);
        glVertex3f(raioExterno * c, yMin, raioExterno * s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioExterno * c, yMax, raioExterno * s);
    }
    glEnd();

    // Superficie interna
    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= divisoes; ++i){
        GLfloat u = (GLfloat)i / divisoes;
        GLfloat angulo = (anguloInicial + (anguloFinal - anguloInicial) * u) * pi / 180.0f;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glNormal3f(-c, 0.0f, -s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioInterno * c, yMax, raioInterno * s);
        glTexCoord2f(u, 0.0f);
        glVertex3f(raioInterno * c, yMin, raioInterno * s);
    }
    glEnd();

    // Superficie superior
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);

    for (i = 0; i <= divisoes; ++i){
        GLfloat u = (GLfloat)i / divisoes;
        GLfloat angulo = (anguloInicial + (anguloFinal - anguloInicial) * u) * pi / 180.0f;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(raioInterno * c, yMax, raioInterno * s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioExterno * c, yMax, raioExterno * s);
    }
    glEnd();

    // Superficie inferior
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, -1.0f, 0.0f);

    for (i = 0; i <= divisoes; ++i){
        GLfloat u = (GLfloat)i / divisoes;
        GLfloat angulo = (anguloInicial + (anguloFinal - anguloInicial) * u) * pi / 180.0f;
        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(raioExterno * c, yMin, raioExterno * s);
        glTexCoord2f(u, 1.0f);
        glVertex3f(raioInterno * c, yMin, raioInterno * s);
    }
    glEnd();

    // Fechar as extremidades dos segmentos parciais
    if (anguloFinal - anguloInicial < 359.99f){
        GLfloat a = anguloInicial * pi / 180.0f;
        GLfloat b = anguloFinal * pi / 180.0f;

        GLfloat ca = cosf(a);
        GLfloat sa = sinf(a);
        GLfloat cb = cosf(b);
        GLfloat sb = sinf(b);

        glBegin(GL_QUADS);
        // Extremidade inicial
        glNormal3f(sa, 0.0f, -ca);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(raioInterno * ca, yMin, raioInterno * sa);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(raioExterno * ca, yMin, raioExterno * sa);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(raioExterno * ca, yMax, raioExterno * sa);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(raioInterno * ca, yMax, raioInterno * sa);

        // Extremidade final
        glNormal3f(-sb, 0.0f, cb);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(raioExterno * cb, yMin, raioExterno * sb);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(raioInterno * cb, yMin, raioInterno * sb);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(raioInterno * cb, yMax, raioInterno * sb);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(raioExterno * cb, yMax, raioExterno * sb);
        glEnd();
    }
}

static void desenharValvulaBotijao(void){
    GLfloat yBase = BOTIJAO_ALTURA - BOTIJAO_ALTURA_ARO_SUPERIOR;
    GLfloat yCorpo = BOTIJAO_VALVULA_ALTURA_BASE;
    GLfloat yHaste = yCorpo + BOTIJAO_VALVULA_ALTURA_CORPO;
    GLfloat yRegistro = yHaste + BOTIJAO_VALVULA_ALTURA_HASTE;
    GLfloat yTopo = yRegistro + BOTIJAO_VALVULA_ALTURA_REGISTRO;
    GLfloat yConexao = yCorpo + BOTIJAO_VALVULA_ALTURA_CORPO * 0.5f;

    glPushMatrix();
    glTranslatef(0.0f, yBase, 0.0f);

    // Base de fixacao
    glColor3f(0.48f, 0.46f, 0.40f);
    desenharCilindroEntrePontos(0.0f, -0.005f, 0.0f, 0.0f, yCorpo, 0.0f, BOTIJAO_VALVULA_RAIO_BASE, BOTIJAO_VALVULA_RAIO_BASE, BOTIJAO_VALVULA_DIVISOES);
    glPushMatrix();
    glTranslatef(0.0f, yCorpo, 0.0f);
    desenharDiscoHorizontal(BOTIJAO_VALVULA_RAIO_BASE, BOTIJAO_VALVULA_DIVISOES);
    glPopMatrix();

    // Corpo da valvula em latao
    glColor3f(0.65f, 0.52f, 0.28f);
    desenharCilindroEntrePontos(0.0f, yCorpo, 0.0f, 0.0f, yHaste, 0.0f, BOTIJAO_VALVULA_RAIO_CORPO, BOTIJAO_VALVULA_RAIO_CORPO, BOTIJAO_VALVULA_DIVISOES);
    glPushMatrix();
    glTranslatef(0.0f, yHaste, 0.0f);
    desenharDiscoHorizontal(BOTIJAO_VALVULA_RAIO_CORPO, BOTIJAO_VALVULA_DIVISOES);
    glPopMatrix();

    // Conexao lateral
    desenharCilindroEntrePontos(0.0f, yConexao, 0.0f, BOTIJAO_VALVULA_COMPRIMENTO_CONEXAO, yConexao, 0.0f, BOTIJAO_VALVULA_RAIO_CONEXAO, BOTIJAO_VALVULA_RAIO_CONEXAO, BOTIJAO_VALVULA_DIVISOES);

    // Face externa escura da conexao
    glColor3f(0.20f, 0.18f, 0.14f);
    glPushMatrix();
    glTranslatef(BOTIJAO_VALVULA_COMPRIMENTO_CONEXAO, yConexao, 0.0f);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
    desenharDiscoHorizontal(BOTIJAO_VALVULA_RAIO_CONEXAO, BOTIJAO_VALVULA_DIVISOES);
    glPopMatrix();

    // Haste superior
    glColor3f(0.55f, 0.55f, 0.53f);
    desenharCilindroEntrePontos(0.0f, yHaste, 0.0f, 0.0f, yRegistro, 0.0f, BOTIJAO_VALVULA_RAIO_HASTE, BOTIJAO_VALVULA_RAIO_HASTE, BOTIJAO_VALVULA_DIVISOES);

    // Registro
    glColor3f(0.30f, 0.30f, 0.31f);
    desenharCilindroEntrePontos(0.0f, yRegistro, 0.0f, 0.0f, yTopo, 0.0f, BOTIJAO_VALVULA_RAIO_REGISTRO, BOTIJAO_VALVULA_RAIO_REGISTRO, BOTIJAO_VALVULA_DIVISOES);

    // Fechamento superior do registro
    glPushMatrix();
    glTranslatef(0.0f, yTopo, 0.0f);
    desenharDiscoHorizontal(BOTIJAO_VALVULA_RAIO_REGISTRO, BOTIJAO_VALVULA_DIVISOES);
    glPopMatrix();

    // Fechamento inferior do registro
    glPushMatrix();
    glTranslatef(0.0f, yRegistro, 0.0f);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    desenharDiscoHorizontal(BOTIJAO_VALVULA_RAIO_REGISTRO, BOTIJAO_VALVULA_DIVISOES);
    glPopMatrix();
    glPopMatrix();
}

static void desenharAroSuperiorBotijao(void){
    GLfloat raioExterno = BOTIJAO_RAIO_ARO_SUPERIOR;
    GLfloat raioInterno = raioExterno - BOTIJAO_ESPESSURA_ARO;
    GLfloat altura = BOTIJAO_CURVATURA_SUPERIOR;
    GLfloat yCentro = BOTIJAO_ALTURA - BOTIJAO_ALTURA_ARO_SUPERIOR - altura;
    GLfloat proporcao = raioExterno / BOTIJAO_RAIO;

    // Encaixe com a extremidade superior
    GLfloat yBase = yCentro + altura * sqrtf(1.0f - proporcao * proporcao) - 0.002f;
    GLfloat yTopo = BOTIJAO_ALTURA;
    GLfloat yFaixa = yBase + BOTIJAO_ALTURA_ABERTURA;
    GLfloat metadeAbertura = BOTIJAO_ANGULO_ABERTURA * 0.5f;

    // Cor metalica semelhante ao aro inferior
    glColor3f(0.52f, 0.53f, 0.54f);

    // Faixa circular superior completa
    desenharSegmentoAroBotijao(raioExterno, raioInterno, yFaixa, yTopo, 0.0f, 360.0f);

    // Primeiro suporte lateral
    desenharSegmentoAroBotijao(raioExterno, raioInterno, yBase, yFaixa, metadeAbertura, 180.0f - metadeAbertura);

    // Segundo suporte lateral
    desenharSegmentoAroBotijao(raioExterno, raioInterno, yBase, yFaixa, 180.0f + metadeAbertura, 360.0f - metadeAbertura);
}

static void desenharBotijao(GLfloat x, GLfloat y, GLfloat z, GLfloat rotacao, GLfloat escala){
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotacao, 0.0f, 1.0f, 0.0f);
    glScalef(escala, escala, escala);

    desenharCorpoBotijao();
    desenharExtremidadeInferiorBotijao();
    desenharExtremidadeSuperiorBotijao();
    desenharAroInferiorBotijao();
    desenharAroSuperiorBotijao();
    desenharValvulaBotijao();

    glPopMatrix();
}

void desenharBotijoes(void){
    int i;

    for (i = 0; i < NUM_BOTIJOES; ++i){
        desenharBotijao(botijoes[i].x, botijoes[i].y, botijoes[i].z, botijoes[i].rotacao, botijoes[i].escala);
    }
}

int colisaoBotijoes(GLfloat x, GLfloat z, GLfloat pes){
    int i;

    for (i = 0; i < NUM_BOTIJOES; ++i){
        GLfloat escala = botijoes[i].escala;
        GLfloat raio = BOTIJAO_RAIO * escala;
        GLfloat yMin = botijoes[i].y;
        GLfloat yMax = botijoes[i].y + BOTIJAO_ALTURA * escala;

        if (colisaoCilindro(x, z, pes, botijoes[i].x, botijoes[i].z, yMin, yMax, raio))
            return 1;
    }
    return 0;
}