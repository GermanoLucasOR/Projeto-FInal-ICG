#include "configuracoes.h"
#include "numeros.h"
#include "splines.h"
#include "geometria.h"

// Desenha um segmento de curva de Bezier com espessura
static void desenharSegmentoBezier(PontoSpline p0, PontoSpline p1, PontoSpline p2, PontoSpline p3, GLfloat raio, int segmentos){
   PontoSpline anterior = p0;

   for(int i = 1; i <= segmentos; i++){
      GLfloat t = (GLfloat)i / segmentos;

      PontoSpline atual = calcularBezier(p0, p1, p2, p3, t);

      desenharCilindroEntrePontos(anterior.x, anterior.y, anterior.z, atual.x, atual.y, atual.z, raio, raio, 8);

      anterior = atual;
   }
}

static void desenharAlgarismo1(void){
   GLfloat raio = 0.045;

   // Traco superior inclinado
   PontoSpline p0 = {0.10, 0.75, 0.0};
   PontoSpline p1 = {0.17, 0.83, 0.0};
   PontoSpline p2 = {0.23, 0.92, 0.0};
   PontoSpline p3 = {0.30, 1.00, 0.0};

   desenharSegmentoBezier(p0, p1, p2, p3, raio, 8);

   // Traco vertical
   PontoSpline p4 = {0.30, 0.67, 0.0};
   PontoSpline p5 = {0.30, 0.33, 0.0};
   PontoSpline p6 = {0.30, 0.00, 0.0};

   desenharSegmentoBezier(p3, p4, p5, p6, raio, 8);

   // Base horizontal
   PontoSpline p7 = {0.05, 0.00, 0.0};
   PontoSpline p8 = {0.22, 0.00, 0.0};
   PontoSpline p9 = {0.38, 0.00, 0.0};
   PontoSpline p10 = {0.55, 0.00, 0.0};

   desenharSegmentoBezier(p7, p8, p9, p10, raio, 8);
}

static void desenharAlgarismo2(void){
   GLfloat raio = 0.045;

   // Curva superior
   PontoSpline p0 = {0.05, 0.75, 0.0};
   PontoSpline p1 = {0.05, 1.10, 0.0};
   PontoSpline p2 = {0.55, 1.10, 0.0};
   PontoSpline p3 = {0.55, 0.75, 0.0};

   desenharSegmentoBezier(p0, p1, p2, p3, raio, 24);

   // Curva descendente
   PontoSpline p4 = {0.55, 0.50, 0.0};
   PontoSpline p5 = {0.05, 0.25, 0.0};
   PontoSpline p6 = {0.05, 0.00, 0.0};

   desenharSegmentoBezier(p3, p4, p5, p6, raio, 24);

   // Base horizontal
   PontoSpline p7 = {0.22, 0.00, 0.0};
   PontoSpline p8 = {0.38, 0.00, 0.0};
   PontoSpline p9 = {0.55, 0.00, 0.0};

   desenharSegmentoBezier(p6, p7, p8, p9, raio, 8);
}

static void desenharAlgarismo4(void){
   GLfloat raio = 0.045;

   // Traco inclinado
   PontoSpline p0 = {0.35, 1.00, 0.0};
   PontoSpline p1 = {0.25, 0.80, 0.0};
   PontoSpline p2 = {0.15, 0.60, 0.0};
   PontoSpline p3 = {0.05, 0.40, 0.0};

   desenharSegmentoBezier(p0, p1, p2, p3, raio, 8);

   // Traco horizontal
   PontoSpline p4 = {0.22, 0.40, 0.0};
   PontoSpline p5 = {0.38, 0.40, 0.0};
   PontoSpline p6 = {0.55, 0.40, 0.0};

   desenharSegmentoBezier(p3, p4, p5, p6, raio, 8);

   // Traco vertical
   PontoSpline p7 = {0.43, 0.75, 0.0};
   PontoSpline p8 = {0.43, 0.50, 0.0};
   PontoSpline p9 = {0.43, 0.25, 0.0};
   PontoSpline p10 = {0.43, 0.00, 0.0};

   desenharSegmentoBezier(p7, p8, p9, p10, raio, 8);
}

static void desenharAlgarismo7(void){
   GLfloat raio = 0.045;

   // Traco horizontal superior
   PontoSpline p0 = {0.05, 1.00, 0.0};
   PontoSpline p1 = {0.22, 1.00, 0.0};
   PontoSpline p2 = {0.38, 1.00, 0.0};
   PontoSpline p3 = {0.55, 1.00, 0.0};

   desenharSegmentoBezier(p0, p1, p2, p3, raio, 8);

   // Traco inclinado
   PontoSpline p4 = {0.40, 0.67, 0.0};
   PontoSpline p5 = {0.25, 0.33, 0.0};
   PontoSpline p6 = {0.10, 0.00, 0.0};

   desenharSegmentoBezier(p3, p4, p5, p6, raio, 8);
}

static void desenharAlgarismo(int algarismo){
   switch(algarismo){
      case 1:
         desenharAlgarismo1();
         break;

      case 2:
         desenharAlgarismo2();
         break;

      case 4:
         desenharAlgarismo4();
         break;

      case 7:
         desenharAlgarismo7();
         break;
   }
}

void desenharNumero(int numero, GLfloat x, GLfloat y, GLfloat z, GLfloat escala, GLfloat rotacao){
   int dezena = numero / 10;
   int unidade = numero % 10;

   glPushMatrix();

   glTranslatef(x, y, z);
   glRotatef(rotacao, 0.0, 1.0, 0.0);
   glScalef(escala, escala, escala);

   // Cor dos numeros
   glColor3f(1.0, 1.0, 1.0);

   // Primeiro algarismo
   desenharAlgarismo(dezena);

   // Segundo algarismo
   glTranslatef(0.70, 0.0, 0.0);
   desenharAlgarismo(unidade);

   glPopMatrix();
}
