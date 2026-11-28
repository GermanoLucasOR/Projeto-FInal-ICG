#include "vasos.h"
#include "geometria.h"
#include "colisoes.h"

#include <math.h>

// Caracteristicas dos vasos de plantas
#define VASO_ALTURA 0.45
#define VASO_RAIO_INFERIOR 0.18
#define VASO_RAIO_SUPERIOR 0.28
#define VASO_ESPESSURA 0.025
#define VASO_ALTURA_BORDA 0.06
#define VASO_DIVISOES_ANGULARES 48
#define VASO_ESPESSURA_BORDA 0.025
#define VASO_RECUO_TERRA 0.045

// Caracteristicas da planta
#define PLANTA_ALTURA_CAULE 0.55
#define PLANTA_RAIO_CAULE 0.012
#define PLANTA_RAIO_RAMO 0.006
#define PLANTA_NUM_RAMOS 6
#define PLANTA_COMPRIMENTO_RAMO 0.22
#define PLANTA_DIVISOES_CILINDRO 12
#define PLANTA_COMPRIMENTO_FOLHA 0.20
#define PLANTA_LARGURA_FOLHA 0.10
#define PLANTA_CURVATURA_FOLHA 0.025
#define PLANTA_DIVISOES_FOLHA 12
#define PLANTA_FOLHAS_POR_RAMO 3

static void desenharFolha(GLfloat comprimento, GLfloat largura, GLfloat curvatura){
    int i, lado;

    for (lado = -1; lado <= 1; lado += 2){
        glBegin(GL_QUAD_STRIP);

        for (i = 0; i <= PLANTA_DIVISOES_FOLHA; ++i){
            GLfloat t = (GLfloat)i / PLANTA_DIVISOES_FOLHA;

            GLfloat z = comprimento * t;

            // Perfil da largura da folha
            GLfloat perfil = sinf(pi * t);

            GLfloat x = lado * largura * 0.5f * perfil;

            // Altura da nervura central
            GLfloat yCentro = curvatura * perfil;

            // Curvatura das extremidades laterais
            GLfloat yBorda = yCentro - largura * 0.18f * perfil;

            GLfloat inclinacao = curvatura * pi * cosf(pi * t) / comprimento;

            GLfloat nx = lado * 0.36f;
            GLfloat ny = 1.0f;
            GLfloat nz = -inclinacao;

            GLfloat n = sqrtf(nx * nx + ny * ny + nz * nz);

            glNormal3f(nx / n, ny / n, nz / n);

            // Nervura central mais clara
            glColor3f(0.30f, 0.55f, 0.15f);

            glTexCoord2f(0.5f, t);
            glVertex3f(0.0f, yCentro, z);

            // Extremidade lateral mais escura
            if (lado == -1)
                glColor3f(0.12f, 0.36f, 0.08f);
            else
                glColor3f(0.17f, 0.43f, 0.10f);

            glTexCoord2f(0.5f + lado * 0.5f * perfil, t
            );

            glVertex3f(x, yBorda, z);
        }
        glEnd();
    }
}

static void desenharFolhaPosicionada(GLfloat x, GLfloat y, GLfloat z, GLfloat angulo, GLfloat inclinacao, GLfloat escala){
    glPushMatrix();
    glTranslatef(x, y, z);

    glRotatef(angulo, 0.0f, 1.0f, 0.0f);
    glRotatef(inclinacao, 1.0f, 0.0f, 0.0f);

    glScalef(escala, escala, escala);

    desenharFolha(PLANTA_COMPRIMENTO_FOLHA, PLANTA_LARGURA_FOLHA, PLANTA_CURVATURA_FOLHA);
    glPopMatrix();
}

static void desenharFolhasPlanta(void){
    int i, j;

    GLfloat yBase = VASO_ALTURA - VASO_RECUO_TERRA;

    for (i = 0; i < PLANTA_NUM_RAMOS; ++i){
        GLfloat t = (GLfloat)i / (PLANTA_NUM_RAMOS - 1);

        // Mesma altura utilizada nos ramos
        GLfloat y = yBase + PLANTA_ALTURA_CAULE * (0.20f + 0.65f * t);

        // Mesmo angulo utilizado nos ramos
        GLfloat angulo = i * 137.5f * pi / 180.0f;

        // Mesmo comprimento dos ramos
        GLfloat comprimento = PLANTA_COMPRIMENTO_RAMO * (1.0f - 0.45f * t);

        GLfloat xFinal = comprimento * cosf(angulo);

        GLfloat zFinal = comprimento * sinf(angulo);

        GLfloat yFinal = y + comprimento * 0.55f;

        // Orientacao da folha em graus
        GLfloat rotacao = 90.0f - angulo * 180.0f / pi;

        for (j = 0; j < PLANTA_FOLHAS_POR_RAMO; ++j){
            GLfloat s = (GLfloat)j / (PLANTA_FOLHAS_POR_RAMO - 1);

            // Posicao ao longo do ramo
            GLfloat p = 0.40f + 0.60f * s;

            GLfloat xFolha = xFinal * p;
            GLfloat zFolha = zFinal * p;

            GLfloat yFolha = y + (yFinal - y) * p;

            GLfloat desvio;

            GLfloat escala = (1.0f - 0.30f * t) * (1.0f - 0.20f * s);

            // Alternar a orientacao das folhas
            if (j == PLANTA_FOLHAS_POR_RAMO - 1)
                desvio = 0.0f;
            else if (j % 2 == 0)
                desvio = -45.0f;
            else
                desvio = 45.0f;

            desenharFolhaPosicionada(xFolha, yFolha, zFolha, rotacao + desvio, -15.0f + 25.0f * s, escala);
        }
    }

    // Folha na extremidade do caule central
    desenharFolhaPosicionada(0.0f, yBase + PLANTA_ALTURA_CAULE, 0.0f, 35.0f, -55.0f, 0.65f);
}

