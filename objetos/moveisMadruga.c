#include "moveisMadruga.h"
#include "geometria.h"
#include "colisoes.h"
#include "texturas.h"

static void desenharSofa(void){
   // Pes de sustentacao
   glColor3f(0.35, 0.35, 0.35);
   desenharBloco(7.55, 7.85, 0.0, 0.15, -1.85, -1.75);
   desenharBloco(9.95, 10.25, 0.0, 0.15, -1.85, -1.75);
   desenharBloco(7.55, 7.85, 0.0, 0.15, -1.15, -1.05);
   desenharBloco(9.95, 10.25, 0.0, 0.15, -1.15, -1.05);

   // Base do sofa
   glColor3f(0.30, 0.24, 0.18);
   desenharBloco(7.50, 10.30, 0.15, 0.25, -1.90, -1.00);

   // Assento
   glColor3f(0.76, 0.62, 0.46);
   desenharBloco(7.50, 10.30, 0.25, 0.45, -1.70, -1.00);

   // Encosto
   glColor3f(0.72, 0.58, 0.42);
   desenharBloco(7.50, 10.30, 0.25, 0.95, -1.90, -1.70);
}

static void desenharPoltrona(void){
   // Pes de sustentacao
   glColor3f(0.35, 0.35, 0.35);
   desenharBloco(6.15, 6.25, 0.0, 0.15, -0.625, -0.525);
   desenharBloco(6.85, 6.95, 0.0, 0.15, -0.625, -0.525);
   desenharBloco(6.15, 6.25, 0.0, 0.15, 0.025, 0.125);
   desenharBloco(6.85, 6.95, 0.0, 0.15, 0.025, 0.125);

   // Base da poltrona
   glColor3f(0.30, 0.24, 0.18);
   desenharBloco(6.10, 7.00, 0.15, 0.25, -0.675, 0.175);

   // Assento
   glColor3f(0.76, 0.62, 0.46);
   desenharBloco(6.30, 7.00, 0.25, 0.45, -0.675, 0.175);

   // Encosto
   glColor3f(0.72, 0.58, 0.42);
   desenharBloco(6.10, 6.30, 0.25, 0.95, -0.675, 0.175);
}

static void desenharMesa(void){
   // Pernas da mesa
   glColor3f(0.40, 0.26, 0.15);
   desenharBloco(13.05, 13.18, 0.0, 0.98, 4.00, 4.13);
   desenharBloco(15.62, 15.75, 0.0, 0.98, 4.00, 4.13);
   desenharBloco(13.05, 13.18, 0.0, 0.98, 5.67, 5.80);
   desenharBloco(15.62, 15.75, 0.0, 0.98, 5.67, 5.80);

   // Tampo da mesa
   glColor3f(0.52, 0.36, 0.22);
   desenharBloco(13.00, 15.80, 0.98, 1.10, 3.95, 5.85);
}

static void desenharCadeira(GLfloat x, GLfloat z, GLfloat rotacao){
   glPushMatrix();
   glTranslatef(x, 0.0, z);
   glRotatef(rotacao, 0.0, 1.0, 0.0);

   // Pernas da cadeira
   glColor3f(0.40, 0.26, 0.15);
   desenharBloco(-0.30, -0.21, 0.0, 0.55, -0.30, -0.21);
   desenharBloco(0.21, 0.30, 0.0, 0.55, -0.30, -0.21);
   desenharBloco(-0.30, -0.21, 0.0, 0.55, 0.21, 0.30);
   desenharBloco(0.21, 0.30, 0.0, 0.55, 0.21, 0.30);

   // Assento
   glColor3f(0.52, 0.36, 0.22);
   desenharBloco(-0.325, 0.325, 0.55, 0.65, -0.325, 0.325);

   // Hastes de sustentacao do encosto
   glColor3f(0.40, 0.26, 0.15);
   desenharBloco(-0.30, -0.21, 0.65, 1.30, -0.30, -0.21);
   desenharBloco(0.21, 0.30, 0.65, 1.30, -0.30, -0.21);

   // Encosto
   glColor3f(0.40, 0.26, 0.15);
   desenharBloco(-0.30, 0.30, 0.98, 1.30, -0.30, -0.21);

   glPopMatrix();
}

static void desenharCadeiras(void){
   desenharCadeira(14.40, 3.85, 0.0);
   desenharCadeira(14.40, 5.95, 180.0);
   desenharCadeira(12.90, 4.90, 90.0);
   desenharCadeira(15.90, 4.90, -90.0);
}

