#include "moveisClotilde.h"
#include "geometria.h"
#include "colisoes.h"
#include "texturas.h"

static void desenharSofa(){
   // Base de madeira
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(7.65, 10.15, 0.0, 0.12, -6.05, -5.15);

   // Estrutura inferior
   glColor3f(0.42, 0.43, 0.27);
   desenharBloco(7.60, 10.20, 0.12, 0.40, -6.10, -5.10);

   // Almofadas do assento
   glColor3f(0.56, 0.57, 0.38);
   desenharBloco(7.85, 8.89, 0.40, 0.55, -6.05, -5.35);
   desenharBloco(8.91, 9.95, 0.40, 0.55, -6.05, -5.35);

   // Estrutura do encosto
   glColor3f(0.42, 0.43, 0.27);
   desenharBloco(7.85, 9.95, 0.40, 1.10, -5.30, -5.10);

   // Almofadas do encosto
   glColor3f(0.52, 0.53, 0.35);
   desenharBloco(7.85, 8.89, 0.55, 1.05, -5.45, -5.30);
   desenharBloco(8.91, 9.95, 0.55, 1.05, -5.45, -5.30);

   // Bracos laterais
   glColor3f(0.48, 0.49, 0.31);
   desenharBloco(7.60, 7.85, 0.40, 0.80, -6.10, -5.10);
   desenharBloco(9.95, 10.20, 0.40, 0.80, -6.10, -5.10);
}

static void desenharPoltrona(void){
   // Base de madeira
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(8.35, 9.45, 0.0, 0.12, -8.85, -7.95);

   // Estrutura inferior
   glColor3f(0.42, 0.43, 0.27);
   desenharBloco(8.30, 9.50, 0.12, 0.40, -8.90, -7.90);

   // Almofada do assento
   glColor3f(0.56, 0.57, 0.38);
   desenharBloco(8.55, 9.25, 0.40, 0.55, -8.65, -7.95);

   // Estrutura do encosto
   glColor3f(0.42, 0.43, 0.27);
   desenharBloco(8.55, 9.25, 0.40, 1.10, -8.90, -8.70);

   // Almofada do encosto
   glColor3f(0.52, 0.53, 0.35);
   desenharBloco(8.55, 9.25, 0.55, 1.05, -8.70, -8.55);

   // Bracos laterais
   glColor3f(0.48, 0.49, 0.31);
   desenharBloco(8.30, 8.55, 0.40, 0.80, -8.90, -7.90);
   desenharBloco(9.25, 9.50, 0.40, 0.80, -8.90, -7.90);
}

static void desenharMesaCentro(void){
   // Pes da mesa
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(8.35, 8.45, 0.0, 0.47, -7.20, -7.10);
   desenharBloco(8.35, 8.45, 0.0, 0.47, -6.90, -6.80);
   desenharBloco(9.35, 9.45, 0.0, 0.47, -7.20, -7.10);
   desenharBloco(9.35, 9.45, 0.0, 0.47, -6.90, -6.80);

   // Tampo oval
   glColor3f(0.35, 0.22, 0.13);

   glPushMatrix();
   glTranslatef(8.90, 0.47, -7.00);
   glScalef(0.80, 1.0, 0.35);

   desenharCilindroEntrePontos(0.0, 0.0, 0.0, 0.0, 0.08, 0.0, 1.0, 1.0, 64);

   // Face inferior
   glPushMatrix();
   glRotatef(180.0, 1.0, 0.0, 0.0);
   desenharDiscoHorizontal(1.0, 64);
   glPopMatrix();

   // Face superior
   glTranslatef(0.0, 0.08, 0.0);
   desenharDiscoHorizontal(1.0, 64);

   glPopMatrix();
}

static void desenharMesaLateral(void){
   // Pes da mesa
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(11.90, 12.00, 0.0, 0.62, -5.80, -5.70);
   desenharBloco(11.90, 12.00, 0.0, 0.62, -5.30, -5.20);
   desenharBloco(12.40, 12.50, 0.0, 0.62, -5.80, -5.70);
   desenharBloco(12.40, 12.50, 0.0, 0.62, -5.30, -5.20);

   // Tampo
   glColor3f(0.35, 0.22, 0.13);
   desenharBloco(11.85, 12.55, 0.62, 0.70, -5.85, -5.15);
}

