#ifndef SPLINES_H
#define SPLINES_H

#include <GL/freeglut.h>

typedef struct{
   GLfloat x;
   GLfloat y;
   GLfloat z;
} PontoSpline;

PontoSpline calcularBezier(PontoSpline p0, PontoSpline p1, PontoSpline p2, PontoSpline p3, GLfloat t);

PontoSpline calcularTangenteBezier(PontoSpline p0, PontoSpline p1, PontoSpline p2, PontoSpline p3, GLfloat t);

#endif