static void desenharCaulePlanta(void){
    GLfloat yBase = VASO_ALTURA - VASO_RECUO_TERRA;

    GLfloat yTopo = yBase + PLANTA_ALTURA_CAULE;

    // Cor verde do caule
    glColor3f(0.24f, 0.40f, 0.12f);

    desenharCilindroEntrePontos(
        0.0f, yBase - 0.005f, 0.0f,
        0.0f, yTopo, 0.0f,
        PLANTA_RAIO_CAULE,
        PLANTA_RAIO_CAULE * 0.35f,
        PLANTA_DIVISOES_CILINDRO
    );
}

static void desenharRamosPlanta(void){
    int i;

    GLfloat yBase = VASO_ALTURA -
                    VASO_RECUO_TERRA;

    glColor3f(0.28f, 0.45f, 0.14f);

    for (i = 0; i < PLANTA_NUM_RAMOS; ++i)
    {
        // Distribuicao vertical dos ramos
        GLfloat t = (GLfloat)i /
                    (PLANTA_NUM_RAMOS - 1);

        GLfloat y = yBase +
                    PLANTA_ALTURA_CAULE *
                    (0.20f + 0.65f * t);

        // Distribuicao angular dos ramos
        GLfloat angulo =
            i * 137.5f * pi / 180.0f;

        // Ramos superiores mais curtos
        GLfloat comprimento =
            PLANTA_COMPRIMENTO_RAMO *
            (1.0f - 0.45f * t);

        // Coordenadas da extremidade
        GLfloat xFinal =
            comprimento * cosf(angulo);

        GLfloat zFinal =
            comprimento * sinf(angulo);

        GLfloat yFinal =
            y + comprimento * 0.55f;

        desenharCilindroEntrePontos(
            0.0f, y, 0.0f,
            xFinal, yFinal, zFinal,
            PLANTA_RAIO_RAMO,
            PLANTA_RAIO_RAMO * 0.30f,
            PLANTA_DIVISOES_CILINDRO
        );
    }
}

static void desenharPlanta(void){
    desenharCaulePlanta();
    desenharRamosPlanta();
    desenharFolhasPlanta();
}

static void desenharTerraVaso(void){
    int j;

    // Altura da superficie da terra
    GLfloat y = VASO_ALTURA - VASO_RECUO_TERRA;

    // Inclinacao da parede do vaso
    GLfloat inclinacao = (VASO_RAIO_SUPERIOR - VASO_RAIO_INFERIOR) / VASO_ALTURA;

    // Raio interno na altura da terra
    GLfloat raio = VASO_RAIO_INFERIOR + inclinacao * y - VASO_ESPESSURA;

    // Cor marrom escura da terra
    glColor3f(0.25f, 0.15f, 0.08f);

    glBegin(GL_TRIANGLE_FAN);

    // Normal apontando para cima
    glNormal3f(0.0f, 1.0f, 0.0f);

    // Centro da superficie
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(0.0f, y, 0.0f);

    // Contorno circular
    for (j = VASO_DIVISOES_ANGULARES; j >= 0; --j){
        GLfloat u = (GLfloat)j / VASO_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(0.5f + 0.5f * c, 0.5f + 0.5f * s);

        glVertex3f(raio * c, y, raio * s);
    }
    glEnd();
}

static void desenharCorpoVaso(void){
    int j;

    GLfloat inclinacao = (VASO_RAIO_SUPERIOR - VASO_RAIO_INFERIOR) / VASO_ALTURA;

    GLfloat n = sqrtf(1.0f + inclinacao * inclinacao);

    // Cor de barro
    glColor3f(0.65f, 0.30f, 0.15f);
    glBegin(GL_QUAD_STRIP);

    for (j = 0; j <= VASO_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / VASO_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        // Normal da superficie inclinada
        glNormal3f(c / n, -inclinacao / n, s / n);

        // Vertice inferior
        glTexCoord2f(u, 0.0f);
        glVertex3f(VASO_RAIO_INFERIOR * c, 0.0f, VASO_RAIO_INFERIOR * s);

        // Vertice superior
        glTexCoord2f(u, 1.0f);
        glVertex3f(VASO_RAIO_SUPERIOR * c, VASO_ALTURA, VASO_RAIO_SUPERIOR * s);
    }
    glEnd();
}

