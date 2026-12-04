#include "colisoes.h"
#include "globais.h"

#include "objetos/barril.h"
#include "objetos/vasos.h"
#include "objetos/tanques.h"
#include "objetos/caixotes.h"
#include "objetos/botijoes.h"
#include "objetos/portas.h"
#include "objetos/janelas.h"

#include "objetos/moveisMadruga.h"
#include "objetos/moveisFlorinda.h"
#include "objetos/moveisClotilde.h"

#include <math.h>

// Colisao entre o cilindro do personagem e uma caixa 3D.
// A caixa pode representar uma parede, um suporte ou um degrau.
int colisaoCaixa(GLfloat x, GLfloat z, GLfloat pes,
                 GLfloat xMin, GLfloat xMax,
                 GLfloat yMin, GLfloat yMax,
                 GLfloat zMin, GLfloat zMax)
{
    GLfloat topoPersonagem = pes + alturaOlhos + 0.10;
    GLfloat proximoX, proximoZ, dx, dz;

    if (topoPersonagem <= yMin || pes >= yMax)
        return 0;

    proximoX = fmaxf(xMin, fminf(x, xMax));
    proximoZ = fmaxf(zMin, fminf(z, zMax));
    dx = x - proximoX;
    dz = z - proximoZ;
    return dx * dx + dz * dz < raioCamera * raioCamera;
}

int colisaoCaixaOrientada(GLfloat x, GLfloat z, GLfloat pes, 
                          GLfloat centroX, GLfloat centroZ, GLfloat rotacao, 
                          GLfloat metadeX, GLfloat metadeZ, GLfloat yMin, GLfloat yMax)
{
    GLfloat dx = x - centroX;
    GLfloat dz = z - centroZ;

    GLfloat angulo = rotacao * pi / 180.0f;

    GLfloat c = cosf(angulo);
    GLfloat s = sinf(angulo);

    // Transformacao para as coordenadas locais do objeto
    GLfloat xLocal = dx * c - dz * s;
    GLfloat zLocal = dx * s + dz * c;

    return colisaoCaixa(xLocal, zLocal, pes, -metadeX, metadeX, yMin, yMax, -metadeZ, metadeZ);
}

// Colisao entre o cilindro do personagem e um objeto cilindrico.
int colisaoCilindro(GLfloat x, GLfloat z, GLfloat pes,
                    GLfloat centroX, GLfloat centroZ,
                    GLfloat yMin, GLfloat yMax,
                    GLfloat raio)
{
    GLfloat topoPersonagem = pes + alturaOlhos + 0.10f;

    GLfloat dx, dz, alcance;

    // Verificar sobreposicao vertical
    if (topoPersonagem <= yMin || pes >= yMax)
        return 0;

    // Distancia horizontal entre os centros
    dx = x - centroX;
    dz = z - centroZ;

    // Soma dos raios
    alcance = raioCamera + raio;

    return dx * dx + dz * dz < alcance * alcance;
}

// Uma parede desenhada com GL_QUADS tem espessura zero.
// Para a colisao, damos uma espessura pequena (0.06).
static int colisaoParedeVertical3D(GLfloat x, GLfloat z, GLfloat pes,
                           GLfloat paredeX, GLfloat zMin, GLfloat zMax,
                           GLfloat yMin, GLfloat yMax)
{
    return colisaoCaixa(x, z, pes, paredeX - 0.03, paredeX + 0.03,
                       yMin, yMax, zMin, zMax);
}

static int colisaoParedeHorizontal3D(GLfloat x, GLfloat z, GLfloat pes,
                             GLfloat paredeZ, GLfloat xMin, GLfloat xMax,
                             GLfloat yMin, GLfloat yMax)
{
    return colisaoCaixa(x, z, pes, xMin, xMax, yMin, yMax,
                       paredeZ - 0.03, paredeZ + 0.03);
}

static int colisaoDegrau(GLfloat x, GLfloat z, GLfloat pes,
                  GLfloat xMin, GLfloat xMax,
                  GLfloat zMin, GLfloat zMax, GLfloat altura)
{
    // Se os pes estiverem acima do degrau,
    // permite atravessar horizontalmente
    if (pes >= altura)
        return 0;

    // Permite aproximar-se de degraus que estejam
    // ate 0.31 acima da altura atual dos pes
    if (noChao && altura - pes <= 0.31)
        return 0;

    // Caso contrario, verifica a colisao
    return colisaoCaixa(x, z, pes,
                       xMin, xMax,
                       0.0, altura,
                       zMin, zMax);
}

