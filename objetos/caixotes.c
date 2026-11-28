#include "caixotes.h"
#include "geometria.h"
#include "colisoes.h"

// Caracteristicas dos caixotes
#define CAIXOTE_LARGURA 0.70
#define CAIXOTE_PROFUNDIDADE 0.50
#define CAIXOTE_ALTURA 0.45
#define CAIXOTE_ESPESSURA_TABUA 0.025
#define CAIXOTE_ESPACAMENTO_TABUAS 0.008
#define CAIXOTE_ESPESSURA_REFORCO 0.045
#define CAIXOTE_NUM_TABUAS_FUNDO 4
#define CAIXOTE_NUM_TABUAS_PAREDE 3
#define CAIXOTE_RAIO_PREGO 0.005
#define CAIXOTE_RECUO_PREGO 0.025
#define CAIXOTE_SALIENCIA_PREGO 0.001
#define CAIXOTE_DIVISOES_PREGO 12
#define CAIXOTE_NUM_TABUAS_TAMPA 4
#define CAIXOTE_ESPACAMENTO_TAMPA 0.002

typedef struct{
    GLfloat x;
    GLfloat y;
    GLfloat z;
    GLfloat rotacao;
    GLfloat escala;
} Caixote;

#define NUM_CAIXOTES 2

static Caixote caixotes[NUM_CAIXOTES] = {
    {5.6, 0.0, 0.95, 90.0, 1.2},
    {5.6, 0.0, -1.5, 90.0, 1.2}
};

static void desenharFundoCaixote(void){
    int i;

    GLfloat metadeX = CAIXOTE_LARGURA * 0.5f;
    GLfloat metadeZ = CAIXOTE_PROFUNDIDADE * 0.5f;

    GLfloat espessura = CAIXOTE_ESPESSURA_TABUA;
    GLfloat espacamento = CAIXOTE_ESPACAMENTO_TABUAS;

    // Calcular a largura de cada tabua
    GLfloat larguraTabua = (CAIXOTE_PROFUNDIDADE - (CAIXOTE_NUM_TABUAS_FUNDO - 1) * espacamento) / CAIXOTE_NUM_TABUAS_FUNDO;

    for (i = 0; i < CAIXOTE_NUM_TABUAS_FUNDO; ++i){
        GLfloat zMin = -metadeZ + i * (larguraTabua + espacamento);
        GLfloat zMax = zMin + larguraTabua;

        // Alternar tonalidades da madeira
        if (i % 2 == 0)
            glColor3f(0.58f, 0.38f, 0.20f);
        else
            glColor3f(0.62f, 0.42f, 0.24f);

        desenharBloco(-metadeX, metadeX, 0.0f, espessura, zMin, zMax);
    }
}

static void desenharParedesCaixote(void){
    int i;

    GLfloat metadeX = CAIXOTE_LARGURA * 0.5;
    GLfloat metadeZ = CAIXOTE_PROFUNDIDADE * 0.5;

    GLfloat espessura = CAIXOTE_ESPESSURA_TABUA;
    GLfloat espacamento = CAIXOTE_ESPACAMENTO_TABUAS;

    // Altura disponivel para as paredes
    GLfloat alturaParede = CAIXOTE_ALTURA - 2.0 * espessura;

    // Altura de cada tabua
    GLfloat alturaTabua = (alturaParede - (CAIXOTE_NUM_TABUAS_PAREDE - 1) * espacamento) / CAIXOTE_NUM_TABUAS_PAREDE;

    for (i = 0; i < CAIXOTE_NUM_TABUAS_PAREDE; ++i){
        GLfloat yMin = espessura + i * (alturaTabua + espacamento);
        GLfloat yMax = yMin + alturaTabua;

        // Alternar tonalidades da madeira
        if (i % 2 == 0)
            glColor3f(0.58f, 0.38f, 0.20f);
        else
            glColor3f(0.62f, 0.42f, 0.24f);

        // Parede frontal
        desenharBloco(-metadeX, metadeX, yMin, yMax, metadeZ - espessura, metadeZ);

        // Parede traseira
        desenharBloco(-metadeX, metadeX, yMin, yMax, -metadeZ, -metadeZ + espessura);

        // Parede esquerda
        desenharBloco(-metadeX, -metadeX + espessura, yMin, yMax, -metadeZ + espessura, metadeZ - espessura);

        // Parede direita
        desenharBloco(metadeX - espessura, metadeX, yMin, yMax, -metadeZ + espessura, metadeZ - espessura);
    }
}

