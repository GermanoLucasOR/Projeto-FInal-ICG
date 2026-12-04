#include "moveisFlorinda.h"
#include "geometria.h"
#include "colisoes.h"
#include "texturas.h"

static void desenharSofa(void){
   // Base de sustentacao
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(-1.85, -0.95, 0.0, 0.10, -12.95, -10.25);

   // Estrutura inferior
   glColor3f(0.80, 0.70, 0.43);
   desenharBloco(-1.90, -0.90, 0.10, 0.30, -13.00, -10.20);

   // Assento
   glColor3f(0.88, 0.78, 0.52);
   desenharBloco(-1.65, -0.90, 0.30, 0.50, -12.75, -10.45);

   // Encosto
   glColor3f(0.85, 0.75, 0.48);
   desenharBloco(-1.90, -1.65, 0.30, 1.10, -13.00, -10.20);

   // Braco esquerdo
   glColor3f(0.85, 0.75, 0.48);
   desenharBloco(-1.65, -0.90, 0.30, 0.75, -10.45, -10.20);

   // Braco direito
   desenharBloco(-1.65, -0.90, 0.30, 0.75, -13.00, -12.75);
}

static void desenharPoltrona(void){
   // Base de sustentacao
   glColor3f(0.25, 0.16, 0.10);
   desenharBloco(0.25, 1.35, 0.0, 0.10, -13.95, -13.05);

   // Estrutura inferior
   glColor3f(0.80, 0.70, 0.43);
   desenharBloco(0.20, 1.40, 0.10, 0.30, -14.00, -13.00);

   // Assento
   glColor3f(0.88, 0.78, 0.52);
   desenharBloco(0.45, 1.15, 0.30, 0.50, -13.75, -13.00);

   // Encosto
   glColor3f(0.85, 0.75, 0.48);
   desenharBloco(0.20, 1.40, 0.30, 1.10, -14.00, -13.75);

   // Braco esquerdo
   desenharBloco(0.20, 0.45, 0.30, 0.75, -13.75, -13.00);

   // Braco direito
   desenharBloco(1.15, 1.40, 0.30, 0.75, -13.75, -13.00);
}

static void desenharMesaCentro(void){
   // Pes da mesa
   glColor3f(0.28, 0.16, 0.10);
   desenharBloco(-0.05, 0.05, 0.0, 0.47, -12.45, -12.35);
   desenharBloco(0.65, 0.75, 0.0, 0.47, -12.45, -12.35);
   desenharBloco(-0.05, 0.05, 0.0, 0.47, -10.85, -10.75);
   desenharBloco(0.65, 0.75, 0.0, 0.47, -10.85, -10.75);

   // Tampo da mesa
   glColor3f(0.38, 0.23, 0.15);
   desenharBloco(-0.10, 0.80, 0.47, 0.55, -12.50, -10.70);
}

static void desenharMesaLateral(void){
   // Pes da mesa
   glColor3f(0.28, 0.16, 0.10);
   desenharBloco(-1.85, -1.77, 0.0, 0.62, -10.00, -9.92);
   desenharBloco(-1.38, -1.30, 0.0, 0.62, -10.00, -9.92);
   desenharBloco(-1.85, -1.77, 0.0, 0.62, -9.53, -9.45);
   desenharBloco(-1.38, -1.30, 0.0, 0.62, -9.53, -9.45);

   // Tampo da mesa
   glColor3f(0.38, 0.23, 0.15);
   desenharBloco(-1.90, -1.25, 0.62, 0.70, -10.05, -9.40);
}

static void desenharMesaTV(void){
   // Pes da mesa
   glColor3f(0.28, 0.16, 0.10);
   desenharBloco(4.30, 4.40, 0.0, 0.67, -12.20, -12.10);
   desenharBloco(4.75, 4.85, 0.0, 0.67, -12.20, -12.10);
   desenharBloco(4.30, 4.40, 0.0, 0.67, -11.10, -11.00);
   desenharBloco(4.75, 4.85, 0.0, 0.67, -11.10, -11.00);

   // Tampo da mesa
   glColor3f(0.38, 0.23, 0.15);
   desenharBloco(4.25, 4.90, 0.67, 0.75, -12.25, -10.95);

   // Prateleira inferior
   glColor3f(0.32, 0.18, 0.12);
   desenharBloco(4.30, 4.85, 0.20, 0.26, -12.20, -11.00);
}

