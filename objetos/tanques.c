#include "tanques.h"
#include "geometria.h"
#include "colisoes.h"

#include <math.h>

// Caracteristicas dos tanques de lavar roupa
#define TANQUE_LARGURA 1.20
#define TANQUE_PROFUNDIDADE 0.70
#define TANQUE_ALTURA 1.10
#define TANQUE_PROFUNDIDADE_CUBA 0.30
#define TANQUE_ESPESSURA_PAREDE 0.08
#define TANQUE_ESPESSURA_FUNDO 0.10
#define TANQUE_LARGURA_ESFREGADOR 0.40
#define TANQUE_ESPESSURA_SUPORTE 0.15
#define TANQUE_ALTURA_BORDA 0.05
#define TANQUE_AVANCO_BORDA 0.025
#define TANQUE_RECUO_ESFREGADOR 0.005
#define TANQUE_DESNIVEL_ESFREGADOR 0.18
#define TANQUE_ESPESSURA_ESFREGADOR 0.06
#define TANQUE_NUM_RANHURAS 10
#define TANQUE_ALTURA_RANHURA 0.012
#define TANQUE_LARGURA_RANHURA 0.025
#define TANQUE_RECUO_RANHURAS 0.025
#define TANQUE_RAIO_RALO 0.045
#define TANQUE_ESPESSURA_RALO 0.008
#define TANQUE_RAIO_ORIFICIO 0.006
#define TANQUE_DIVISOES_RALO 32
#define TANQUE_NUM_ORIFICIOS 5

// Caracteristicas da torneira
#define TORNEIRA_RAIO_BASE 0.045
#define TORNEIRA_ALTURA_BASE 0.025
#define TORNEIRA_RAIO_TUBO 0.018
#define TORNEIRA_ALTURA 0.25
#define TORNEIRA_COMPRIMENTO 0.18
#define TORNEIRA_ALTURA_BICO 0.06
#define TORNEIRA_RAIO_REGISTRO 0.012
#define TORNEIRA_LARGURA_REGISTRO 0.12
#define TORNEIRA_DIVISOES 24

typedef struct{
    GLfloat x;
    GLfloat y;
    GLfloat z;
    GLfloat rotacao;
    GLfloat escala;
} Tanque;

#define NUM_TANQUES 2

static Tanque tanques[NUM_TANQUES] = {
    {-3.15f, 0.0f, -5.15f, 90.0f, 1.0f},
    {-3.15f, 0.0f, -3.9f, 90.0f, 1.0f}
};

static void desenharSuportesTanque(void){
    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;

    GLfloat alturaSuporte = TANQUE_ALTURA - TANQUE_PROFUNDIDADE_CUBA - TANQUE_ESPESSURA_FUNDO;

    // Cor de cimento
    glColor3f(0.65f, 0.65f, 0.62f);

    // Suporte esquerdo
    desenharBloco(-metadeX, -metadeX + TANQUE_ESPESSURA_SUPORTE, 0.0f, alturaSuporte, -metadeZ, metadeZ);

    // Suporte direito
    desenharBloco(metadeX - TANQUE_ESPESSURA_SUPORTE, metadeX, 0.0f, alturaSuporte, -metadeZ, metadeZ);
}

static void desenharFundoTanque(void){
    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;

    GLfloat ySuperior = TANQUE_ALTURA - TANQUE_PROFUNDIDADE_CUBA;

    GLfloat yInferior = ySuperior - TANQUE_ESPESSURA_FUNDO;

    // Cor de cimento
    glColor3f(0.65f, 0.65f, 0.62f);

    desenharBloco(-metadeX, metadeX, yInferior, ySuperior, -metadeZ, metadeZ);
}