static void desenharReforcosCaixote(void){
    GLfloat metadeX = CAIXOTE_LARGURA * 0.5f;
    GLfloat metadeZ = CAIXOTE_PROFUNDIDADE * 0.5f;

    GLfloat espessura = CAIXOTE_ESPESSURA_TABUA;
    GLfloat reforco = CAIXOTE_ESPESSURA_REFORCO;

    // Limites internos do caixote
    GLfloat xMin = -metadeX + espessura;
    GLfloat xMax = metadeX - espessura;

    GLfloat zMin = -metadeZ + espessura;
    GLfloat zMax = metadeZ - espessura;

    // Limites verticais
    GLfloat yMin = espessura;
    GLfloat yMax = CAIXOTE_ALTURA - espessura;

    // Madeira ligeiramente mais escura
    glColor3f(0.48f, 0.30f, 0.15f);

    // Reforco traseiro esquerdo
    desenharBloco(xMin, xMin + reforco, yMin, yMax, zMin, zMin + reforco);

    // Reforco traseiro direito
    desenharBloco(xMax - reforco, xMax, yMin, yMax, zMin, zMin + reforco);

    // Reforco frontal esquerdo
    desenharBloco(xMin, xMin + reforco, yMin, yMax, zMax - reforco, zMax);

    // Reforco frontal direito
    desenharBloco(xMax - reforco, xMax, yMin, yMax, zMax - reforco, zMax);
}

static void desenharPregoCaixote(GLfloat x, GLfloat y, GLfloat z, GLfloat rotacaoX, GLfloat rotacaoZ){
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotacaoX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotacaoZ, 0.0f, 0.0f, 1.0f);
    desenharDiscoHorizontal(CAIXOTE_RAIO_PREGO, CAIXOTE_DIVISOES_PREGO);
    glPopMatrix();
}

static void desenharPregosCaixote(void){
    int i, j;

    GLfloat metadeX = CAIXOTE_LARGURA * 0.5f;
    GLfloat metadeZ = CAIXOTE_PROFUNDIDADE * 0.5f;

    GLfloat espessura = CAIXOTE_ESPESSURA_TABUA;
    GLfloat espacamento = CAIXOTE_ESPACAMENTO_TABUAS;
    GLfloat reforco = CAIXOTE_ESPESSURA_REFORCO;
    GLfloat saliencia = CAIXOTE_SALIENCIA_PREGO;

    // Altura das tabuas
    GLfloat alturaParede = CAIXOTE_ALTURA - 2.0 * espessura;
    GLfloat alturaTabua = (alturaParede - (CAIXOTE_NUM_TABUAS_PAREDE - 1) * espacamento) / CAIXOTE_NUM_TABUAS_PAREDE;

    // Alinhamento com os reforcos internos
    GLfloat xEsquerdo = -metadeX + espessura + reforco * 0.5f;
    GLfloat xDireito = metadeX - espessura - reforco * 0.5f;

    GLfloat zTraseiro = -metadeZ + espessura + reforco * 0.5f;
    GLfloat zFrontal = metadeZ - espessura - reforco * 0.5f;

    // Cor metalica escura
    glColor3f(0.22f, 0.22f, 0.24f);

    for (i = 0; i < CAIXOTE_NUM_TABUAS_PAREDE; ++i){
        GLfloat yMin = espessura + i * (alturaTabua + espacamento);
        GLfloat yMax = yMin + alturaTabua;

        for (j = 0; j < 2; ++j){
            GLfloat y;

            if (j == 0)
                y = yMin + CAIXOTE_RECUO_PREGO;
            else
                y = yMax - CAIXOTE_RECUO_PREGO;

            // Parede frontal
            desenharPregoCaixote(xEsquerdo, y, metadeZ + saliencia, 90.0f, 0.0f);
            desenharPregoCaixote(xDireito, y, metadeZ + saliencia, 90.0f, 0.0f);

            // Parede traseira
            desenharPregoCaixote(xEsquerdo, y, -metadeZ - saliencia, -90.0f, 0.0f);
            desenharPregoCaixote(xDireito, y, -metadeZ - saliencia, -90.0f, 0.0f);

            // Parede esquerda
            desenharPregoCaixote(-metadeX - saliencia, y, zTraseiro, 0.0f, 90.0f);
            desenharPregoCaixote(-metadeX - saliencia, y, zFrontal, 0.0f, 90.0f);

            // Parede direita
            desenharPregoCaixote(metadeX + saliencia, y, zTraseiro, 0.0f, -90.0f);
            desenharPregoCaixote(metadeX + saliencia, y, zFrontal, 0.0f, -90.0f);
        }
    }
}