static void desenharInteriorVaso(void){
    int j;

    GLfloat y1 = VASO_ESPESSURA;
    GLfloat y2 = VASO_ALTURA;

    GLfloat inclinacao = (VASO_RAIO_SUPERIOR - VASO_RAIO_INFERIOR) / VASO_ALTURA;

    GLfloat r1 = VASO_RAIO_INFERIOR + inclinacao * y1 - VASO_ESPESSURA;

    GLfloat r2 = VASO_RAIO_SUPERIOR - VASO_ESPESSURA;

    GLfloat n = sqrtf(1.0f + inclinacao * inclinacao);

    // Barro interno mais escuro
    glColor3f(0.48f, 0.21f, 0.10f);

    glBegin(GL_QUAD_STRIP);

    for (j = 0; j <= VASO_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / VASO_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        // Normal apontando para dentro
        glNormal3f(-c / n, inclinacao / n, -s / n);

        // Vertice superior
        glTexCoord2f(u, 1.0f);
        glVertex3f(r2 * c, y2, r2 * s);

        // Vertice inferior
        glTexCoord2f(u, 0.0f);
        glVertex3f(r1 * c, y1, r1 * s);
    }

    glEnd();
}

static void desenharBordaVaso(void){
    int j;

    GLfloat y1 = VASO_ALTURA - VASO_ALTURA_BORDA;
    GLfloat y2 = VASO_ALTURA;

    GLfloat raioExterno = VASO_RAIO_SUPERIOR + VASO_ESPESSURA_BORDA;

    GLfloat raioInterno = VASO_RAIO_SUPERIOR - VASO_ESPESSURA;

    GLfloat inclinacao = (VASO_RAIO_SUPERIOR - VASO_RAIO_INFERIOR) / VASO_ALTURA;

    GLfloat raioInferior = VASO_RAIO_INFERIOR + inclinacao * y1;

    // Cor da borda
    glColor3f(0.70f, 0.34f, 0.17f);

    // Superficie externa da borda
    glBegin(GL_QUAD_STRIP);

    for (j = 0; j <= VASO_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / VASO_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glNormal3f(c, 0.0f, s);

        glTexCoord2f(u, 0.0f);
        glVertex3f(raioExterno * c, y1, raioExterno * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(raioExterno * c, y2, raioExterno * s);
    }
    glEnd();

    // Superficie superior da borda
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);

    for (j = 0; j <= VASO_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / VASO_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(raioInterno * c, y2, raioInterno * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(raioExterno * c, y2, raioExterno * s);
    }
    glEnd();

    // Superficie inferior da borda
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, -1.0f, 0.0f);

    for (j = 0; j <= VASO_DIVISOES_ANGULARES; ++j){
        GLfloat u = (GLfloat)j / VASO_DIVISOES_ANGULARES;

        GLfloat angulo = 2.0f * pi * u;

        GLfloat c = cosf(angulo);
        GLfloat s = sinf(angulo);

        glTexCoord2f(u, 0.0f);
        glVertex3f(raioExterno * c, y1, raioExterno * s);

        glTexCoord2f(u, 1.0f);
        glVertex3f(raioInferior * c, y1, raioInferior * s);
    }
    glEnd();
}

static void desenharVaso(GLfloat x, GLfloat y, GLfloat z, GLfloat escala){
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(escala, escala, escala);

    // Partes do vaso
    desenharCorpoVaso();
    desenharInteriorVaso();
    desenharBordaVaso();

    // Terra e planta
    desenharTerraVaso();
    desenharPlanta();

    glPopMatrix();
}

typedef struct{
    GLfloat x;
    GLfloat y;
    GLfloat z;
    GLfloat escala;
} Vaso;

#define NUM_VASOS 5

static Vaso vasos[NUM_VASOS] = {
    {5.6, 0.55, 0.95, 1.0},
    {5.6, 0.55, -1.5, 1.0},
    {5.6, 0.0, 3.5, 1.0},
    {5.6, 0.0, 4.5, 1.0},
    {4.55, 0.0, -8.6, 1.0}
};

void desenharVasos(void){
    int i;

    for (i = 0; i < NUM_VASOS; ++i){
        desenharVaso(vasos[i].x, vasos[i].y, vasos[i].z, vasos[i].escala);
    }
}

int colisaoVasos(GLfloat x, GLfloat z, GLfloat pes){
    int i;

    for (i = 0; i < NUM_VASOS; ++i){
        GLfloat escala = vasos[i].escala;

        // Raio externo da borda do vaso
        GLfloat raio = (VASO_RAIO_SUPERIOR + VASO_ESPESSURA_BORDA) * escala;

        // Limites verticais do vaso
        GLfloat yMin = vasos[i].y;

        GLfloat yMax = vasos[i].y + VASO_ALTURA * escala;

        // Verificar colisao com o vaso atual
        if (colisaoCilindro(x, z, pes, vasos[i].x, vasos[i].z, yMin, yMax, raio)){
            return 1;
        }
    }
    return 0;
}