static void desenharTV(void){
   // Gabinete
   glColor3f(0.18, 0.17, 0.15);
   desenharBloco(4.32, 4.82, 0.75, 1.40, -12.075, -11.125);

   // Moldura frontal
   glColor3f(0.30, 0.29, 0.26);
   desenharBloco(4.30, 4.32, 0.80, 1.35, -12.025, -11.175);

   // Tela
   glColor3f(0.12, 0.15, 0.16);
   desenharBloco(4.28, 4.30, 0.85, 1.30, -11.975, -11.375);

   // Textura da tela
   if(texturaTelaFlorinda != 0){
      ativarTextura(texturaTelaFlorinda);
      glColor3f(1.0, 1.0, 1.0);

      glBegin(GL_QUADS);
         glNormal3f(-1.0, 0.0, 0.0);

         glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
         glVertex3f(4.279, 0.85, -11.975);

         glMultiTexCoord2f(GL_TEXTURE1, 1.0, 0.0);
         glVertex3f(4.279, 0.85, -11.375);

         glMultiTexCoord2f(GL_TEXTURE1, 1.0, 1.0);
         glVertex3f(4.279, 1.30, -11.375);

         glMultiTexCoord2f(GL_TEXTURE1, 0.0, 1.0);
         glVertex3f(4.279, 1.30, -11.975);
      glEnd();

      desativarTextura();
   }

   // Painel de controles
   glColor3f(0.22, 0.21, 0.19);
   desenharBloco(4.28, 4.30, 0.85, 1.30, -11.325, -11.225);

   // Botoes
   glColor3f(0.55, 0.55, 0.52);
   desenharCilindroEntrePontos(4.28, 1.22, -11.275, 4.25, 1.22, -11.275, 0.035, 0.035, 16);
   desenharCilindroEntrePontos(4.28, 1.10, -11.275, 4.25, 1.10, -11.275, 0.035, 0.035, 16);

   // Base das antenas
   glColor3f(0.15, 0.15, 0.15);
   desenharCilindroEntrePontos(4.60, 1.40, -11.60, 4.60, 1.45, -11.60, 0.08, 0.05, 16);

   // Antenas
   glColor3f(0.65, 0.65, 0.65);
   desenharCilindroEntrePontos(4.60, 1.45, -11.60, 4.60, 1.85, -12.00, 0.012, 0.008, 12);
   desenharCilindroEntrePontos(4.60, 1.45, -11.60, 4.60, 1.85, -11.20, 0.012, 0.008, 12);
}

static void desenharMesaJantar(void){
   // Pes da mesa
   glColor3f(0.28, 0.16, 0.10);
   desenharBloco(0.94, 1.06, 0.0, 1.00, -17.06, -16.94);
   desenharBloco(1.94, 2.06, 0.0, 1.00, -17.06, -16.94);
   desenharBloco(0.94, 1.06, 0.0, 1.00, -16.06, -15.94);
   desenharBloco(1.94, 2.06, 0.0, 1.00, -16.06, -15.94);

   // Tampo circular
   glColor3f(0.38, 0.23, 0.15);
   desenharCilindroEntrePontos(1.50, 1.00, -16.50, 1.50, 1.10, -16.50, 1.00, 1.00, 64);

   // Face superior do tampo
   glPushMatrix();
   glTranslatef(1.50, 1.10, -16.50);
   desenharDiscoHorizontal(1.00, 64);
   glPopMatrix();

   // Face inferior do tampo
   glPushMatrix();
   glTranslatef(1.50, 1.00, -16.50);
   glRotatef(180.0, 1.0, 0.0, 0.0);
   desenharDiscoHorizontal(1.00, 64);
   glPopMatrix();
}

