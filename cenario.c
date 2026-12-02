#include "cenario.h"
#include "geometria.h"
#include "iluminacao.h"

#include "objetos/barril.h"
#include "objetos/vasos.h"
#include "objetos/tanques.h"
#include "objetos/caixotes.h"
#include "objetos/botijoes.h"

#include "objetos/portas.h"
#include "objetos/janelas.h"

#include "objetos/moveisMadruga.h"
#include "objetos/moveisFlorinda.h"
#include "objetos/moveisClotilde.h"

static void desenharChao(void){
   glColor3f (0.8, 0.8, 0.8);
   glBegin(GL_QUADS);
      glNormal3f(0.0, 1.0, 0.0);
      glVertex3f (-10.0, 0.0, -20.0);
      glVertex3f ( 20.0, 0.0, -20.0);
      glVertex3f ( 20.0, 0.0,  7.0);
      glVertex3f (-10.0, 0.0,  7.0);
   glEnd();
}

static void desenharParedeFundo(void){
   // Piso interno da Gloria, na mesma altura do patamar (y=3).
   glColor3f(0.53f, 0.28f, 0.28f);
   desenharBloco(-5, -2, 2.94f, 3.0f, -12, -9);

   // SUPERIOR
   glColor3f (0.95, 0.95, 0.85);
   // Vao Florinda: x 2.4..4.1, y 0..2.6.
   // Janela Florinda: vao x=-0.80..0.80, y=0.90..2.90.
   desenharBloco(-2, -0.80f, 1, 5, -9.03f, -8.97f);
   desenharBloco(0.80f, 2.4f, 1, 5, -9.03f, -8.97f);
   desenharBloco(-0.80f, 0.80f, 2.90f, 5, -9.03f, -8.97f);
   desenharBloco(4.1f, 5, 1, 5, -9.03f, -8.97f);
   desenharBloco(2.4f, 4.1f, 2.6f, 5, -9.03f, -8.97f);

   // INFERIOR
   glColor3f (0.53, 0.28, 0.28);
   desenharBloco(-5, -0.80f, 0, 1, -9.03f, -8.97f);
   desenharBloco(0.80f, 2.4f, 0, 1, -9.03f, -8.97f);
   desenharBloco(-0.80f, 0.80f, 0, 0.90f, -9.03f, -8.97f);
   desenharBloco(4.1f, 5, 0, 1, -9.03f, -8.97f);

   // PRIMEIRO ANDAR
   glColor3f (1.0, 0.86, 0.34);

   // Fachada da Gloria
   desenharBloco(-5, -4.6f, 3, 7, -9.03f, -8.97f);
   desenharBloco(-2.9f, -2, 3, 7, -9.03f, -8.97f);
   desenharBloco(-4.6f, -2.9f, 5.6f, 7, -9.03f, -8.97f);

   // Parede lateral esquerda da Gloria
   desenharBloco(-5.03f, -4.97f, 3, 7, -12, -9);

   // Parede lateral direita da Gloria
   desenharBloco(-2.03f, -1.97f, 5, 7, -12, -9);

   // Parede do fundo da Gloria
   desenharBloco(-5, -2, 3, 7, -12.03f, -11.97f);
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
   glColor3f (1.0, 0.86, 0.34);
   glPushMatrix();
       glTranslatef(-5.0, 3.5, -3.0);
       glScalef(0.06, 7.0, 12.0);
       glutSolidCube(1.0);
       glPopMatrix();
}

static void desenharEntrada(void){
    glColor3f (1.0, 0.86, 0.34);
    glPushMatrix();
    glTranslatef(-7.0, 3.5, 3.0);
    glScalef(4.0, 7.0, 0.06);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-1.5, 3.5, 7.0);
    glScalef(15.0, 7.0, 0.06);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-5.0, 5.0, 5.0);
    glScalef(0.06, 4.0, 4.0);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-9.0, 5.0, 5.0);
    glScalef(0.06, 4.0, 4.0);
    glutSolidCube(1.0);
    glPopMatrix();

    // Portão da entrada
    glPushMatrix();
    glTranslatef(-9.0, 1.5, 5.0);
    glScalef(0.06, 3.0, 4.0);
    glutSolidCube(1.0);
    glPopMatrix();

    // Teto da entrada
    glPushMatrix();
    glTranslatef(-7.0, 7.1, 5.0);
    glScalef(4.0, 0.2, 4.0);
    glutSolidCube(1.0);
    glPopMatrix();
}

