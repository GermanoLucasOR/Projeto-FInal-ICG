#include "splines.h"

PontoSpline calcularBezier(PontoSpline p0, PontoSpline p1, PontoSpline p2, PontoSpline p3, GLfloat t){
   PontoSpline ponto;

   GLfloat u = 1.0 - t;

   // Polinomios de Bernstein
   GLfloat b0 = u * u * u;
   GLfloat b1 = 3.0 * u * u * t;
   GLfloat b2 = 3.0 * u * t * t;
   GLfloat b3 = t * t * t;

   // Coordenadas do ponto sobre a curva
   ponto.x = b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x;
   ponto.y = b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y;
   ponto.z = b0 * p0.z + b1 * p1.z + b2 * p2.z + b3 * p3.z;

   return ponto;
}

// Calcula o vetor tangente de uma curva de Bezier cubica
PontoSpline calcularTangenteBezier(PontoSpline p0, PontoSpline p1, PontoSpline p2, PontoSpline p3, GLfloat t){
    PontoSpline tangente;

    GLfloat u = 1.0 - t;

    GLfloat b0 = 3.0 * u * u;
    GLfloat b1 = 6.0 * u * t;
    GLfloat b2 = 3.0 * t * t;

    tangente.x = b0 * (p1.x - p0.x) + b1 * (p2.x - p1.x) + b2 * (p3.x - p2.x);

    tangente.y = b0 * (p1.y - p0.y) + b1 * (p2.y - p1.y) + b2 * (p3.y - p2.y);

    tangente.z = b0 * (p1.z - p0.z) + b1 * (p2.z - p1.z) + b2 * (p3.z - p2.z);

    return tangente;
}