static void desenharTapete(void){
   // Bordas do tapete
   glColor3f(0.35, 0.23, 0.14);

   // Borda esquerda
   desenharBloco(8.90, 9.00, 0.005, 0.015, -8.30, -5.80);

   // Borda direita
   desenharBloco(11.80, 11.90, 0.005, 0.015, -8.30, -5.80);

   // Borda frontal
   desenharBloco(9.00, 11.80, 0.005, 0.015, -5.90, -5.80);

   // Borda traseira
   desenharBloco(9.00, 11.80, 0.005, 0.015, -8.30, -8.20);

   // Superficie central
   glColor3f(0.58, 0.46, 0.30);
   desenharBloco(9.00, 11.80, 0.005, 0.015, -8.20, -5.90);
}

static void desenharMesaPequena(void){
   // Pes da mesa
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(8.65, 8.80, 0.0, 0.80, -13.80, -13.65);
   desenharBloco(8.65, 8.80, 0.0, 0.80, -13.15, -13.00);
   desenharBloco(10.00, 10.15, 0.0, 0.80, -13.80, -13.65);
   desenharBloco(10.00, 10.15, 0.0, 0.80, -13.15, -13.00);

   // Reforcos da estrutura
   glColor3f(0.30, 0.19, 0.11);
   desenharBloco(8.80, 10.00, 0.65, 0.80, -13.80, -13.65);
   desenharBloco(8.80, 10.00, 0.65, 0.80, -13.15, -13.00);
   desenharBloco(8.65, 8.80, 0.65, 0.80, -13.65, -13.15);
   desenharBloco(10.00, 10.15, 0.65, 0.80, -13.65, -13.15);

   // Tampo
   glColor3f(0.38, 0.25, 0.15);
   desenharBloco(8.60, 10.20, 0.80, 0.90, -13.85, -12.95);
}

static void desenharCaldeirao(void){
   glPushMatrix();
   glTranslatef(11.65, 0.0, -13.00);

   // Tres pes de sustentacao
   glColor3f(0.12, 0.12, 0.12);
   desenharCilindroEntrePontos(0.0, 0.0, 0.38, 0.0, 0.25, 0.25, 0.07, 0.09, 24);
   desenharCilindroEntrePontos(-0.33, 0.0, -0.19, -0.22, 0.25, -0.13, 0.07, 0.09, 24);
   desenharCilindroEntrePontos(0.33, 0.0, -0.19, 0.22, 0.25, -0.13, 0.07, 0.09, 24);

   // Superficie externa do corpo
   glColor3f(0.15, 0.15, 0.15);
   desenharCilindroEntrePontos(0.0, 0.18, 0.0, 0.0, 0.28, 0.0, 0.28, 0.43, 64);
   desenharCilindroEntrePontos(0.0, 0.28, 0.0, 0.0, 0.45, 0.0, 0.43, 0.55, 64);
   desenharCilindroEntrePontos(0.0, 0.45, 0.0, 0.0, 0.65, 0.0, 0.55, 0.60, 64);
   desenharCilindroEntrePontos(0.0, 0.65, 0.0, 0.0, 0.85, 0.0, 0.60, 0.55, 64);
   desenharCilindroEntrePontos(0.0, 0.85, 0.0, 0.0, 1.02, 0.0, 0.55, 0.47, 64);

   // Fundo externo
   glPushMatrix();
   glTranslatef(0.0, 0.18, 0.0);
   glRotatef(180.0, 1.0, 0.0, 0.0);
   desenharDiscoHorizontal(0.28, 64);
   glPopMatrix();

   // Superficie interna
   glColor3f(0.08, 0.08, 0.08);
   desenharCilindroEntrePontos(0.0, 1.02, 0.0, 0.0, 0.85, 0.0, 0.41, 0.49, 64);
   desenharCilindroEntrePontos(0.0, 0.85, 0.0, 0.0, 0.65, 0.0, 0.49, 0.54, 64);
   desenharCilindroEntrePontos(0.0, 0.65, 0.0, 0.0, 0.45, 0.0, 0.54, 0.49, 64);
   desenharCilindroEntrePontos(0.0, 0.45, 0.0, 0.0, 0.28, 0.0, 0.49, 0.34, 64);

   // Fundo interno
   glPushMatrix();
   glTranslatef(0.0, 0.28, 0.0);
   desenharDiscoHorizontal(0.34, 64);
   glPopMatrix();

   // Borda superior
   glColor3f(0.20, 0.20, 0.20);
   glPushMatrix();
   glTranslatef(0.0, 1.02, 0.0);
   glRotatef(90.0, 1.0, 0.0, 0.0);
   glutSolidTorus(0.04, 0.44, 16, 64);
   glPopMatrix();

   // Alca esquerda
   glColor3f(0.18, 0.18, 0.18);
   glPushMatrix();
   glTranslatef(-0.59, 0.82, 0.0);
   glutSolidTorus(0.035, 0.13, 16, 32);
   glPopMatrix();

   // Alca direita
   glPushMatrix();
   glTranslatef(0.59, 0.82, 0.0);
   glutSolidTorus(0.035, 0.13, 16, 32);
   glPopMatrix();

   glPopMatrix();
}