static void desenharArmario(void){
   // Pes de sustentacao
   glColor3f(0.35, 0.24, 0.15);
   desenharBloco(12.85, 12.95, 0.0, 0.10, 1.65, 1.75);
   desenharBloco(15.85, 15.95, 0.0, 0.10, 1.65, 1.75);
   desenharBloco(12.85, 12.95, 0.0, 0.10, 2.05, 2.15);
   desenharBloco(15.85, 15.95, 0.0, 0.10, 2.05, 2.15);

   // Corpo do armario
   glColor3f(0.48, 0.35, 0.23);
   desenharBloco(12.80, 16.00, 0.10, 1.02, 1.60, 2.15);

   // Tampo superior
   glColor3f(0.40, 0.28, 0.18);
   desenharBloco(12.80, 16.00, 1.02, 1.10, 1.60, 2.20);

   // Portas
   glColor3f(0.56, 0.42, 0.28);
   desenharBloco(12.85, 13.85, 0.15, 0.97, 2.15, 2.20);
   desenharBloco(13.90, 14.90, 0.15, 0.97, 2.15, 2.20);
   desenharBloco(14.95, 15.95, 0.15, 0.97, 2.15, 2.20);

   // Puxadores
   glColor3f(0.25, 0.20, 0.15);
   desenharBloco(13.70, 13.75, 0.48, 0.64, 2.20, 2.24);
   desenharBloco(14.75, 14.80, 0.48, 0.64, 2.20, 2.24);
   desenharBloco(15.80, 15.85, 0.48, 0.64, 2.20, 2.24);
}

static void desenharComoda(void){
   // Base de sustentacao
   glColor3f(0.30, 0.22, 0.15);
   desenharBloco(6.15, 6.65, 0.0, 0.08, 4.05, 5.35);

   // Corpo da comoda
   glColor3f(0.48, 0.35, 0.23);
   desenharBloco(6.10, 6.70, 0.08, 1.12, 4.00, 5.40);

   // Tampo superior
   glColor3f(0.40, 0.28, 0.18);
   desenharBloco(6.10, 6.75, 1.12, 1.20, 4.00, 5.40);

   // Gavetas
   glColor3f(0.56, 0.42, 0.28);
   desenharBloco(6.70, 6.75, 0.12, 0.34, 4.05, 5.35);
   desenharBloco(6.70, 6.75, 0.37, 0.59, 4.05, 5.35);
   desenharBloco(6.70, 6.75, 0.62, 0.84, 4.05, 5.35);
   desenharBloco(6.70, 6.75, 0.87, 1.09, 4.05, 5.35);

   // Puxadores
   glColor3f(0.25, 0.20, 0.15);
   desenharBloco(6.75, 6.79, 0.21, 0.25, 4.55, 4.85);
   desenharBloco(6.75, 6.79, 0.46, 0.50, 4.55, 4.85);
   desenharBloco(6.75, 6.79, 0.71, 0.75, 4.55, 4.85);
   desenharBloco(6.75, 6.79, 0.96, 1.00, 4.55, 4.85);
}

static void desenharTelevisao(void){
   // Carcaca vermelha
   glColor3f(0.48, 0.12, 0.16);
   desenharBloco(6.22, 6.54, 1.20, 1.72, 4.325, 5.075);

   // Moldura frontal creme
   glColor3f(0.92, 0.88, 0.76);
   desenharBloco(6.54, 6.57, 1.21, 1.71, 4.335, 5.065);

   // Tela
   glColor3f(0.16, 0.19, 0.21);
   desenharBloco(6.57, 6.58, 1.26, 1.66, 4.385, 4.915);

   // Textura da tela
   if(texturaTelaMadruga != 0){
      ativarTextura(texturaTelaMadruga);
      glColor3f(1.0, 1.0, 1.0);

      glBegin(GL_QUADS);
         glNormal3f(1.0, 0.0, 0.0);

         glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
         glVertex3f(6.581, 1.26, 4.915);

         glMultiTexCoord2f(GL_TEXTURE1, 1.0, 0.0);
         glVertex3f(6.581, 1.26, 4.385);

         glMultiTexCoord2f(GL_TEXTURE1, 1.0, 1.0);
         glVertex3f(6.581, 1.66, 4.385);

         glMultiTexCoord2f(GL_TEXTURE1, 0.0, 1.0);
         glVertex3f(6.581, 1.66, 4.915);
      glEnd();

      desativarTextura();
   }

   // Botao principal
   glColor3f(0.15, 0.15, 0.15);
   desenharCilindroEntrePontos(6.57, 1.60, 4.99, 6.59, 1.60, 4.99, 0.025, 0.025, 16);

   // Botoes menores
   desenharCilindroEntrePontos(6.57, 1.53, 4.99, 6.59, 1.53, 4.99, 0.012, 0.012, 12);
   desenharCilindroEntrePontos(6.57, 1.48, 4.99, 6.59, 1.48, 4.99, 0.012, 0.012, 12);

   // Alto-falante lateral
   glColor3f(0.28, 0.08, 0.10);
   desenharCilindroEntrePontos(6.38, 1.46, 4.325, 6.38, 1.46, 4.315, 0.075, 0.075, 20);
}

