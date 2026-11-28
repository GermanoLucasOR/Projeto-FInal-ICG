#include "sombras.h"
#include "globais.h"
#include "cenario.h"

#include <GL/glu.h>
#include <GL/glext.h>
#include <stdio.h>

#define SHADOW_WIDTH 4096
#define SHADOW_HEIGHT 4096

// Framebuffer do mapa de sombras
static GLuint shadowFBO;

void inicializarSombras(void){
    // Cria o framebuffer
    glGenFramebuffersEXT(1, &shadowFBO);

    // Cria a textura de profundidade
    glGenTextures(1, &shadowMap);
    glBindTexture(GL_TEXTURE_2D, shadowMap);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    // Configura a filtragem
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_R_TO_TEXTURE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);

    // Configura os limites da textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    GLfloat corBorda[] = {1.0, 1.0, 1.0, 1.0};

    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, corBorda);

    // Associa a textura ao framebuffer
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, shadowFBO);
    glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_DEPTH_ATTACHMENT_EXT, GL_TEXTURE_2D, shadowMap, 0);

    // Nao precisamos armazenar cores
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // Verifica se o framebuffer foi criado corretamente
    if (glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT) == GL_FRAMEBUFFER_COMPLETE_EXT){
        printf("Mapa de sombras criado com sucesso!\n");
    }
    else{
        printf("Erro ao criar o mapa de sombras!\n");
    }

    // Retorna ao framebuffer normal
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void renderizarMapaSombras(void){
    // Preserva as configuracoes atuais
    glPushAttrib(GL_VIEWPORT_BIT | GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_POLYGON_BIT);

    // Ativa o framebuffer das sombras
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, shadowFBO);

    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);

    glClear(GL_DEPTH_BUFFER_BIT);

    // Nao precisamos calcular cores ou iluminacao
    glDisable(GL_LIGHTING);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);

    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);

    // Reduz problemas de auto-sombreamento
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(2.0f, 4.0f);

    // Projecao ortografica do Sol
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    glOrtho(-22.0, 22.0, -22.0, 22.0, 1.0, 120.0);

    glGetFloatv(GL_PROJECTION_MATRIX, matrizProjecaoSol);

    // Perspectiva do Sol
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    gluLookAt(-30.0, 60.0, 30.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    glGetFloatv(GL_MODELVIEW_MATRIX, matrizVisaoSol);

    // Registra a profundidade dos objetos
    desenharCenarioSolido();

    // Restaura as matrizes
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    // Retorna ao framebuffer principal
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);

    // Restaura as configuracoes anteriores
    glPopAttrib();

    glMatrixMode(GL_MODELVIEW);
}