static void desenharCadeira(GLfloat x, GLfloat z, GLfloat rotacao){
   glPushMatrix();
   glTranslatef(x, 0.0, z);
   glRotatef(rotacao, 0.0, 1.0, 0.0);

   // Pes dianteiros
   glColor3f(0.28, 0.16, 0.10);
   desenharBloco(-0.30, -0.22, 0.0, 0.50, 0.22, 0.30);
   desenharBloco(0.22, 0.30, 0.0, 0.50, 0.22, 0.30);

   // Pes traseiros
   desenharBloco(-0.30, -0.22, 0.0, 0.50, -0.30, -0.22);
   desenharBloco(0.22, 0.30, 0.0, 0.50, -0.30, -0.22);

   // Sustentacao do encosto
   desenharBloco(-0.30, -0.22, 0.57, 1.45, -0.30, -0.22);
   desenharBloco(0.22, 0.30, 0.57, 1.45, -0.30, -0.22);

   // Estrutura do assento
   glColor3f(0.38, 0.23, 0.15);
   desenharBloco(-0.325, 0.325, 0.50, 0.57, -0.325, 0.325);

   // Estrutura do encosto
   desenharBloco(-0.22, 0.22, 0.85, 1.45, -0.30, -0.22);

   // Estofamento do assento
   glColor3f(0.88, 0.83, 0.70);
   desenharBloco(-0.30, 0.30, 0.57, 0.65, -0.21, 0.30);

   // Estofamento do encosto
   desenharBloco(-0.22, 0.22, 0.93, 1.37, -0.22, -0.14);

   glPopMatrix();
}

static void desenharCadeiras(void){
   desenharCadeira(1.50, -17.85, 0.0);
   desenharCadeira(1.50, -15.15, 180.0);
   desenharCadeira(0.15, -16.50, 90.0);
   desenharCadeira(2.85, -16.50, -90.0);
}

static void desenharArmario(void){
   glPushMatrix();
   glTranslatef(17.0, 0.0, -13.00);
   glRotatef(90.0, 0.0, 1.0, 0.0);

   // Base de sustentacao
   glColor3f(0.65, 0.62, 0.52);
   desenharBloco(1.85, 4.55, 0.0, 0.10, -18.85, -18.35);

   // Corpo do armario
   glColor3f(0.88, 0.86, 0.78);
   desenharBloco(1.80, 4.60, 0.10, 1.10, -18.90, -18.36);

   // Tampo superior
   glColor3f(0.78, 0.75, 0.65);
   desenharBloco(1.80, 4.60, 1.10, 1.15, -18.90, -18.30);

   // Portas
   glColor3f(0.94, 0.92, 0.84);
   desenharBloco(1.85, 2.70, 0.15, 0.77, -18.36, -18.32);
   desenharBloco(2.775, 3.625, 0.15, 0.77, -18.36, -18.32);
   desenharBloco(3.70, 4.55, 0.15, 0.77, -18.36, -18.32);

   // Gavetas
   desenharBloco(1.85, 2.70, 0.82, 1.05, -18.36, -18.32);
   desenharBloco(2.775, 3.625, 0.82, 1.05, -18.36, -18.32);
   desenharBloco(3.70, 4.55, 0.82, 1.05, -18.36, -18.32);

   // Puxadores das portas
   glColor3f(0.35, 0.25, 0.15);
   desenharBloco(2.55, 2.60, 0.50, 0.65, -18.32, -18.28);
   desenharBloco(3.475, 3.525, 0.50, 0.65, -18.32, -18.28);
   desenharBloco(4.40, 4.45, 0.50, 0.65, -18.32, -18.28);

   // Puxadores das gavetas
   desenharBloco(2.175, 2.375, 0.91, 0.96, -18.32, -18.28);
   desenharBloco(3.10, 3.30, 0.91, 0.96, -18.32, -18.28);
   desenharBloco(4.025, 4.225, 0.91, 0.96, -18.32, -18.28);

   glPopMatrix();
}

static void desenharTapete(void){
   // Bordas do tapete
   glColor3f(0.38, 0.25, 0.15);
   desenharBloco(-0.85, -0.75, 0.005, 0.015, -13.30, -9.90);
   desenharBloco(1.45, 1.55, 0.005, 0.015, -13.30, -9.90);
   desenharBloco(-0.75, 1.45, 0.005, 0.015, -13.30, -13.20);
   desenharBloco(-0.75, 1.45, 0.005, 0.015, -10.00, -9.90);

   // Parte central do tapete
   glColor3f(0.65, 0.49, 0.30);
   desenharBloco(-0.75, 1.45, 0.005, 0.015, -13.20, -10.00);
}