static void desenharParedesTanque(void){
    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;

    GLfloat espessura = TANQUE_ESPESSURA_PAREDE;

    GLfloat yInferior = TANQUE_ALTURA - TANQUE_PROFUNDIDADE_CUBA;

    GLfloat ySuperior = TANQUE_ALTURA - TANQUE_ALTURA_BORDA;

    // Cor de cimento
    glColor3f(0.65f, 0.65f, 0.62f);

    // Parede esquerda
    desenharBloco(-metadeX, -metadeX + espessura, yInferior, ySuperior, -metadeZ, metadeZ);

    // Parede direita
    desenharBloco(metadeX - espessura, metadeX, yInferior, ySuperior, -metadeZ, metadeZ);

    // Parede traseira
    desenharBloco(-metadeX + espessura, metadeX - espessura, yInferior, ySuperior, -metadeZ, -metadeZ + espessura);

    // Parede frontal
    desenharBloco(-metadeX + espessura, metadeX - espessura, yInferior, ySuperior, metadeZ - espessura, metadeZ);
}

static void desenharBordasTanque(void){
    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;

    GLfloat espessura = TANQUE_ESPESSURA_PAREDE;
    GLfloat avanco = TANQUE_AVANCO_BORDA;

    // Limites externos da borda
    GLfloat xMin = -metadeX - avanco;
    GLfloat xMax =  metadeX + avanco;

    GLfloat zMin = -metadeZ - avanco;
    GLfloat zMax =  metadeZ + avanco;

    // Limites internos da cuba
    GLfloat xInternoMin = -metadeX + espessura;
    GLfloat xInternoMax =  metadeX - espessura;

    GLfloat zInternoMin = -metadeZ + espessura;
    GLfloat zInternoMax =  metadeZ - espessura;

    // Limites verticais
    GLfloat yMin = TANQUE_ALTURA - TANQUE_ALTURA_BORDA;

    GLfloat yMax = TANQUE_ALTURA;

    // Cor de cimento ligeiramente mais clara
    glColor3f(0.72f, 0.72f, 0.69f);

    // Borda esquerda
    desenharBloco(xMin, xInternoMin, yMin, yMax, zMin, zMax);

    // Borda direita
    desenharBloco(xInternoMax, xMax, yMin, yMax, zMin, zMax);

    // Borda traseira
    desenharBloco(xInternoMin, xInternoMax, yMin, yMax, zMin, zInternoMin);

    // Borda frontal
    desenharBloco(xInternoMin, xInternoMax, yMin, yMax, zInternoMax, zMax);
}