static void desenharQuadro(GLfloat x, GLfloat y, GLfloat z, GLfloat largura, GLfloat altura, GLfloat rotacao, GLuint textura){
   glPushMatrix();
   glTranslatef(x, y, z);
   glRotatef(rotacao, 0.0, 1.0, 0.0);

   // Moldura de madeira
   glColor3f(0.35, 0.23, 0.14);
   desenharBloco(-largura / 2, largura / 2, 0.0, altura, 0.0, 0.04);

   // Base da pintura
   glColor3f(0.82, 0.78, 0.68);
   desenharBloco(-largura / 2 + 0.04, largura / 2 - 0.04, 0.04, altura - 0.04, 0.04, 0.05);

   // Textura da pintura
   if(textura != 0){
      ativarTextura(textura);
      glColor3f(1.0, 1.0, 1.0);

      glBegin(GL_QUADS);
         glNormal3f(0.0, 0.0, 1.0);

         glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
         glVertex3f(-largura / 2 + 0.04, 0.04, 0.051);

         glMultiTexCoord2f(GL_TEXTURE1, 1.0, 0.0);
         glVertex3f(largura / 2 - 0.04, 0.04, 0.051);

         glMultiTexCoord2f(GL_TEXTURE1, 1.0, 1.0);
         glVertex3f(largura / 2 - 0.04, altura - 0.04, 0.051);

         glMultiTexCoord2f(GL_TEXTURE1, 0.0, 1.0);
         glVertex3f(-largura / 2 + 0.04, altura - 0.04, 0.051);
      glEnd();

      desativarTextura();
   }

   glPopMatrix();
}

static void desenharQuadros(void){
   // Parede lateral do sofa
   desenharQuadro(8.80, 2.10, -1.97, 0.80, 1.00, 0.0, texturaQuadroMadruga1);

   // Parede frontal da casa
   desenharQuadro(6.03, 1.25, 6.20, 0.70, 0.90, 90.0, texturaQuadroMadruga2);

   // Parede lateral oposta
   desenharQuadro(14.40, 2.10, 1.53, 0.90, 0.70, 0.0, texturaQuadroMadruga3);
}

void desenharMoveisMadruga(void){
    desenharSofa();
    desenharPoltrona();
    desenharMesa();
    desenharCadeiras();
    desenharArmario();
    desenharComoda();
    desenharTelevisao();
    desenharQuadros();
}

static int colisaoSofa(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 7.50, 10.10, 0.0, 0.95, -1.90, -1.00);
}

static int colisaoPoltrona(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 6.10, 7.00, 0.0, 0.95, -0.675, 0.175);
}

static int colisaoMesa(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 13.00, 15.80, 0.0, 1.10, 3.95, 5.85);
}

static int colisaoCadeira(GLfloat x, GLfloat z, GLfloat pes, GLfloat centroX, GLfloat centroZ){
   return colisaoCaixa(x, z, pes, centroX - 0.325, centroX + 0.325, 0.0, 1.30, centroZ - 0.325, centroZ + 0.325);
}

static int colisaoCadeiras(GLfloat x, GLfloat z, GLfloat pes){
   if(colisaoCadeira(x, z, pes, 14.40, 3.85)) return 1;
   if(colisaoCadeira(x, z, pes, 14.40, 5.95)) return 1;
   if(colisaoCadeira(x, z, pes, 12.90, 4.90)) return 1;
   if(colisaoCadeira(x, z, pes, 15.90, 4.90)) return 1;

   return 0;
}

static int colisaoArmario(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 12.80, 16.00, 0.0, 1.10, 1.60, 2.24);
}

static int colisaoComoda(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 6.10, 6.79, 0.0, 1.20, 4.00, 5.40);
}

static int colisaoTelevisao(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 6.22, 6.59, 1.20, 1.72, 4.315, 5.075);
}

int colisaoMoveisMadruga(GLfloat x, GLfloat z, GLfloat pes){
   if(colisaoSofa(x, z, pes)) return 1;
   if(colisaoPoltrona(x, z, pes)) return 1;
   if(colisaoMesa(x, z, pes)) return 1;
   if(colisaoCadeiras(x, z, pes)) return 1;
   if(colisaoArmario(x, z, pes)) return 1;
   if(colisaoComoda(x, z, pes)) return 1;
   if(colisaoTelevisao(x, z, pes)) return 1;

   return 0;
}