static void desenharQuadro(GLfloat x, GLfloat y, GLfloat z, GLfloat largura, GLfloat altura, GLfloat rotacao, GLuint textura){
   glPushMatrix();
   glTranslatef(x, y, z);
   glRotatef(rotacao, 0.0, 1.0, 0.0);

   // Moldura
   glColor3f(0.35, 0.23, 0.14);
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
   // Quadros acima do sofa
   desenharQuadro(-1.96, 2.00, -12.25, 0.75, 0.95, 90.0, texturaQuadroFlorinda1);
   desenharQuadro(-1.96, 2.00, -10.95, 0.75, 0.95, 90.0, texturaQuadroFlorinda2);

   // Quadro grande acima do armario
   desenharQuadro(-1.96, 1.90, -16.20, 1.80, 1.10, 90.0, texturaQuadroFlorinda3);

   // Quadro na parede dos fundos
   desenharQuadro(1.50, 2.00, -18.96, 0.90, 1.10, 0.0, texturaQuadroFlorinda4);
}

void desenharMoveisFlorinda(void){
    desenharSofa();
    desenharPoltrona();
    desenharMesaCentro();
    desenharMesaLateral();
    desenharMesaTV();
    desenharTV();
    desenharMesaJantar();
    desenharCadeiras();
    desenharArmario();
    desenharTapete();
    desenharQuadros();
}

static int colisaoSofa(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, -1.90, -0.90, 0.0, 1.10, -13.00, -10.20);
}

static int colisaoPoltrona(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 0.20, 1.40, 0.0, 1.10, -14.00, -13.00);
}

static int colisaoMesaCentro(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, -0.10, 0.80, 0.0, 0.55, -12.50, -10.70);
}

static int colisaoMesaLateral(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, -1.90, -1.25, 0.0, 0.70, -10.05, -9.40);
}

static int colisaoMesaTV(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 4.25, 4.90, 0.0, 0.75, -12.25, -10.95);
}

static int colisaoTV(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, 4.25, 4.82, 0.75, 1.40, -12.075, -11.125);
}

static int colisaoMesaJantar(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCilindro(x, z, pes, 1.50, -16.50, 0.0, 1.10, 1.00);
}

static int colisaoCadeiras(GLfloat x, GLfloat z, GLfloat pes){
   if(colisaoCaixaOrientada(x, z, pes, 1.50, -17.85, 0.0, 0.325, 0.325, 0.0, 1.45)) return 1;
   if(colisaoCaixaOrientada(x, z, pes, 1.50, -15.15, 180.0, 0.325, 0.325, 0.0, 1.45)) return 1;
   if(colisaoCaixaOrientada(x, z, pes, 0.15, -16.50, 90.0, 0.325, 0.325, 0.0, 1.45)) return 1;
   if(colisaoCaixaOrientada(x, z, pes, 2.85, -16.50, -90.0, 0.325, 0.325, 0.0, 1.45)) return 1;

   return 0;
}

static int colisaoArmario(GLfloat x, GLfloat z, GLfloat pes){
   return colisaoCaixa(x, z, pes, -1.90, -1.28, 0.0, 1.15, -17.60, -14.80);
}

int colisaoMoveisFlorinda(GLfloat x, GLfloat z, GLfloat pes){
   if(colisaoSofa(x, z, pes)) return 1;
   if(colisaoPoltrona(x, z, pes)) return 1;
   if(colisaoMesaCentro(x, z, pes)) return 1;
   if(colisaoMesaLateral(x, z, pes)) return 1;
   if(colisaoMesaTV(x, z, pes)) return 1;
   if(colisaoTV(x, z, pes)) return 1;
   if(colisaoMesaJantar(x, z, pes)) return 1;
   if(colisaoCadeiras(x, z, pes)) return 1;
   if(colisaoArmario(x, z, pes)) return 1;

   return 0;
}