static void desenharEsfregadorTanque(void){
    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;

    GLfloat recuo = TANQUE_RECUO_ESFREGADOR;
    GLfloat parede = TANQUE_ESPESSURA_PAREDE;
    GLfloat espessura = TANQUE_ESPESSURA_ESFREGADOR;

    // Limites horizontais
    GLfloat xMax = metadeX - parede;
    GLfloat xMin = xMax - TANQUE_LARGURA_ESFREGADOR;

    GLfloat zMin = -metadeZ + parede + recuo;
    GLfloat zMax = metadeZ - parede - recuo;

    // Alturas da superficie inclinada
    GLfloat yTraseiro = TANQUE_ALTURA - recuo;
    GLfloat yFrontal = yTraseiro - TANQUE_DESNIVEL_ESFREGADOR;

    // Calculo da normal da superficie inclinada
    GLfloat profundidade = zMax - zMin;
    GLfloat inclinacao = (yTraseiro - yFrontal) / profundidade;
    GLfloat comprimentoNormal = sqrtf(1.0f + inclinacao * inclinacao);

    GLfloat ny = 1.0f / comprimentoNormal;
    GLfloat nz = inclinacao / comprimentoNormal;

    glColor3f(0.68f, 0.68f, 0.65f);
    glBegin(GL_QUADS);
        // Face superior inclinada
        glNormal3f(0.0f, ny, nz);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(xMin, yTraseiro, zMin);
        glTexCoord2f(0.0f, 1.0f);
        glVertex3f(xMin, yFrontal, zMax);
        glTexCoord2f(1.0f, 1.0f);
        glVertex3f(xMax, yFrontal, zMax);
        glTexCoord2f(1.0f, 0.0f);
        glVertex3f(xMax, yTraseiro, zMin);

        // Face inferior inclinada
        glNormal3f(0.0f, -ny, -nz);
        glVertex3f(xMin, yTraseiro - espessura, zMin);
        glVertex3f(xMax, yTraseiro - espessura, zMin);
        glVertex3f(xMax, yFrontal - espessura, zMax);
        glVertex3f(xMin, yFrontal - espessura, zMax);

        // Face lateral esquerda
        glNormal3f(-1.0f, 0.0f, 0.0f);

        glVertex3f(xMin, yTraseiro, zMin);
        glVertex3f(xMin, yTraseiro - espessura, zMin);
        glVertex3f(xMin, yFrontal - espessura, zMax);
        glVertex3f(xMin, yFrontal, zMax);

        // Face lateral direita
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(xMax, yTraseiro, zMin);
        glVertex3f(xMax, yFrontal, zMax);
        glVertex3f(xMax, yFrontal - espessura, zMax);
        glVertex3f(xMax, yTraseiro - espessura, zMin);

        // Face traseira
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(xMin, yTraseiro, zMin);
        glVertex3f(xMax, yTraseiro, zMin);
        glVertex3f(xMax, yTraseiro - espessura, zMin);
        glVertex3f(xMin, yTraseiro - espessura, zMin);

        // Face frontal
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(xMin, yFrontal, zMax);
        glVertex3f(xMin, yFrontal - espessura, zMax);
        glVertex3f(xMax, yFrontal - espessura, zMax);
        glVertex3f(xMax, yFrontal, zMax);

    glEnd();
}

static void desenharRanhurasTanque(void){
    int i;

    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;

    GLfloat parede = TANQUE_ESPESSURA_PAREDE;
    GLfloat recuo = TANQUE_RECUO_ESFREGADOR;

    // Limites do esfregador
    GLfloat xMax = metadeX - parede;
    GLfloat xMin = xMax - TANQUE_LARGURA_ESFREGADOR;

    GLfloat zMin = -metadeZ + parede + recuo;
    GLfloat zMax = metadeZ - parede - recuo;

    // Alturas do esfregador
    GLfloat yTraseiro = TANQUE_ALTURA - recuo;
    GLfloat yFrontal = yTraseiro - TANQUE_DESNIVEL_ESFREGADOR;

    // Dimensoes e inclinacao
    GLfloat profundidade = zMax - zMin;
    GLfloat inclinacao = (yTraseiro - yFrontal) / profundidade;
    GLfloat angulo = atanf(inclinacao) * 180.0f / pi;

    // Dimensoes das ranhuras
    GLfloat largura = TANQUE_LARGURA_RANHURA;
    GLfloat altura = TANQUE_ALTURA_RANHURA;

    // Limites da distribuicao
    GLfloat inicio = zMin + TANQUE_RECUO_RANHURAS;
    GLfloat fim = zMax - TANQUE_RECUO_RANHURAS;

    // Cor dos relevos
    glColor3f(0.70f, 0.70f, 0.67f);

    for (i = 0; i < TANQUE_NUM_RANHURAS; ++i){
        GLfloat t = (GLfloat)i / (TANQUE_NUM_RANHURAS - 1);

        // Posicao da ranhura
        GLfloat z = inicio + (fim - inicio) * t;

        // Altura correspondente na superficie
        GLfloat y = yTraseiro - inclinacao * (z - zMin);

        glPushMatrix();

        glTranslatef(0.0f, y, z);
        glRotatef(angulo, 1.0f, 0.0f, 0.0f);

        desenharBloco(xMin + 0.01f, xMax - 0.01f, -0.002f, altura, -largura * 0.5f, largura * 0.5f);

        glPopMatrix();
    }
}