static void desenharEscada(void){
   // 1º degrau
   glPushMatrix();
   glTranslatef(-4.25, 0.15, -1.0);
   glScalef(1.5, 0.3, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 2º degrau
   glPushMatrix();
   glTranslatef(-4.25, 0.30, -1.5);
   glScalef(1.5, 0.6, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 3º degrau
   glPushMatrix();
   glTranslatef(-4.25, 0.45, -2.0);
   glScalef(1.5, 0.9, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 4º degrau
   glPushMatrix();
   glTranslatef(-4.25, 0.60, -2.5);
   glScalef(1.5, 1.2, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

      // 5º degrau - patamar
   glPushMatrix();
   glTranslatef(-4.25, 0.75, -3.25);
   glScalef(1.5, 1.5, 1.0);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 6º degrau
   glPushMatrix();
   glTranslatef(-4.25, 0.90, -4.0);
   glScalef(1.5, 1.8, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 7º degrau
   glPushMatrix();
   glTranslatef(-4.25, 1.05, -4.5);
   glScalef(1.5, 2.1, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 8º degrau
   glPushMatrix();
   glTranslatef(-4.25, 1.20, -5.0);
   glScalef(1.5, 2.4, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 9º degrau
   glPushMatrix();
   glTranslatef(-4.25, 1.35, -5.5);
   glScalef(1.5, 2.7, 0.5);
   glColor3f(0.59, 0.29, 0.0);
   glutSolidCube(1.0);
   glPopMatrix();

   // 10º degrau - patamar superior
   glPushMatrix();
   glTranslatef(-3.5, 1.50, -7.375);
   glScalef(3.0, 3.0, 3.25);
   glColor3f(0.53, 0.28, 0.28);
   glutSolidCube(1.0);
   glPopMatrix();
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
   //Frente Clotilde
   glColor3f (1.0, 0.86, 0.34);
   // Vao Clotilde: z -7.85..-6.15, y 0..2.6.
   desenharBloco(4.97f, 5.03f, 0, 5, -9, -7.85f);
   desenharBloco(4.97f, 5.03f, 0, 5, -6.15f, -5);
   desenharBloco(4.97f, 5.03f, 2.6f, 5, -7.85f, -6.15f);

   //Lateral Clotilde
   // Janela Clotilde: vao x=5.40..7.10, y=0.90..2.90.
   desenharBloco(5, 5.40f, 0, 5, -5.03f, -4.97f);
   desenharBloco(7.10f, 13, 0, 5, -5.03f, -4.97f);
   desenharBloco(5.40f, 7.10f, 0, 0.90f, -5.03f, -4.97f);
   desenharBloco(5.40f, 7.10f, 2.90f, 5, -5.03f, -4.97f);

   //Lateral Clotilde
   glPushMatrix();
       glTranslatef(6.500f, 2.500f, -9.000f);
       glScalef(3.000f, 5.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral
   glPushMatrix();
       glTranslatef(8.000f, 2.500f, -11.500f);
       glScalef(0.060f, 5.000f, 5.000f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral
   glPushMatrix();
       glTranslatef(10.500f, 2.500f, -14.000f);
       glScalef(5.000f, 5.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Fundo
   glPushMatrix();
       glTranslatef(13.000f, 2.500f, -9.500f);
       glScalef(0.060f, 5.000f, 9.000f);
       glutSolidCube(1.0);
       glPopMatrix();
}

static void desenharCasaMadruga(void){
   //Frente Superior Madruga
   glColor3f (0.72, 0.84, 0.91);
   // Vao Madruga: z 1.4..3.1, y 0..2.6.
   // Janela Madruga: vao z=-1.10..0.60, y=0.90..2.90.
   desenharBloco(5.97f, 6.03f, 1, 5, -2, -1.10f);
   desenharBloco(5.97f, 6.03f, 1, 5, 0.60f, 1.4f);
   desenharBloco(5.97f, 6.03f, 2.90f, 5, -1.10f, 0.60f);
   desenharBloco(5.97f, 6.03f, 1, 5, 3.1f, 7);
   desenharBloco(5.97f, 6.03f, 2.6f, 5, 1.4f, 3.1f);

   //Frente Inferior Madruga
   glColor3f (0.62, 0.64, 0.91);
   desenharBloco(5.97f, 6.03f, 0, 1, -2, -1.10f);
   desenharBloco(5.97f, 6.03f, 0, 1, 0.60f, 1.4f);
   desenharBloco(5.97f, 6.03f, 0, 0.90f, -1.10f, 0.60f);
   desenharBloco(5.97f, 6.03f, 0, 1, 3.1f, 7);

   //Lateral Inferior Madruga
   glColor3f (0.62, 0.64, 0.91);
   glPushMatrix();
       glTranslatef(12.000f, 0.500f, -2.000f);
       glScalef(12.000f, 1.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral Superior Madruga
   glColor3f (0.72, 0.84, 0.91);
   glPushMatrix();
       glTranslatef(12.000f, 3.000f, -2.000f);
       glScalef(12.000f, 4.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Fundo Superior Madruga
   glColor3f (0.72, 0.84, 0.91);
   glPushMatrix();
       glTranslatef(18.000f, 3.000f, 2.500f);
       glScalef(0.060f, 4.000f, 9.000f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Fundo Inferior Madruga
   glColor3f (0.62, 0.64, 0.91);
   glPushMatrix();
       glTranslatef(18.000f, 0.500f, 2.500f);
       glScalef(0.060f, 1.000f, 9.000f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral Inferior Madruga
   glColor3f (0.62, 0.64, 0.91);
   glPushMatrix();
       glTranslatef(12.000f, 0.500f, 7.000f);
       glScalef(12.000f, 1.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral Superior Madruga
   glColor3f (0.72, 0.84, 0.91);
   glPushMatrix();
       glTranslatef(12.000f, 3.000f, 7.000f);
       glScalef(12.000f, 4.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Parede Superior Quarto Chiquinha
   glColor3f (0.72, 0.84, 0.91);
   glPushMatrix();
       glTranslatef(12.000f, 3.000f, -0.250f);
       glScalef(0.060f, 4.000f, 3.500f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Parede Inferior Quarto Chiquinha
   glColor3f (0.62, 0.64, 0.91);
   glPushMatrix();
       glTranslatef(12.000f, 0.500f, -0.250f);
       glScalef(0.060f, 1.000f, 3.500f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral Inferior Quarto Chiquinha
   glColor3f (0.62, 0.64, 0.91);
   glPushMatrix();
       glTranslatef(15.000f, 0.500f, 1.500f);
       glScalef(6.000f, 1.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();

   //Lateral Superior Quarto Chiquinha
   glColor3f (0.72, 0.84, 0.91);
   glPushMatrix();
       glTranslatef(15.000f, 3.000f, 1.500f);
       glScalef(6.000f, 4.000f, 0.060f);
       glutSolidCube(1.0);
       glPopMatrix();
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

void desenharCenarioSolido(void){
    desenharChao();
    desenharParedeFundo();
    desenharParedeEsquerda();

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
}

