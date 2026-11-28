#include "camera.h"
#include "globais.h"

#include <GL/glu.h>
#include <math.h>

void atualizarDirecao(void){
    GLfloat radYaw = yaw * pi / 180.0;
    GLfloat radPitch = pitch * pi / 180.0;

    direcaoX = sin(radYaw) * cos(radPitch);
    direcaoY = sin(radPitch);
    direcaoZ = -cos(radYaw) * cos(radPitch);
}

static void calcularInversaCamera(void){
    inversaVisaoCamera[0] = matrizVisaoCamera[0];
    inversaVisaoCamera[1] = matrizVisaoCamera[4];
    inversaVisaoCamera[2] = matrizVisaoCamera[8];
    inversaVisaoCamera[3] = 0.0f;

    inversaVisaoCamera[4] = matrizVisaoCamera[1];
    inversaVisaoCamera[5] = matrizVisaoCamera[5];
    inversaVisaoCamera[6] = matrizVisaoCamera[9];
    inversaVisaoCamera[7] = 0.0f;

    inversaVisaoCamera[8]  = matrizVisaoCamera[2];
    inversaVisaoCamera[9]  = matrizVisaoCamera[6];
    inversaVisaoCamera[10] = matrizVisaoCamera[10];
    inversaVisaoCamera[11] = 0.0f;

    inversaVisaoCamera[12] = cameraX;
    inversaVisaoCamera[13] = cameraY;
    inversaVisaoCamera[14] = cameraZ;
    inversaVisaoCamera[15] = 1.0f;
}

// Configurar a matriz de visualizacao da camera
void aplicarCamera(void){
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(cameraX, cameraY, cameraZ, cameraX + direcaoX, cameraY + direcaoY, cameraZ + direcaoZ, 0.0, 1.0, 0.0);

    // Armazena a matriz da camera
    glGetFloatv(GL_MODELVIEW_MATRIX, matrizVisaoCamera);

    // Calcula sua inversa
    calcularInversaCamera();
}

void reshape(int w, int h){
    if (h == 0)
        h = 1;

    glViewport(0, 0, (GLsizei) w, (GLsizei) h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(65.0, (GLfloat) w / (GLfloat) h, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