static void desenharTampaCaixote(void){
    int i;

    GLfloat metadeX = CAIXOTE_LARGURA * 0.5f;
    GLfloat metadeZ = CAIXOTE_PROFUNDIDADE * 0.5f;

    GLfloat espessura = CAIXOTE_ESPESSURA_TABUA;
    GLfloat espacamento = CAIXOTE_ESPACAMENTO_TAMPA;

    // Limites verticais da tampa
    GLfloat yMin = CAIXOTE_ALTURA - espessura;
    GLfloat yMax = CAIXOTE_ALTURA;

    // Largura de cada tabua
    GLfloat larguraTabua = (CAIXOTE_PROFUNDIDADE - (CAIXOTE_NUM_TABUAS_TAMPA - 1) * espacamento) / CAIXOTE_NUM_TABUAS_TAMPA;

    for (i = 0; i < CAIXOTE_NUM_TABUAS_TAMPA; ++i){
        GLfloat zMin = -metadeZ + i * (larguraTabua + espacamento);
        GLfloat zMax = zMin + larguraTabua;

        // Alternar tonalidades da madeira
        if (i % 2 == 0)
            glColor3f(0.58f, 0.38f, 0.20f);
        else
            glColor3f(0.62f, 0.42f, 0.24f);

        desenharBloco(-metadeX, metadeX, yMin, yMax, zMin, zMax);
    }
}

static void desenharCaixote(GLfloat x, GLfloat y, GLfloat z, GLfloat rotacao, GLfloat escala){
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(rotacao, 0.0f, 1.0f, 0.0f);
    glScalef(escala, escala, escala);

    desenharFundoCaixote();
    desenharParedesCaixote();
    desenharReforcosCaixote();
    desenharPregosCaixote();
    desenharTampaCaixote();

    glPopMatrix();
}

void desenharCaixotes(void){
    int i;

    for (i = 0; i < NUM_CAIXOTES; ++i){
        desenharCaixote(caixotes[i].x, caixotes[i].y, caixotes[i].z, caixotes[i].rotacao, caixotes[i].escala);
    }
}

int colisaoCaixotes(GLfloat x, GLfloat z, GLfloat pes){
    int i;

    for (i = 0; i < NUM_CAIXOTES; ++i){
        GLfloat escala = caixotes[i].escala;

        // Dimensoes horizontais
        GLfloat metadeX = CAIXOTE_LARGURA * 0.5f * escala;
        GLfloat metadeZ = CAIXOTE_PROFUNDIDADE * 0.5f * escala;

        // Limites verticais
        GLfloat yMin = caixotes[i].y;
        GLfloat yMax = caixotes[i].y + CAIXOTE_ALTURA * escala;

        // Verificar colisao com o caixote atual
        if (colisaoCaixaOrientada(x, z, pes, caixotes[i].x, caixotes[i].z, caixotes[i].rotacao, metadeX, metadeZ, yMin, yMax)){
            return 1;
        }
    }

    return 0;
}