static void desenharArmario(void){
   // Base
   glColor3f(0.22, 0.14, 0.08);
   desenharBloco(8.12, 8.68, 0.0, 0.10, -12.25, -10.15);

   // Estrutura principal
   glColor3f(0.32, 0.21, 0.13);
   desenharBloco(8.12, 8.68, 0.10, 1.23, -12.25, -10.15);

   // Tampo superior
   glColor3f(0.38, 0.25, 0.15);
   desenharBloco(8.10, 8.75, 1.23, 1.30, -12.30, -10.10);

   // Portas inferiores
   glColor3f(0.40, 0.27, 0.17);
   desenharBloco(8.68, 8.72, 0.15, 0.85, -12.20, -11.23);
   desenharBloco(8.68, 8.72, 0.15, 0.85, -11.17, -10.20);

   // Gavetas superiores
   glColor3f(0.43, 0.29, 0.18);
   desenharBloco(8.68, 8.72, 0.90, 1.18, -12.20, -11.23);
   desenharBloco(8.68, 8.72, 0.90, 1.18, -11.17, -10.20);

   // Puxadores das portas
   glColor3f(0.65, 0.48, 0.22);
   desenharBloco(8.72, 8.75, 0.45, 0.60, -11.36, -11.31);
   desenharBloco(8.72, 8.75, 0.45, 0.60, -11.09, -11.04);

   // Puxadores das gavetas
   desenharBloco(8.72, 8.75, 1.02, 1.07, -11.84, -11.59);
   desenharBloco(8.72, 8.75, 1.02, 1.07, -10.81, -10.56);
}

static void desenharQuadro(GLfloat x, GLfloat y, GLfloat z, GLfloat largura, GLfloat altura, GLfloat rotacao, GLuint textura){
   glPushMatrix();
   glTranslatef(x, y, z);
   glRotatef(rotacao, 0.0, 1.0, 0.0);

   // Moldura
   glColor3f(0.28, 0.18, 0.10);
   desenharBloco(-largura / 2, largura / 2, 0.0, altura, 0.0, 0.04);

   // Superficie interna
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
   // Quadro acima do sofa
   desenharQuadro(10.40, 2.10, -5.04, 1.40, 0.90, 180.0, texturaQuadroClotilde1);

   // Quadro acima do armario
   desenharQuadro(8.04, 2.00, -11.20, 0.90, 1.10, 90.0, texturaQuadroClotilde2);

   // Quadro acima da mesa pequena
   desenharQuadro(9.40, 1.90, -13.96, 0.80, 0.95, 0.0, texturaQuadroClotilde3);
}

void desenharMoveisClotilde(void){
   glPushMatrix();
   glTranslatef(1.50, 0.0, 0.0);
   desenharSofa();
   desenharPoltrona();
   desenharMesaCentro();
   glPopMatrix();
   desenharMesaLateral();
   desenharTapete();
   desenharMesaPequena();
   desenharCaldeirao();
   desenharArmario();
   desenharQuadros();
}

static int colisaoSofa(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 9.10, 11.70, 0.0, 1.10, -6.10, -5.10);
}

static int colisaoPoltrona(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 9.80, 11.00, 0.0, 1.10, -8.90, -7.90);
}

static int colisaoMesaCentro(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 9.60, 11.20, 0.0, 0.55, -7.35, -6.65);
}

static int colisaoMesaLateral(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 11.85, 12.55, 0.0, 0.70, -5.85, -5.15);
}

static int colisaoMesaPequena(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 8.60, 10.20, 0.0, 0.90, -13.85, -12.95);
}

static int colisaoCaldeirao(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCilindro(x, z, pes, 11.65, -13.00, 0.0, 1.06, 0.76);
}

static int colisaoArmario(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 8.10, 8.75, 0.0, 1.30, -12.30, -10.10);
}

int colisaoMoveisClotilde(GLfloat x, GLfloat z, GLfloat pes){
   if(colisaoSofa(x, z, pes)) return 1;
   if(colisaoPoltrona(x, z, pes)) return 1;
   if(colisaoMesaCentro(x, z, pes)) return 1;
   if(colisaoMesaLateral(x, z, pes)) return 1;
   if(colisaoMesaPequena(x, z, pes)) return 1;
   if(colisaoCaldeirao(x, z, pes)) return 1;
   if(colisaoArmario(x, z, pes)) return 1;

   return 0;
}