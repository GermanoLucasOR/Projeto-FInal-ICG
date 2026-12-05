#include "portas.h"
#include "geometria.h"
#include "globais.h"
#include "numeros.h"

#include <math.h>

#define NUM_PORTAS 4

// Cada porta tem dobradica, angulo e sentido de abertura.
// 0 Florinda, 1 Clotilde, 2 Madruga, 3 Gloria.
typedef struct{
    GLfloat x, y, z;       // dobradica
    GLfloat largura, altura;
    GLfloat angulo, alvo;
    GLfloat sentido;
    int eixoX;             // 1: folha se estende em X; 0: em Z
} Porta;

static Porta portas[4] = {
    { 2.50f, 0.0f, -8.93f, 1.50f, 2.50f, 0, 0,  1, 1 },
    { 4.93f, 0.0f, -7.75f, 1.50f, 2.50f, 0, 0,  1, 0 },
    { 5.93f, 0.0f,  3.00f, 1.50f, 2.50f, 0, 0, -1, 0 },
    {-4.50f, 3.0f, -8.93f, 1.50f, 2.50f, 0, 0,  1, 1 }
};

// Folha local, com dobradica na origem: a geometria acompanha a rotacao.
static void desenharFolhaPorta(int i){
    Porta *p = &portas[i];

    glPushMatrix();

    glTranslatef(p->x, p->y, p->z);
    glRotatef(p->angulo * p->sentido, 0, 1, 0);

    glColor3f(0.59, 0.29, 0.0);

    if (p->eixoX)
        desenharBloco(0, p->largura, 0, p->altura, -0.025, 0.025);
    else if (i == 2)
        desenharBloco(-0.025, 0.025, 0, p->altura, -p->largura, 0);
    else
        desenharBloco(-0.025, 0.025, 0, p->altura, 0, p->largura);

    // Numeros das portas
    switch(i){
        case 0:
            // Dona Florinda - 14
            desenharNumero(14, 0.5875, 2.00, 0.030, 0.25, 0.0);
            break;

        case 1:
            // Dona Clotilde - 71
            desenharNumero(71, -0.030, 2.00, 0.5875, 0.25, -90.0);
            break;

        case 2:
            // Seu Madruga - 72
            desenharNumero(72, -0.030, 2.00, -0.9125, 0.25, -90.0);
            break;

        case 3:
            // Dona Gloria - 24
            desenharNumero(24, 0.5875, 2.00, 0.030, 0.25, 0.0);
            break;
    }

    glPopMatrix();
}

// A ponta da folha no plano XZ, apos a rotacao.
static void pontaPorta(int i, GLfloat *x, GLfloat *z){
    Porta *p = &portas[i];
    GLfloat a = p->angulo * p->sentido * pi / 180.0f;
    GLfloat lx = p->eixoX ? p->largura : 0;
    GLfloat lz = p->eixoX ? 0 : (i == 2 ? -p->largura : p->largura);
    *x = p->x + cosf(a)*lx + sinf(a)*lz;
    *z = p->z - sinf(a)*lx + cosf(a)*lz;
}

void desenharPorta(void){
    int i;
    for (i = 0; i < NUM_PORTAS; ++i) desenharFolhaPorta(i);
}

void desenharMolduraPorta(void){
    glColor3f(0.49f, 0.19f, 0.0f);
    // Florinda (plano Z)
    desenharBloco(2.38f, 2.44f, 0, 2.62f, -8.94f, -8.91f);
    desenharBloco(4.06f, 4.12f, 0, 2.62f, -8.94f, -8.91f);
    desenharBloco(2.38f, 4.12f, 2.56f, 2.62f, -8.94f, -8.91f);
    // Clotilde (plano X)
    desenharBloco(4.91f, 4.94f, 0, 2.62f, -7.87f, -7.81f);
    desenharBloco(4.91f, 4.94f, 0, 2.62f, -6.19f, -6.13f);
    desenharBloco(4.91f, 4.94f, 2.56f, 2.62f, -7.87f, -6.13f);
    // Madruga (plano X)
    desenharBloco(5.91f, 5.94f, 0, 2.62f, 1.38f, 1.44f);
    desenharBloco(5.91f, 5.94f, 0, 2.62f, 3.06f, 3.12f);
    desenharBloco(5.91f, 5.94f, 2.56f, 2.62f, 1.38f, 3.12f);
    // Gloria (plano Z)
    desenharBloco(-4.62f, -4.56f, 3, 5.62f, -8.94f, -8.91f);
    desenharBloco(-2.94f, -2.88f, 3, 5.62f, -8.94f, -8.91f);
    desenharBloco(-4.62f, -2.88f, 5.56f, 5.62f, -8.94f, -8.91f);
}

