#include "cenario.h"
#include "geometria.h"
#include "iluminacao.h"
#include "texturas.h"

#include "objetos/barril.h"
#include "objetos/vasos.h"
#include "objetos/tanques.h"
#include "objetos/caixotes.h"
#include "objetos/botijoes.h"
#include "objetos/amarelinha.h"
#include "objetos/vassoura.h"

#include "objetos/portas.h"
#include "objetos/janelas.h"

#include "objetos/moveisMadruga.h"
#include "objetos/moveisFlorinda.h"
#include "objetos/moveisClotilde.h"

static void desenharChao(void){
   ativarTextura(texturaChao);

   if(texturaChao != 0)
      glColor3f(1.0, 1.0, 1.0);
   else
      glColor3f(0.8, 0.8, 0.8);

   glBegin(GL_QUADS);
      glNormal3f(0.0, 1.0, 0.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
      glVertex3f(-10.0, 0.0, -20.0);

      glMultiTexCoord2f(GL_TEXTURE1, 15.0, 0.0);
      glVertex3f(20.0, 0.0, -20.0);

      glMultiTexCoord2f(GL_TEXTURE1, 15.0, 13.5);
      glVertex3f(20.0, 0.0, 7.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 13.5);
      glVertex3f(-10.0, 0.0, 7.0);
   glEnd();

   desativarTextura();
}

static void desenharPisoMadruga(void){
   ativarTextura(texturaPisoMadruga);

   if(texturaPisoMadruga != 0)
      glColor3f(1.0, 1.0, 1.0);
   else
      glColor3f(0.8, 0.8, 0.8);

   glBegin(GL_QUADS);
      glNormal3f(0.0, 1.0, 0.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
      glVertex3f(6.0, 0.001, -2.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 4.5);
      glVertex3f(6.0, 0.001, 7.0);

      glMultiTexCoord2f(GL_TEXTURE1, 6.0, 4.5);
      glVertex3f(18.0, 0.001, 7.0);

      glMultiTexCoord2f(GL_TEXTURE1, 6.0, 0.0);
      glVertex3f(18.0, 0.001, -2.0);
   glEnd();

   desativarTextura();
}

static void desenharPisoFlorinda(void){
   ativarTextura(texturaPisoFlorinda);

   if(texturaPisoFlorinda != 0)
      glColor3f(1.0, 1.0, 1.0);
   else
      glColor3f(0.8, 0.8, 0.8);

   glBegin(GL_QUADS);
      glNormal3f(0.0, 1.0, 0.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
      glVertex3f(-2.0, 0.001, -19.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 5.0);
      glVertex3f(-2.0, 0.001, -9.0);

      glMultiTexCoord2f(GL_TEXTURE1, 3.5, 5.0);
      glVertex3f(5.0, 0.001, -9.0);

      glMultiTexCoord2f(GL_TEXTURE1, 3.5, 0.0);
      glVertex3f(5.0, 0.001, -19.0);
   glEnd();

   desativarTextura();
}

static void desenharPisoClotilde(void){
   ativarTextura(texturaPisoClotilde);

   if(texturaPisoClotilde != 0)
      glColor3f(1.0, 1.0, 1.0);
   else
      glColor3f(0.8, 0.8, 0.8);

   glBegin(GL_QUADS);
      glNormal3f(0.0, 1.0, 0.0);

      // Piso da sala principal
      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 2.5);
      glVertex3f(5.0, 0.001, -9.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 4.5);
      glVertex3f(5.0, 0.001, -5.0);

      glMultiTexCoord2f(GL_TEXTURE1, 4.0, 4.5);
      glVertex3f(13.0, 0.001, -5.0);

      glMultiTexCoord2f(GL_TEXTURE1, 4.0, 2.5);
      glVertex3f(13.0, 0.001, -9.0);

      // Piso do comodo complementar
      glMultiTexCoord2f(GL_TEXTURE1, 1.5, 0.0);
      glVertex3f(8.0, 0.001, -14.0);

      glMultiTexCoord2f(GL_TEXTURE1, 1.5, 2.5);
      glVertex3f(8.0, 0.001, -9.0);

      glMultiTexCoord2f(GL_TEXTURE1, 4.0, 2.5);
      glVertex3f(13.0, 0.001, -9.0);

      glMultiTexCoord2f(GL_TEXTURE1, 4.0, 0.0);
      glVertex3f(13.0, 0.001, -14.0);
   glEnd();

   desativarTextura();
}

static void desenharBlocoTexturizado(GLfloat xa, GLfloat xb, GLfloat ya, GLfloat yb, GLfloat za, GLfloat zb){
   glBegin(GL_QUADS);

      // Face frontal (+Z)
      glNormal3f(0.0, 0.0, 1.0);
      glMultiTexCoord2f(GL_TEXTURE1, xa, ya);
      glVertex3f(xa, ya, zb);
      glMultiTexCoord2f(GL_TEXTURE1, xb, ya);
      glVertex3f(xb, ya, zb);
      glMultiTexCoord2f(GL_TEXTURE1, xb, yb);
      glVertex3f(xb, yb, zb);
      glMultiTexCoord2f(GL_TEXTURE1, xa, yb);
      glVertex3f(xa, yb, zb);

      // Face traseira (-Z)
      glNormal3f(0.0, 0.0, -1.0);
      glMultiTexCoord2f(GL_TEXTURE1, xb, ya);
      glVertex3f(xb, ya, za);
      glMultiTexCoord2f(GL_TEXTURE1, xa, ya);
      glVertex3f(xa, ya, za);
      glMultiTexCoord2f(GL_TEXTURE1, xa, yb);
      glVertex3f(xa, yb, za);
      glMultiTexCoord2f(GL_TEXTURE1, xb, yb);
      glVertex3f(xb, yb, za);

      // Face direita (+X)
      glNormal3f(1.0, 0.0, 0.0);
      glMultiTexCoord2f(GL_TEXTURE1, zb, ya);
      glVertex3f(xb, ya, zb);
      glMultiTexCoord2f(GL_TEXTURE1, za, ya);
      glVertex3f(xb, ya, za);
      glMultiTexCoord2f(GL_TEXTURE1, za, yb);
      glVertex3f(xb, yb, za);
      glMultiTexCoord2f(GL_TEXTURE1, zb, yb);
      glVertex3f(xb, yb, zb);

      // Face esquerda (-X)
      glNormal3f(-1.0, 0.0, 0.0);
      glMultiTexCoord2f(GL_TEXTURE1, za, ya);
      glVertex3f(xa, ya, za);
      glMultiTexCoord2f(GL_TEXTURE1, zb, ya);
      glVertex3f(xa, ya, zb);
      glMultiTexCoord2f(GL_TEXTURE1, zb, yb);
      glVertex3f(xa, yb, zb);
      glMultiTexCoord2f(GL_TEXTURE1, za, yb);
      glVertex3f(xa, yb, za);

      // Face superior (+Y)
      glNormal3f(0.0, 1.0, 0.0);
      glMultiTexCoord2f(GL_TEXTURE1, xa, za);
      glVertex3f(xa, yb, za);
      glMultiTexCoord2f(GL_TEXTURE1, xa, zb);
      glVertex3f(xa, yb, zb);
      glMultiTexCoord2f(GL_TEXTURE1, xb, zb);
      glVertex3f(xb, yb, zb);
      glMultiTexCoord2f(GL_TEXTURE1, xb, za);
      glVertex3f(xb, yb, za);

      // Face inferior (-Y)
      glNormal3f(0.0, -1.0, 0.0);
      glMultiTexCoord2f(GL_TEXTURE1, xa, za);
      glVertex3f(xa, ya, za);
      glMultiTexCoord2f(GL_TEXTURE1, xb, za);
      glVertex3f(xb, ya, za);
      glMultiTexCoord2f(GL_TEXTURE1, xb, zb);
      glVertex3f(xb, ya, zb);
      glMultiTexCoord2f(GL_TEXTURE1, xa, zb);
      glVertex3f(xa, ya, zb);

   glEnd();
}

static void desenharParedeFundo(void){
   // Piso interno da Gloria, na mesma altura do patamar (y=3).
   glColor3f(0.53f, 0.28f, 0.28f);
   desenharBloco(-5, -2, 2.94f, 3.0f, -12, -9);

   ativarTextura(texturaReboco);

   // SUPERIOR
   glColor3f(0.95, 0.95, 0.85);

   // Vao Florinda: x 2.4..4.1, y 0..2.6.
   // Janela Florinda: vao x=-0.80..0.80, y=0.90..2.90.
   desenharBlocoTexturizado(-2, -0.80, 1, 5, -9.03, -8.97);
   desenharBlocoTexturizado(0.80, 2.4, 1, 5, -9.03, -8.97);
   desenharBlocoTexturizado(-0.80, 0.80, 2.90, 5, -9.03, -8.97);
   desenharBlocoTexturizado(4.1, 5, 1, 5, -9.03, -8.97);
   desenharBlocoTexturizado(2.4, 4.1, 2.6, 5, -9.03, -8.97);

   // INFERIOR
   glColor3f(0.53, 0.28, 0.28);

   desenharBlocoTexturizado(-5, -0.80, 0, 1, -9.03, -8.97);
   desenharBlocoTexturizado(0.80, 2.4, 0, 1, -9.03, -8.97);
   desenharBlocoTexturizado(-0.80, 0.80, 0, 0.90, -9.03, -8.97);
   desenharBlocoTexturizado(4.1, 5, 0, 1, -9.03, -8.97);

   // PRIMEIRO ANDAR
   glColor3f(1.0, 0.86, 0.34);

   // Fachada da Gloria
   desenharBlocoTexturizado(-5, -4.6, 3, 7, -9.03, -8.97);
   desenharBlocoTexturizado(-2.9, -2, 3, 7, -9.03, -8.97);
   desenharBlocoTexturizado(-4.6, -2.9, 5.6, 7, -9.03, -8.97);

   // Parede lateral esquerda da Gloria
   desenharBlocoTexturizado(-5.03, -4.97, 3, 7, -12, -9);

   // Parede lateral direita da Gloria
   desenharBlocoTexturizado(-2.03, -1.97, 5, 7, -12, -9);

   // Parede do fundo da Gloria
   desenharBlocoTexturizado(-5, -2, 3, 7, -12.03, -11.97);

   desativarTextura();
}

static void desenharCasaFlorinda(void){
   // Fundo SUPERIOR
   glColor3f (0.95, 0.95, 0.85);
   glPushMatrix();
       glTranslatef(1.500f, 3.000f, -19.000f);
       glScalef(7.000f, 4.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   // FUndo INFERIOR
   glColor3f (0.53, 0.28, 0.28);
   glPushMatrix();
       glTranslatef(1.500f, 0.500f, -19.000f);
       glScalef(7.000f, 1.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   // Lateral SUPERIOR
   glColor3f (0.95, 0.95, 0.85);
   glPushMatrix();
       glTranslatef(-2.000f, 3.000f, -14.000f);
       glScalef(0.060f, 4.000f, 10.000f);
       glutSolidCube(1.0);
       glPopMatrix();

   // Lateral INFERIOR
   glColor3f (0.53, 0.28, 0.28);
   glPushMatrix();
       glTranslatef(-2.000f, 0.500f, -14.000f);
       glScalef(0.060f, 1.000f, 10.000f);
       glutSolidCube(1.0);
       glPopMatrix();

   // Lateral SUPERIOR
   glColor3f (0.95, 0.95, 0.85);
   glPushMatrix();
       glTranslatef(5.000f, 3.000f, -14.000f);
       glScalef(0.060f, 4.000f, 10.000f);
       glutSolidCube(1.0);
       glPopMatrix();

   // Lateral INFERIOR
   glColor3f (0.53, 0.28, 0.28);
   glPushMatrix();
       glTranslatef(5.000f, 0.500f, -14.000f);
       glScalef(0.060f, 1.000f, 10.000f);
       glutSolidCube(1.0);
       glPopMatrix();
}

static void desenharParedeEsquerda(void){
   ativarTextura(texturaReboco);

   glColor3f(1.0, 0.86, 0.34);
   desenharBlocoTexturizado(-5.03, -4.97, 0, 7, -9, 3);

   desativarTextura();
}

static void desenharPortaoEntrada(void){
   ativarTextura(texturaPortao);

   if(texturaPortao != 0)
      glColor3f(1.0, 1.0, 1.0);
   else
      glColor3f(0.45, 0.28, 0.15);

   glBegin(GL_QUADS);

      // Face interna (+X)
      glNormal3f(1.0, 0.0, 0.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
      glVertex3f(-8.97, 0, 7);

      glMultiTexCoord2f(GL_TEXTURE1, 1.0, 0.0);
      glVertex3f(-8.97, 0, 3);

      glMultiTexCoord2f(GL_TEXTURE1, 1.0, 1.0);
      glVertex3f(-8.97, 3, 3);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 1.0);
      glVertex3f(-8.97, 3, 7);

      // Face externa (-X)
      glNormal3f(-1.0, 0.0, 0.0);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 0.0);
      glVertex3f(-9.03, 0, 3);

      glMultiTexCoord2f(GL_TEXTURE1, 1.0, 0.0);
      glVertex3f(-9.03, 0, 7);

      glMultiTexCoord2f(GL_TEXTURE1, 1.0, 1.0);
      glVertex3f(-9.03, 3, 7);

      glMultiTexCoord2f(GL_TEXTURE1, 0.0, 1.0);
      glVertex3f(-9.03, 3, 3);

   glEnd();

   desativarTextura();

   // Acabamento das bordas do portao
   glColor3f(0.45, 0.28, 0.15);

   glBegin(GL_QUADS);

      // Borda superior
      glNormal3f(0.0, 1.0, 0.0);
      glVertex3f(-9.03, 3, 3);
      glVertex3f(-9.03, 3, 7);
      glVertex3f(-8.97, 3, 7);
      glVertex3f(-8.97, 3, 3);

      // Borda inferior
      glNormal3f(0.0, -1.0, 0.0);
      glVertex3f(-9.03, 0, 3);
      glVertex3f(-8.97, 0, 3);
      glVertex3f(-8.97, 0, 7);
      glVertex3f(-9.03, 0, 7);

      // Borda lateral (-Z)
      glNormal3f(0.0, 0.0, -1.0);
      glVertex3f(-8.97, 0, 3);
      glVertex3f(-9.03, 0, 3);
      glVertex3f(-9.03, 3, 3);
      glVertex3f(-8.97, 3, 3);

      // Borda lateral (+Z)
      glNormal3f(0.0, 0.0, 1.0);
      glVertex3f(-9.03, 0, 7);
      glVertex3f(-8.97, 0, 7);
      glVertex3f(-8.97, 3, 7);
      glVertex3f(-9.03, 3, 7);

   glEnd();
}

static void desenharEntrada(void){
   ativarTextura(texturaReboco);

   glColor3f(1.0, 0.86, 0.34);

   // Parede interna da entrada
   desenharBlocoTexturizado(-9, -5, 0, 7, 2.97, 3.03);

   // Parede externa da vila
   desenharBlocoTexturizado(-9, 6, 0, 7, 6.97, 7.03);

   // Parede superior interna da entrada
   desenharBlocoTexturizado(-5.03, -4.97, 3, 7, 3, 7);

   // Parede superior externa da entrada
   desenharBlocoTexturizado(-9.03, -8.97, 3, 7, 3, 7);

   desativarTextura();

   // Portao da entrada
   desenharPortaoEntrada();

   // Teto da entrada
   glColor3f(1.0, 0.86, 0.34);
   desenharBloco(-9, -5, 7, 7.2, 3, 7);
}

static void desenharEscada(void){
   ativarTextura(texturaChao);

   glColor3f(0.59, 0.29, 0.0);

   // 1º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 0.3, -1.25, -0.75);

   // 2º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 0.6, -1.75, -1.25);

   // 3º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 0.9, -2.25, -1.75);

   // 4º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 1.2, -2.75, -2.25);

   // 5º degrau - patamar
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 1.5, -3.75, -2.75);

   // 6º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 1.8, -4.25, -3.75);

   // 7º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 2.1, -4.75, -4.25);

   // 8º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 2.4, -5.25, -4.75);

   // 9º degrau
   desenharBlocoTexturizado(-5.0, -3.5, 0.0, 2.7, -5.75, -5.25);

   glColor3f(0.53, 0.28, 0.28);
   // 10º degrau - patamar superior
   desenharBlocoTexturizado(-5.0, -2.0, 0.0, 3.0, -9.0, -5.75);

   desativarTextura();
}

static void desenharCorrimao(void){
   glColor3f(0.0, 0.0, 0.0);

   //Corrimão da escada
   glPushMatrix();
   glTranslatef(-3.55, 2.45, -3.45);
   glRotatef(28.1, 1.0, 0.0, 0.0);
   glScalef(0.12, 0.12, 5.6);
   glutSolidCube(1.0);
   glPopMatrix();

   //Corrimão frontal de cima
   glPushMatrix();
   glTranslatef(-2.2, 3.75, -7.375);
   glScalef(0.12, 0.12, 3.1);
   glutSolidCube(1.0);
   glPopMatrix();

   //Corrimão lateral de cima
   glPushMatrix();
   glTranslatef(-2.9, 3.75, -5.85);
   glScalef(1.5, 0.12, 0.12);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte 1
   glPushMatrix();
   glTranslatef(-3.55, 0.75, -1.0);
   glScalef(0.10, 0.85, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte 2
   glPushMatrix();
   glTranslatef(-3.55, 1.3, -2.0);
   glScalef(0.10, 0.8, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte 3
   glPushMatrix();
   glTranslatef(-3.55, 1.9, -3.25);
   glScalef(0.10, 0.8, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte 4
   glPushMatrix();
   glTranslatef(-3.55, 2.55, -4.5);
   glScalef(0.10, 0.85, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte do corrimão frontal - esquerdo
   glPushMatrix();
   glTranslatef(-3.55, 3.375, -5.85);
   glScalef(0.10, 0.75, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte do corrimão frontal - direito
   glPushMatrix();
   glTranslatef(-2.2, 3.375, -6.85);
   glScalef(0.10, 0.75, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   glPushMatrix();
   glTranslatef(-2.2, 3.375, -7.85);
   glScalef(0.10, 0.75, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   glPushMatrix();
   glTranslatef(-2.2, 3.375, -8.85);
   glScalef(0.10, 0.75, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte do corrimão lateral
   glPushMatrix();
   glTranslatef(-2.2, 3.375, -5.85);
   glScalef(0.10, 0.75, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();

   // Suporte do corrimão lateral central
   glPushMatrix();
   glTranslatef(-2.85, 3.375, -5.85);
   glScalef(0.10, 0.75, 0.10);
   glutSolidCube(1.0);
   glPopMatrix();
}

static void desenharCasaClotilde(void){
   ativarTextura(texturaReboco);

   //Frente Clotilde
   glColor3f(1.0, 0.86, 0.34);
   // Vao Clotilde: z -7.85..-6.15, y 0..2.6.
   desenharBlocoTexturizado(4.97, 5.03, 0, 5, -9, -7.85);
   desenharBlocoTexturizado(4.97, 5.03, 0, 5, -6.15, -5);
   desenharBlocoTexturizado(4.97, 5.03, 2.6, 5, -7.85, -6.15);

   //Lateral Clotilde
   // Janela Clotilde: vao x=5.40..7.10, y=0.90..2.90.
   desenharBlocoTexturizado(5, 5.40, 0, 5, -5.03, -4.97);
   desenharBlocoTexturizado(7.10, 13, 0, 5, -5.03, -4.97);
   desenharBlocoTexturizado(5.40, 7.10, 0, 0.90, -5.03, -4.97);
   desenharBlocoTexturizado(5.40, 7.10, 2.90, 5, -5.03, -4.97);

   //Lateral Clotilde
   desenharBlocoTexturizado(5, 8, 0, 5, -9.03, -8.97);

   //Lateral
   desenharBlocoTexturizado(7.97, 8.03, 0, 5, -14, -9);

   //Lateral
   desenharBlocoTexturizado(8, 13, 0, 5, -14.03, -13.97);

   //Fundo
   desenharBlocoTexturizado(12.97, 13.03, 0, 5, -14, -5);

   desativarTextura();
}

static void desenharCasaMadruga(void){
   ativarTextura(texturaReboco);

   //Frente Superior Madruga
   glColor3f(0.72, 0.84, 0.91);
   // Vao Madruga: z 1.4..3.1, y 0..2.6.
   // Janela Madruga: vao z=-1.10..0.60, y=0.90..2.90.
   desenharBlocoTexturizado(5.97, 6.03, 1, 5, -2, -1.10);
   desenharBlocoTexturizado(5.97, 6.03, 1, 5, 0.60, 1.4);
   desenharBlocoTexturizado(5.97, 6.03, 2.90, 5, -1.10, 0.60);
   desenharBlocoTexturizado(5.97, 6.03, 1, 5, 3.1, 7);
   desenharBlocoTexturizado(5.97, 6.03, 2.6, 5, 1.4, 3.1);

   //Frente Inferior Madruga
   glColor3f(0.62, 0.64, 0.91);
   desenharBlocoTexturizado(5.97, 6.03, 0, 1, -2, -1.10);
   desenharBlocoTexturizado(5.97, 6.03, 0, 1, 0.60, 1.4);
   desenharBlocoTexturizado(5.97, 6.03, 0, 0.90, -1.10, 0.60);
   desenharBlocoTexturizado(5.97, 6.03, 0, 1, 3.1, 7);

   //Lateral Inferior Madruga
   glColor3f(0.62, 0.64, 0.91);
   desenharBlocoTexturizado(6, 18, 0, 1, -2.03, -1.97);

   //Lateral Superior Madruga
   glColor3f(0.72, 0.84, 0.91);
   desenharBlocoTexturizado(6, 18, 1, 5, -2.03, -1.97);

   //Fundo Superior Madruga
   glColor3f(0.72, 0.84, 0.91);
   desenharBlocoTexturizado(17.97, 18.03, 1, 5, -2, 7);

   //Fundo Inferior Madruga
   glColor3f(0.62, 0.64, 0.91);
   desenharBlocoTexturizado(17.97, 18.03, 0, 1, -2, 7);

   //Lateral Inferior Madruga
   glColor3f(0.62, 0.64, 0.91);
   desenharBlocoTexturizado(6, 18, 0, 1, 6.97, 7.03);

   //Lateral Superior Madruga
   glColor3f(0.72, 0.84, 0.91);
   desenharBlocoTexturizado(6, 18, 1, 5, 6.97, 7.03);

   //Parede Superior Quarto Chiquinha
   glColor3f(0.72, 0.84, 0.91);
   desenharBlocoTexturizado(11.97, 12.03, 1, 5, -2, 1.5);

   //Parede Inferior Quarto Chiquinha
   glColor3f(0.62, 0.64, 0.91);
   desenharBlocoTexturizado(11.97, 12.03, 0, 1, -2, 1.5);

   //Lateral Inferior Quarto Chiquinha
   glColor3f(0.62, 0.64, 0.91);
   desenharBlocoTexturizado(12, 18, 0, 1, 1.47, 1.53);

   //Lateral Superior Quarto Chiquinha
   glColor3f(0.72, 0.84, 0.91);
   desenharBlocoTexturizado(12, 18, 1, 5, 1.47, 1.53);

   desativarTextura();
}

static void desenharTetos(void){
    glColor3f(0.85, 0.85, 0.80);

    // Dona Florinda
    desenharBloco(-2, 5, 5, 5.2, -19, -9);

    // Dona Clotilde
    desenharBloco(5, 13, 5, 5.2, -9, -5);
    desenharBloco(8, 13, 5, 5.2, -14, -9);

    // Seu Madruga
    desenharBloco(6, 18, 5, 5.2, -2, 7);

    // Gloria
    desenharBloco(-5, -2, 7, 7.2, -12, -9);
}

static void desenharParedePassagem(void){
   ativarTextura(texturaReboco);

   glColor3f(1.0, 0.86, 0.34);
   desenharBlocoTexturizado(12.97, 13.03, 0, 5, -5, -2);

   desativarTextura();
}

void desenharCenarioSolido(void){
    desenharChao();
    desenharPisoMadruga();
    desenharPisoFlorinda();
    desenharPisoClotilde();
    desenharParedeFundo();
    desenharParedeEsquerda();
    desenharParedePassagem();

    desenharPorta();
    desenharMolduraPorta();
    desenharMacaneta();

    desenharMolduraJanela();
    desenharJanela();

    desenharEscada();
    desenharCorrimao();

    desenharEntrada();

    desenharCasaFlorinda();
    desenharCasaMadruga();
    desenharCasaClotilde();

    desenharTetos();

    desenharLampadas();
    desenharInterruptores();

    desenharAmarelinha();

    // Objetos externos da Vila
    desenharBarril();
    desenharVasos();
    desenharTanques();
    desenharCaixotes();
    desenharBotijoes();

    // Objetos internos das casas
    desenharMoveisMadruga();
    desenharMoveisFlorinda();
    desenharMoveisClotilde();
    desenharVassoura();
}