static void desenharRaloTanque(void){
    int i;

    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat parede = TANQUE_ESPESSURA_PAREDE;

    // Limites da regiao livre da cuba
    GLfloat xMin = -metadeX + parede;
    GLfloat xMax = metadeX - parede - TANQUE_LARGURA_ESFREGADOR;

    // Posicao central do ralo
    GLfloat x = (xMin + xMax) * 0.5f;
    GLfloat y = TANQUE_ALTURA - TANQUE_PROFUNDIDADE_CUBA;
    GLfloat z = 0.0f;

    GLfloat raioInterno = TANQUE_RAIO_RALO - TANQUE_ESPESSURA_RALO;

    glPushMatrix();
    glTranslatef(x, y + 0.001f, z);

    // Disco metalico externo
    glColor3f(0.45f, 0.45f, 0.47f);
    desenharDiscoHorizontal(TANQUE_RAIO_RALO, TANQUE_DIVISOES_RALO);

    // Superficie metalica interna
    glTranslatef(0.0f, 0.001f, 0.0f);

    glColor3f(0.25f, 0.25f, 0.27f);
    desenharDiscoHorizontal(raioInterno, TANQUE_DIVISOES_RALO);

    // Orificios do ralo
    glColor3f(0.035f, 0.035f, 0.035f);

    for (i = 0; i < TANQUE_NUM_ORIFICIOS; ++i){
        GLfloat angulo = 2.0f * pi * i / TANQUE_NUM_ORIFICIOS;
        GLfloat distancia = raioInterno * 0.60f;

        GLfloat xOrificio = distancia * cosf(angulo);
        GLfloat zOrificio = distancia * sinf(angulo);

        glPushMatrix();
        glTranslatef(xOrificio, 0.001f, zOrificio);
        desenharDiscoHorizontal(TANQUE_RAIO_ORIFICIO, 16);
        glPopMatrix();
    }
    glPopMatrix();
}

