#include "janelas.h"
#include "geometria.h"
#include "globais.h"

#include <math.h>

#define NUM_JANELAS 3

// 0 Florinda, 1 Clotilde, 2 Madruga.
// A folha de vidro gira junto com as travessas; moldura externa fica fixa.
typedef struct {
    GLfloat x, y, z, largura, altura, angulo, alvo, sentido;
    int eixoX;
} Janela;

static Janela janelas[3] = {
    {-0.75f, 1.0f, -8.94f, 1.50f, 1.80f, 0, 0,  1, 1},
    { 5.50f, 1.0f, -4.94f, 1.50f, 1.80f, 0, 0,  1, 1},
    { 5.94f, 1.0f, -1.00f, 1.50f, 1.80f, 0, 0, -1, 0}
};

// Desenha o vidro SEM escrever profundidade, depois das partes opacas.
void desenharVidros(void){
    int i;
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);
    for (i = 0; i < NUM_JANELAS; ++i) {
        Janela *j=&janelas[i];
        glPushMatrix();
        glTranslatef(j->x,j->y,j->z);
        glRotatef(j->angulo*j->sentido,0,1,0);
        glColor4f(0.55,0.83,0.96,0.27);
        glBegin(GL_QUADS);
        if(j->eixoX) {
            glVertex3f(0,0,0); glVertex3f(j->largura,0,0);
            glVertex3f(j->largura,j->altura,0); glVertex3f(0,j->altura,0);
        } else {
            glVertex3f(0,0,0); glVertex3f(0,0,j->largura);
            glVertex3f(0,j->altura,j->largura); glVertex3f(0,j->altura,0);
        }
        glEnd();
        glPopMatrix();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// Desenha as divisorias de madeira presas a folha giratoria.
void desenharJanela(void){
    int i;
    glColor3f(0.49, 0.19, 0.0);
    for (i = 0; i < NUM_JANELAS; ++i) {
        Janela *j=&janelas[i];
        glPushMatrix();
        glTranslatef(j->x,j->y,j->z);
        glRotatef(j->angulo*j->sentido,0,1,0);
        if (j->eixoX) {
            desenharBloco(j->largura*0.5f-0.03f,j->largura*0.5f+0.03f,
                          0,j->altura,-0.018f,0.018f);
            desenharBloco(0,j->largura,0.57f,0.63f,-0.018f,0.018f);
            desenharBloco(0,j->largura,1.17f,1.23f,-0.018f,0.018f);
        } else {
            desenharBloco(-0.018f,0.018f,0,j->altura,
                          j->largura*0.5f-0.03f,j->largura*0.5f+0.03f);
            desenharBloco(-0.018f,0.018f,0.57f,0.63f,0,j->largura);
            desenharBloco(-0.018f,0.018f,1.17f,1.23f,0,j->largura);
        }
        glPopMatrix();
    }
}

// Molduras fixas ao redor dos tres vaos.
void desenharMolduraJanela(void){
    glColor3f(0.49f,0.19f,0.0f);
    // Florinda
    desenharBloco(-0.82f,-0.75f,0.88f,2.92f,-8.96f,-8.91f);
    desenharBloco(0.75f,0.82f,0.88f,2.92f,-8.96f,-8.91f);
    desenharBloco(-0.82f,0.82f,0.88f,0.96f,-8.96f,-8.91f);
    desenharBloco(-0.82f,0.82f,2.84f,2.92f,-8.96f,-8.91f);
    // Clotilde
    desenharBloco(5.38f,5.50f,0.88f,2.92f,-4.96f,-4.91f);
    desenharBloco(7.00f,7.12f,0.88f,2.92f,-4.96f,-4.91f);
    desenharBloco(5.38f,7.12f,0.88f,0.96f,-4.96f,-4.91f);
    desenharBloco(5.38f,7.12f,2.84f,2.92f,-4.96f,-4.91f);
    // Madruga
    desenharBloco(5.91f,5.96f,0.88f,2.92f,-1.12f,-1.00f);
    desenharBloco(5.91f,5.96f,0.88f,2.92f,0.50f,0.62f);
    desenharBloco(5.91f,5.96f,0.88f,0.96f,-1.12f,0.62f);
    desenharBloco(5.91f,5.96f,2.84f,2.92f,-1.12f,0.62f);
}

// Vidros fechados ou abertos continuam fisicos: nao se atravessa a folha.
int colisaoJanelas(GLfloat x, GLfloat z, GLfloat pes){
    int i;
    GLfloat topo=pes+alturaOlhos+0.10f;
    for(i = 0; i < NUM_JANELAS; ++i) {
        Janela *j=&janelas[i];
        GLfloat a=j->angulo*j->sentido*pi/180.0;
        GLfloat lx=j->eixoX ? j->largura : 0;
        GLfloat lz=j->eixoX ? 0 : j->largura;
        GLfloat ex=j->x+cosf(a)*lx+sinf(a)*lz;
        GLfloat ez=j->z-sinf(a)*lx+cosf(a)*lz;
        GLfloat vx=ex-j->x,vz=ez-j->z;
        GLfloat t,px,pz,dx,dz;
        if(topo<=j->y || pes>=j->y+j->altura) continue;
        t=((x-j->x)*vx+(z-j->z)*vz)/(j->largura*j->largura);
        if(t<0)t=0;
        if(t>1)t=1;
        px=j->x+t*vx; pz=j->z+t*vz;
        dx=x-px; dz=z-pz;
        if(dx*dx+dz*dz<(raioCamera+0.025f)*(raioCamera+0.025f)) return 1;
    }
    return 0;
}

void interagirJanela(void){
    int i, escolhida=-1;
    GLfloat melhor=2.0f*2.0f;
    GLfloat pes=cameraY-alturaOlhos;
    for(i = 0; i < NUM_JANELAS; ++i) {
        Janela *j=&janelas[i];
        GLfloat cx=j->x+(j->eixoX ? j->largura*0.5f : 0);
        GLfloat cz=j->z+(j->eixoX ? 0 : j->largura*0.5f);
        GLfloat dx=cameraX-cx, dz=cameraZ-cz;
        GLfloat d2=dx*dx+dz*dz;
        if(pes+alturaOlhos+0.1f<j->y || pes>j->y+j->altura) continue;
        if(d2<melhor) { melhor=d2; escolhida=i; }
    }
    if(escolhida>=0)
        janelas[escolhida].alvo=janelas[escolhida].alvo>45 ? 0 : 90;
}

// Atualizar a animacao de abertura e fechamento das janelas
void atualizarJanelas(void){
    int i;

    for (i = 0; i < NUM_JANELAS; ++i){
        if (janelas[i].angulo < janelas[i].alvo){
            janelas[i].angulo += 4.0f;

            if (janelas[i].angulo > janelas[i].alvo)
                janelas[i].angulo = janelas[i].alvo;
        }
        else if (janelas[i].angulo > janelas[i].alvo){
            janelas[i].angulo -= 4.0f;

            if (janelas[i].angulo < janelas[i].alvo)
                janelas[i].angulo = janelas[i].alvo;
        }
    }
}