void desenharMacaneta(void){
    int i;

    glColor3f(0.8f, 0.7f, 0.2f);

    for (i = 0; i < NUM_PORTAS; ++i)
    {
        Porta *p = &portas[i];

        glPushMatrix();

        // Posiciona a porta
        glTranslatef(p->x, p->y, p->z);

        // Faz as maçanetas acompanharem a abertura da porta
        glRotatef(p->angulo * p->sentido, 0, 1, 0);

        if (p->eixoX)
        {
            // Maçaneta externa
            glPushMatrix();
            glTranslatef(p->largura - 0.25f,
                         p->altura * 0.5f,
                         0.09f);
            glutSolidSphere(0.08, 16, 16);
            glPopMatrix();

            // Maçaneta interna
            glPushMatrix();
            glTranslatef(p->largura - 0.25f,
                         p->altura * 0.5f,
                         -0.09f);
            glutSolidSphere(0.08, 16, 16);
            glPopMatrix();
        }
        else
        {
            GLfloat lado = (i == 2 ? -1.0f : 1.0f);

            // Maçaneta externa
            glPushMatrix();
            glTranslatef(-0.09f,
                         p->altura * 0.5f,
                         lado * (p->largura - 0.25f));
            glutSolidSphere(0.08, 16, 16);
            glPopMatrix();

            // Maçaneta interna
            glPushMatrix();
            glTranslatef(0.09f,
                         p->altura * 0.5f,
                         lado * (p->largura - 0.25f));
            glutSolidSphere(0.08, 16, 16);
            glPopMatrix();
        }

        glPopMatrix();
    }
}

// Colisao com a folha giratoria, aproximada por segmento com espessura.
int colisaoPortas(GLfloat x, GLfloat z, GLfloat pes){
    int i;
    for (i = 0; i < NUM_PORTAS; ++i) {
        Porta *p=&portas[i];
        GLfloat ex,ez,vx,vz,t,px,pz,dx,dz,d2;
        if (pes >= p->y+p->altura || pes+alturaOlhos+0.10f <= p->y)
            continue;
        pontaPorta(i,&ex,&ez);
        vx=ex-p->x; vz=ez-p->z;
        d2=vx*vx+vz*vz;
        t=((x-p->x)*vx+(z-p->z)*vz)/d2;
        if(t<0)t=0;
        if(t>1)t=1;
        px=p->x+t*vx; pz=p->z+t*vz;
        dx=x-px; dz=z-pz;
        if(dx*dx+dz*dz < (raioCamera+0.025f)*(raioCamera+0.025f))
            return 1;
    }
    return 0;
}

void interagirPorta(void){
    int i, escolhida=-1;
    GLfloat melhor=2.0f*2.0f;
    for(i = 0;i < NUM_PORTAS;++i) {
        GLfloat ex,ez,cx,cz,dx,dz,d2;
        if (i == 3)
            continue;
        pontaPorta(i,&ex,&ez);
        cx=(portas[i].x+ex)*0.5f;
        cz=(portas[i].z+ez)*0.5f;
        dx=cameraX-cx; dz=cameraZ-cz;
        d2=dx*dx+dz*dz;
        if(fabsf((cameraY-alturaOlhos+0.9f)-(portas[i].y+portas[i].altura*0.5f))>2.0f)
            continue;
        if(d2<melhor) {melhor=d2; escolhida=i;}
    }
    if(escolhida>=0)
        portas[escolhida].alvo=(portas[escolhida].alvo>45.0f)?0.0f:90.0f;
}

// Atualizar a animacao de abertura e fechamento das portas
void atualizarPortas(void){
    int i;

    for (i = 0; i < NUM_PORTAS; ++i){
        if (portas[i].angulo < portas[i].alvo){
            portas[i].angulo += 4.0f;

            if (portas[i].angulo > portas[i].alvo)
                portas[i].angulo = portas[i].alvo;
        }
        else if (portas[i].angulo > portas[i].alvo){
            portas[i].angulo -= 4.0f;

            if (portas[i].angulo < portas[i].alvo)
                portas[i].angulo = portas[i].alvo;
        }
    }
}