static void desenharTorneiraTanque(void){
    GLfloat metadeX = TANQUE_LARGURA * 0.5f;
    GLfloat metadeZ = TANQUE_PROFUNDIDADE * 0.5f;
    GLfloat parede = TANQUE_ESPESSURA_PAREDE;

    // Limites da regiao livre da cuba
    GLfloat xMin = -metadeX + parede;
    GLfloat xMax = metadeX - parede - TANQUE_LARGURA_ESFREGADOR;

    // Posicao da torneira
    GLfloat x = (xMin + xMax) * 0.5f;
    GLfloat y = TANQUE_ALTURA;
    GLfloat z = -metadeZ + parede * 0.5f;

    GLfloat yBase = TORNEIRA_ALTURA_BASE;
    GLfloat yTopo = TORNEIRA_ALTURA;
    GLfloat zBico = TORNEIRA_COMPRIMENTO;
    GLfloat raio = TORNEIRA_RAIO_TUBO;

    glPushMatrix();
    glTranslatef(x, y, z);

    // Base metalica
    glColor3f(0.45f, 0.45f, 0.47f);

    desenharCilindroEntrePontos(0, 0, 0, 0, yBase, 0, TORNEIRA_RAIO_BASE, TORNEIRA_RAIO_BASE, TORNEIRA_DIVISOES);

    // Tampa superior da base
    glPushMatrix();
    glTranslatef(0, yBase, 0);
    desenharDiscoHorizontal(TORNEIRA_RAIO_BASE, TORNEIRA_DIVISOES);
    glPopMatrix();

    // Cor do corpo metalico
    glColor3f(0.60f, 0.60f, 0.63f);

    // Tubo vertical
    desenharCilindroEntrePontos(0, yBase, 0, 0, yTopo, 0, raio, raio, TORNEIRA_DIVISOES);

    // Tubo horizontal
    desenharCilindroEntrePontos(0, yTopo, 0, 0, yTopo, zBico, raio, raio, TORNEIRA_DIVISOES);

    // Bico voltado para baixo
    desenharCilindroEntrePontos(0, yTopo, zBico, 0, yTopo - TORNEIRA_ALTURA_BICO, zBico, raio, raio, TORNEIRA_DIVISOES);

    // Conexao entre o tubo vertical e horizontal
    glPushMatrix();
    glTranslatef(0, yTopo, 0);
    glutSolidSphere(raio, TORNEIRA_DIVISOES, 12);
    glPopMatrix();

    // Conexao entre o tubo horizontal e o bico
    glPushMatrix();
    glTranslatef(0, yTopo, zBico);
    glutSolidSphere(raio, TORNEIRA_DIVISOES, 12);
    glPopMatrix();

    // Registro da torneira
    GLfloat yRegistro = yTopo + 0.055f;
    GLfloat metadeRegistro = TORNEIRA_LARGURA_REGISTRO * 0.5f;

    glColor3f(0.50f, 0.50f, 0.53f);

    // Eixo vertical do registro
    desenharCilindroEntrePontos(0, yTopo, 0, 0, yRegistro, 0, TORNEIRA_RAIO_REGISTRO, TORNEIRA_RAIO_REGISTRO, TORNEIRA_DIVISOES);

    // Haste horizontal do registro
    desenharCilindroEntrePontos(-metadeRegistro, yRegistro, 0, metadeRegistro, yRegistro, 0, TORNEIRA_RAIO_REGISTRO, TORNEIRA_RAIO_REGISTRO, TORNEIRA_DIVISOES);

    // Extremidade esquerda
    glPushMatrix();
    glTranslatef(-metadeRegistro, yRegistro, 0);
    glutSolidSphere(TORNEIRA_RAIO_REGISTRO, 16, 12);
    glPopMatrix();

    // Extremidade direita
    glPushMatrix();
    glTranslatef(metadeRegistro, yRegistro, 0);
    glutSolidSphere(TORNEIRA_RAIO_REGISTRO, 16, 12);
    glPopMatrix();

    // Abertura da saida de agua
    glPushMatrix();
    glTranslatef(0, yTopo - TORNEIRA_ALTURA_BICO, zBico);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    glColor3f(0.08f, 0.08f, 0.08f);
    desenharDiscoHorizontal(raio, TORNEIRA_DIVISOES);
    glPopMatrix();
    glPopMatrix();
}

static void desenharTanque(GLfloat x, GLfloat y, GLfloat z, GLfloat rotacao, GLfloat escala){
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(rotacao, 0.0f, 1.0f, 0.0f);
    glScalef(escala, escala, escala);

    desenharSuportesTanque();
    desenharFundoTanque();
    desenharParedesTanque();
    desenharBordasTanque();
    desenharEsfregadorTanque();
    desenharRanhurasTanque();
    desenharRaloTanque();
    desenharTorneiraTanque();

    glPopMatrix();
}

void desenharTanques(void){
    int i;

    for (i = 0; i < NUM_TANQUES; ++i){
        desenharTanque(tanques[i].x, tanques[i].y, tanques[i].z, tanques[i].rotacao, tanques[i].escala);
    }
}

int colisaoTanques(GLfloat x, GLfloat z, GLfloat pes){
    int i;

    for (i = 0; i < NUM_TANQUES; ++i){
        GLfloat escala = tanques[i].escala;

        // Dimensoes horizontais incluindo as bordas
        GLfloat metadeX = (TANQUE_LARGURA * 0.5f + TANQUE_AVANCO_BORDA) * escala;
        GLfloat metadeZ = (TANQUE_PROFUNDIDADE * 0.5f + TANQUE_AVANCO_BORDA) * escala;

        // Limites verticais
        GLfloat yMin = tanques[i].y;
        GLfloat yMax = tanques[i].y + TANQUE_ALTURA * escala;

        if (colisaoCaixaOrientada(x, z, pes, tanques[i].x, tanques[i].z, tanques[i].rotacao, metadeX, metadeZ, yMin, yMax)){
            return 1;
        }
    }
    return 0;
}

