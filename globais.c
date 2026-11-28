#include "globais.h"

// Shadow Mapping
GLuint shadowMap;

GLfloat matrizProjecaoSol[16];
GLfloat matrizVisaoSol[16];

// Matrizes da camera
GLfloat matrizVisaoCamera[16];
GLfloat inversaVisaoCamera[16];

// Raio de colisao da camera
const GLfloat raioCamera = 0.22;

// Altura dos olhos
const GLfloat alturaOlhos = 1.7;

// Posicao da camera
GLfloat cameraX = -8.0;
GLfloat cameraY = 1.7;
GLfloat cameraZ = 5.0;

// Direcao da camera
GLfloat direcaoX = 1.0;
GLfloat direcaoY = 0.0;
GLfloat direcaoZ = 0.0;

// Angulos de orientacao da camera
GLfloat yaw = 90.0;
GLfloat pitch = 0.0;

// Estado do personagem
int noChao = 1;

Lampada lampadas[NUM_LAMPADAS] = {
    // 0 - Dona Florinda
    {
        // Posicao da lampada
        1.5f, 4.7f, -14.0f,

        // Posicao do interruptor
        1.9f, 1.4f, -9.06f,

        // Rotacao do interruptor
        0.0f,

        // Estado inicial
        1,

        // Cor da luz
        {1.0f, 0.95f, 0.80f},

        // Intensidade
        1.5f,

        // Quantidade de regioes
        1,

        // Limites minimos
        {
            {-2.0f, -0.001f, -19.0f},
            {0.0f, 0.0f, 0.0f}
        },

        // Limites maximos
        {
            {5.0f, 5.001f, -9.0f},
            {0.0f, 0.0f, 0.0f}
        }
    },

    // 1 - Dona Clotilde
    {
        // Posicao da lampada
        9.5f, 4.7f, -8.0f,

        // Posicao do interruptor
        5.06f, 1.4f, -8.4f,

        // Rotacao do interruptor
        270.0f,

        // Estado inicial
        1,

        // Cor da luz
        {1.0f, 0.95f, 0.80f},

        // Intensidade
        1.5f,

        // Quantidade de regioes
        2,

        // Limites minimos
        {
            {5.0f, -0.001f, -9.0f},
            {8.0f, -0.001f, -14.0f}
        },

        // Limites maximos
        {
            {13.0f, 5.001f, -5.0f},
            {13.0f, 5.001f, -9.0f}
        }
    },

        // 2 - Seu Madruga
    {
        // Posicao da lampada
        10.0f, 4.7f, 2.5f,

        // Posicao do interruptor
        6.06f, 1.4f, 3.7f,

        // Rotacao do interruptor
        270.0f,

        // Estado inicial
        1,

        // Cor da luz
        {1.0f, 0.95f, 0.80f},

        // Intensidade
        1.5f,

        // Quantidade de regioes
        2,

        // Limites minimos
        {
            {6.0f, -0.001f, -2.0f},
            {12.0f, -0.001f, 1.5f}
        },

        // Limites maximos
        {
            {12.0f, 5.001f, 7.0f},
            {18.0f, 5.001f, 7.0f}
        }
    }
};