// Barra do corrimao, aproximada por pequenos segmentos.
// Verifica o cilindro do personagem contra a barra em cada altura.
static int colisaoBarra(GLfloat x, GLfloat z, GLfloat pes,
                 GLfloat x1, GLfloat y1, GLfloat z1,
                 GLfloat x2, GLfloat y2, GLfloat z2,
                 GLfloat espessura)
{
    GLfloat vx = x2 - x1, vz = z2 - z1;
    GLfloat comprimento2 = vx * vx + vz * vz;
    GLfloat t, px, pz, py, dx, dz, alcance;
    GLfloat topoPersonagem = pes + alturaOlhos + 0.10;

    if (comprimento2 < 0.00001)
        t = 0.0;
    else
        t = ((x - x1) * vx + (z - z1) * vz) / comprimento2;
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;

    px = x1 + t * vx;
    pz = z1 + t * vz;
    py = y1 + t * (y2 - y1);
    // Se os pés estiverem acima da barra, não há colisão
   if (pes >= py + espessura * 0.5)
      return 0;

   // Se a barra estiver acima da cabeça, não há colisão
   if (topoPersonagem <= py - espessura * 0.5)
      return 0;

    dx = x - px;
    dz = z - pz;
    alcance = raioCamera + espessura * 0.5;
    return dx * dx + dz * dz < alcance * alcance;
}

