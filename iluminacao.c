#include "iluminacao.h"
#include "globais.h"
#include "shaders.h"

#include <math.h>

// Configuracoes de interacao com os interruptores
#define DISTANCIA_INTERRUPTOR 1.5
#define ANGULO_INTERRUPTOR 0.90

void configurarIluminacao(void){
    // Luz ambiente geral
    GLfloat ambiente[] = {0.25, 0.25, 0.25, 1.0};

    // Luz ambiente do Sol
    GLfloat ambienteSol[] = {0.10, 0.10, 0.08, 1.0};

    // Luz direta do Sol
    GLfloat difusaSol[] = {1.0, 0.95, 0.85, 1.0};

    // Reflexo da luz solar
    GLfloat especularSol[] = {0.6, 0.6, 0.5, 1.0};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Preserva as cores definidas por glColor
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK,
                    GL_AMBIENT_AND_DIFFUSE);

    // Corrige as normais dos objetos redimensionados
    glEnable(GL_NORMALIZE);

    // Configuração da luz ambiente geral
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);

    // Configuração do Sol
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambienteSol);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusaSol);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especularSol);

    glShadeModel(GL_SMOOTH);
}

void posicionarSol(void){
    GLfloat posicaoSol[] = {-5.0, 10.0, 5.0, 0.0};

    glLightfv(GL_LIGHT0, GL_POSITION, posicaoSol);
}

void desenharLampadas(void){
    int i;
    for (i = 0; i < NUM_LAMPADAS; ++i){
        Lampada *l = &lampadas[i];

        glPushMatrix();

        glTranslatef(l->x, l->y, l->z);

        // Base fixada no teto
        glColor3f(0.25, 0.25, 0.25);

        glPushMatrix();
        glTranslatef(0.0, 0.25, 0.0);
        glScalef(0.40, 0.10, 0.40);
        glutSolidCube(1.0);
        glPopMatrix();

        // Suporte da lampada
        glColor3f(0.40, 0.40, 0.40);

        glPushMatrix();
        glTranslatef(0.0, 0.12, 0.0);
        glRotatef(-90.0, 1.0, 0.0, 0.0);
        glutSolidCylinder(0.08, 0.08, 20, 5);
        glPopMatrix();

        // Cor e emissao do bulbo
        if (l->ligada){
            glColor3f(1.0, 1.0, 0.85);
            definirEmissao(1.0);
        }else{
            glColor3f(0.65, 0.65, 0.65);
            definirEmissao(0.0);
        }

        // Bulbo da lampada
        glutSolidSphere(0.15, 24, 24);

        // Restaurar a iluminacao normal
        definirEmissao(0.0);

        glPopMatrix();
    }
}

void desenharInterruptores(void){
    int i;
    for (i = 0; i < NUM_LAMPADAS; ++i){
        Lampada *l = &lampadas[i];

        glPushMatrix();

        // Posicao do interruptor
        glTranslatef(l->interruptorX, l->interruptorY, l->interruptorZ);

        // Orientacao do interruptor na parede
        glRotatef(l->rotacaoInterruptor, 0.0, 1.0, 0.0);

        // Placa do interruptor
        glColor3f(0.90, 0.90, 0.85);

        glPushMatrix();
        glScalef(0.12, 0.20, 0.04);
        glutSolidCube(1.0);
        glPopMatrix();

        // Botao do interruptor
        glColor3f(0.75, 0.75, 0.70);

        glPushMatrix();

        glTranslatef(0.0, 0.0, -0.035);

        if (l->ligada)
            glRotatef(15.0, 1.0, 0.0, 0.0);
        else
            glRotatef(-15.0, 1.0, 0.0, 0.0);

        glScalef(0.065f, 0.10, 0.035);
        glutSolidCube(1.0);

        glPopMatrix();

        glPopMatrix();
    }
}

void acionarInterruptores(void){
    int i;
    int escolhido = -1;

    GLfloat menorDistancia = DISTANCIA_INTERRUPTOR;

    for (i = 0; i < NUM_LAMPADAS; ++i){
        Lampada *l = &lampadas[i];

        // Converter a rotacao do interruptor para radianos
        GLfloat angulo = l->rotacaoInterruptor * pi / 180.0;

        // Vetor normal voltado para o interior da casa
        GLfloat normalX = -sinf(angulo);
        GLfloat normalZ = -cosf(angulo);

        // Verificar de qual lado da parede esta o jogador
        GLfloat lado = (cameraX - l->interruptorX) * normalX + (cameraZ - l->interruptorZ) * normalZ;

        // Impedir o acionamento pelo lado externo
        if (lado <= -0.03)
            continue;

        // Vetor da camera ate o interruptor
        GLfloat dx = l->interruptorX - cameraX;
        GLfloat dy = l->interruptorY - cameraY;
        GLfloat dz = l->interruptorZ - cameraZ;

        // Calcular a distancia
        GLfloat distancia = sqrtf(dx * dx + dy * dy + dz * dz);

        // Verificar a distancia de interacao
        if (distancia > DISTANCIA_INTERRUPTOR || distancia < 0.0001f)
            continue;

        // Normalizar o vetor
        dx /= distancia;
        dy /= distancia;
        dz /= distancia;

        // Produto escalar com a direcao do olhar
        GLfloat produtoEscalar = dx * direcaoX + dy * direcaoY + dz * direcaoZ;

        // Verificar se o jogador esta olhando
        // para o interruptor
        if (produtoEscalar >= ANGULO_INTERRUPTOR){
            // Selecionar o interruptor mais proximo
            if (distancia <= menorDistancia){
                menorDistancia = distancia;
                escolhido = i;
            }
        }
    }

    // Acionar somente o interruptor selecionado
    if (escolhido != -1){
        lampadas[escolhido].ligada =
            !lampadas[escolhido].ligada;

        glutPostRedisplay();
    }
}