// Colisao com as paredes solidas adicionais das casas.
static int colisaoParedesCasas(GLfloat x, GLfloat z, GLfloat pes){
    if (colisaoCaixa(x,z,pes,-2.000,5.000,1.000,5.000,-19.030,-18.970)) return 1;
    if (colisaoCaixa(x,z,pes,-2.000,5.000,0.000,1.000,-19.030,-18.970)) return 1;
    if (colisaoCaixa(x,z,pes,-2.030,-1.970,1.000,5.000,-19.000,-9.000)) return 1;
    if (colisaoCaixa(x,z,pes,-2.030,-1.970,0.000,1.000,-19.000,-9.000)) return 1;
    if (colisaoCaixa(x,z,pes,4.970,5.030,1.000,5.000,-19.000,-9.000)) return 1;
    if (colisaoCaixa(x,z,pes,4.970,5.030,0.000,1.000,-19.000,-9.000)) return 1;
    if (colisaoCaixa(x,z,pes,-5.030,-4.970,0.000,7.000,-9.000,3.000)) return 1;
    if (colisaoCaixa(x,z,pes,-9.000,-5.000,0.000,7.000,2.970,3.030)) return 1;
    if (colisaoCaixa(x,z,pes,-9.000,6.000,0.000,7.000,6.970,7.030)) return 1;
    if (colisaoCaixa(x,z,pes,-5.030,-4.970,3.000,7.000,3.000,7.000)) return 1;
    if (colisaoCaixa(x,z,pes,-9.03,-8.97,0.0,7.0,3.0,7.0)) return 1;
    if (colisaoCaixa(x,z,pes,-9.0,-5.0,7.0,7.2,3.0,7.0)) return 1;
    if (colisaoCaixa(x,z,pes,5,5.4f,0,5,-5.03f,-4.97f)) return 1;
    if (colisaoCaixa(x,z,pes,7.1f,13,0,5,-5.03f,-4.97f)) return 1;
    if (colisaoCaixa(x,z,pes,5.4f,7.1f,0,0.9f,-5.03f,-4.97f)) return 1;
    if (colisaoCaixa(x,z,pes,5.4f,7.1f,2.9f,5,-5.03f,-4.97f)) return 1;
    if (colisaoCaixa(x,z,pes,5.000,8.000,0.000,5.000,-9.030,-8.970)) return 1;
    if (colisaoCaixa(x,z,pes,7.970,8.030,0.000,5.000,-14.000,-9.000)) return 1;
    if (colisaoCaixa(x,z,pes,8.000,13.000,0.000,5.000,-14.030,-13.970)) return 1;
    if (colisaoCaixa(x,z,pes,12.970,13.030,0.000,5.000,-14.000,-5.000)) return 1;
    if (colisaoCaixa(x,z,pes,6.000,18.000,0.000,1.000,-2.030,-1.970)) return 1;
    if (colisaoCaixa(x,z,pes,6.000,18.000,1.000,5.000,-2.030,-1.970)) return 1;
    if (colisaoCaixa(x,z,pes,17.970,18.030,1.000,5.000,-2.000,7.000)) return 1;
    if (colisaoCaixa(x,z,pes,17.970,18.030,0.000,1.000,-2.000,7.000)) return 1;
    if (colisaoCaixa(x,z,pes,6.000,18.000,0.000,1.000,6.970,7.030)) return 1;
    if (colisaoCaixa(x,z,pes,6.000,18.000,1.000,5.000,6.970,7.030)) return 1;
    if (colisaoCaixa(x,z,pes,11.970,12.030,1.000,5.000,-2.000,1.500)) return 1;
    if (colisaoCaixa(x,z,pes,11.970,12.030,0.000,1.000,-2.000,1.500)) return 1;
    if (colisaoCaixa(x,z,pes,12.000,18.000,0.000,1.000,1.470,1.530)) return 1;
    if (colisaoCaixa(x,z,pes,12.000,18.000,1.000,5.000,1.470,1.530)) return 1;

    // Fundo da area interna da Gloria (limite de seguranca).
    if (colisaoCaixa(x,z,pes,-5,-2,3,7,-12.03f,-11.97f)) return 1;

    // Paredes recortadas para as quatro portas.
    // Florinda
    if (colisaoCaixa(x,z,pes,-5,-0.8f,0,1,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,0.8f,2.4f,0,1,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,-0.8f,0.8f,0,0.9f,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,4.1f,5,0,1,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,-2,-0.8f,1,5,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,0.8f,2.4f,1,5,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,-0.8f,0.8f,2.9f,5,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,4.1f,5,1,5,-9.03f,-8.97f)) return 1;
    if (colisaoCaixa(x,z,pes,2.4f,4.1f,2.6f,5,-9.03f,-8.97f)) return 1;

    // Gloria
    if (colisaoCaixa(x,z,pes,-5,-2,3,7,-9.03f,-8.97f)) return 1;

    // Parede lateral esquerda
    if (colisaoCaixa(x,z,pes,-5.03f,-4.97f,3,7,-12,-9)) return 1;

    // Parede lateral direita
    if (colisaoCaixa(x,z,pes,-2.03f,-1.97f,3,7,-12,-9)) return 1;

    // Parede do fundo
    if (colisaoCaixa(x,z,pes,-5,-2,3,7,-12.03f,-11.97f)) return 1;

    // Clotilde
    if (colisaoCaixa(x,z,pes,4.97f,5.03f,0,5,-9,-7.85f)) return 1;
    if (colisaoCaixa(x,z,pes,4.97f,5.03f,0,5,-6.15f,-5)) return 1;
    if (colisaoCaixa(x,z,pes,4.97f,5.03f,2.6f,5,-7.85f,-6.15f)) return 1;

    // Madruga
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,1,5,-2,-1.1f)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,1,5,0.6f,1.4f)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,2.9f,5,-1.1f,0.6f)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,0,1,-2,-1.1f)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,0,1,0.6f,1.4f)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,0,0.9f,-1.1f,0.6f)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,0,5,3.1f,7)) return 1;
    if (colisaoCaixa(x,z,pes,5.97f,6.03f,2.6f,5,1.4f,3.1f)) return 1;
    return 0;
}

int verificarColisoes(GLfloat x, GLfloat z, GLfloat pes){
    if (colisaoParedesCasas(x,z,pes)) return 1;
    if (colisaoPortas(x,z,pes)) return 1;
    if (colisaoJanelas(x,z,pes)) return 1;
    
    // Colisao com os objetos externos
    if (colisaoBarril(x, z, pes)) return 1;
    if (colisaoVasos(x, z, pes)) return 1;
    if (colisaoTanques(x, z, pes)) return 1;
    if (colisaoCaixotes(x, z, pes)) return 1;
    if (colisaoBotijoes(x, z, pes)) return 1;

    // COlisa com os objetos das casas
    if(colisaoMoveisMadruga(x, z, pes)) return 1;
    if(colisaoMoveisFlorinda(x, z, pes)) return 1;
    if(colisaoMoveisClotilde(x, z, pes)) return 1;

    // Parede esquerda do patio.
    if (colisaoParedeVertical3D(x,z,pes,-5.0,-9.0,3.0,0.0,7.0)) return 1;

    // Entrada lateral: duas paredes e uma travessa superior.
    if (colisaoParedeHorizontal3D(x,z,pes,3.0,-9.0,-5.0,0.0,7.0)) return 1;
    if (colisaoParedeHorizontal3D(x,z,pes,7.0,-9.0,6.0,0.0,7.0)) return 1;
    if (colisaoParedeVertical3D(x,z,pes,-5.0,3.0,7.0,3.0,7.0)) return 1;

    // Paredes da Clotilde, do corredor e do Madruga.
    if (colisaoParedeHorizontal3D(x,z,pes,-5.0,5.0,13.0,0.0,5.0)) return 1;

    // Parede de fechamento da passagem para o segundo patio
    if(colisaoCaixa(x, z, pes, 12.97, 13.03, 0, 5, -5, -2)) return 1;

    // Os nove degraus, com a mesma geometria do desenho.
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-1.25,-0.75,0.3)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-1.75,-1.25,0.6)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-2.25,-1.75,0.9)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-2.75,-2.25,1.2)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-3.75,-2.75,1.5)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-4.25,-3.75,1.8)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-4.75,-4.25,2.1)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-5.25,-4.75,2.4)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-3.5,-5.75,-5.25,2.7)) return 1;
    if (colisaoDegrau(x,z,pes,-5.0,-2.0,-9.0,-5.75,3.0)) return 1;

    // Barra inclinada da escada (rotacao de 28.1 graus).
    if (colisaoBarra(x,z,pes,-3.55,1.13,-0.98,-3.55,3.77,-5.92,0.12)) return 1;
    // Barras superiores.
    if (colisaoBarra(x,z,pes,-2.2,3.75,-8.925,-2.2,3.75,-5.825,0.12)) return 1;
    if (colisaoBarra(x,z,pes,-3.65,3.75,-5.85,-2.15,3.75,-5.85,0.12)) return 1;

    // Suportes da barra inclinada.
    if (colisaoCaixa(x,z,pes,-3.60,-3.50,0.325,1.175,-1.05,-0.95)) return 1;
    if (colisaoCaixa(x,z,pes,-3.60,-3.50,0.90,1.70,-2.05,-1.95)) return 1;
    if (colisaoCaixa(x,z,pes,-3.60,-3.50,1.50,2.30,-3.30,-3.20)) return 1;
    if (colisaoCaixa(x,z,pes,-3.60,-3.50,2.125,2.975,-4.55,-4.45)) return 1;

    // Suportes do patamar superior.
    if (colisaoCaixa(x,z,pes,-3.60,-3.50,3.0,3.75,-5.90,-5.80)) return 1;
    if (colisaoCaixa(x,z,pes,-2.25,-2.15,3.0,3.75,-6.90,-6.80)) return 1;
    if (colisaoCaixa(x,z,pes,-2.25,-2.15,3.0,3.75,-7.90,-7.80)) return 1;
    if (colisaoCaixa(x,z,pes,-2.25,-2.15,3.0,3.75,-8.90,-8.80)) return 1;
    if (colisaoCaixa(x,z,pes,-2.25,-2.15,3.0,3.75,-5.90,-5.80)) return 1;
    if (colisaoCaixa(x,z,pes,-2.90,-2.80,3.0,3.75,-5.90,-5.80)) return 1;

    return 0;
}

// Pequenos passos evitam atravessar paredes entre dois testes.
// X e Z sao testados separadamente para permitir deslizamento.
void moverComColisao(GLfloat dx, GLfloat dz){
    GLfloat distancia = sqrtf(dx * dx + dz * dz);
    int passos = (int)ceilf(distancia / 0.05);
    int i;
    GLfloat passoX, passoZ, pes;
    if (passos < 1) return;
    passoX = dx / passos;
    passoZ = dz / passos;

    for (i = 0; i < passos; ++i)
    {
        pes = cameraY - alturaOlhos;
        if (!verificarColisoes(cameraX + passoX, cameraZ, pes))
            cameraX += passoX;
        if (!verificarColisoes(cameraX, cameraZ + passoZ, pes))
            cameraZ += passoZ;
    }
}

