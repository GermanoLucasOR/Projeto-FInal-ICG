#include "configuracoes.h"
#include "cenario.h"
#include "camera.h"
#include "fisica.h"
#include "controles.h"
#include "iluminacao.h"
#include "sombras.h"
#include "shaders.h"
#include "texturas.h"

#include "objetos/portas.h"
#include "objetos/janelas.h"
#include "objetos/vassoura.h"

#include <GL/freeglut.h>
#include <stdlib.h>
#include <stdio.h>

static void display(void){
    // PRIMEIRA RENDERIZAÇÃO
    // Gera o mapa de sombras
    renderizarMapaSombras();

    // SEGUNDA RENDERIZAÇÃO
    // Perspectiva do jogador
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    aplicarCamera();

    posicionarSol();

    if (shadersDisponiveis()){
        ativarSombras();

        desenharCenarioSolido();

        desativarSombras();
    }else{
        desenharCenarioSolido();
    }

    desenharVidros();

    glutSwapBuffers();
}

static void atualizar(int valor){
    (void)valor;

    atualizarFisica();
    atualizarPortas();
    atualizarJanelas();
    atualizarVassoura();

    glutPostRedisplay();

    // Agenda a proxima atualizacao em 16 ms
    glutTimerFunc(16, atualizar, 0);
}

static void init(void){
   glClearColor(0.53, 0.81, 0.92, 1.0);
   glEnable(GL_DEPTH_TEST);

   configurarIluminacao();
   inicializarSombras();
   inicializarShaders();

   // Carregamento das texturas
   texturaChao = carregarTextura("texturas/chao/concreto.jpeg");
   texturaPisoMadruga = carregarTextura("texturas/chao/pisoMadruga.jpeg");
   texturaPisoFlorinda = carregarTextura("texturas/chao/pisoFlorinda.jpeg");
   texturaPisoClotilde = carregarTextura("texturas/chao/pisoClotilde.jpeg");
   texturaReboco = carregarTextura("texturas/paredes/reboco.jpeg");
   texturaPortao = carregarTextura("texturas/portas/portao.jpeg");
   texturaQuadroMadruga1 = carregarTextura("texturas/quadros/SeuMadruga.jpeg");
   texturaQuadroMadruga2 = carregarTextura("texturas/quadros/caveira.jpg");
   texturaQuadroMadruga3 = carregarTextura("texturas/quadros/Chiquinha.jpg");
   texturaQuadroFlorinda1 = carregarTextura("texturas/quadros/DonaFlorinda.jpeg");
   texturaQuadroFlorinda2 = carregarTextura("texturas/quadros/Quico.jpeg");
   texturaQuadroFlorinda3 = carregarTextura("texturas/quadros/paisagem1.jpeg");
   texturaQuadroFlorinda4 = carregarTextura("texturas/quadros/Federico.jpeg");
   texturaQuadroClotilde1 = carregarTextura("texturas/quadros/paisagem2.jpeg");
   texturaQuadroClotilde2 = carregarTextura("texturas/quadros/DonaClotilde.jpg");
   texturaQuadroClotilde3 = carregarTextura("texturas/quadros/SeuMadruga.jpeg");
   texturaTelaMadruga = carregarTextura("texturas/objetos/Chapolin.jpeg");
   texturaTelaFlorinda = carregarTextura("texturas/objetos/Hector.jpg");
}

int main(int argc, char** argv){
   glutInit(&argc, argv);
   glutInitContextVersion(2, 1);
   glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
   glutInitWindowSize (800, 600); 
   glutInitWindowPosition (100, 100);
   glutCreateWindow ("Vila");

   printf("Versao OpenGL: %s\n", glGetString(GL_VERSION));

   printf("Versao GLSL: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

   if (!glutExtensionSupported("GL_EXT_framebuffer_object")){
    printf("Extensao de framebuffer nao suportada!\n");
    exit(EXIT_FAILURE);
   }   
   else{
    printf("Extensao de framebuffer suportada!\n");
   }

   init ();
   glutDisplayFunc(display); 
   glutReshapeFunc(reshape);
   glutTimerFunc(16, atualizar, 0);
   glutMouseFunc(mouseBotao);
   glutMotionFunc(movimentoMouse);
   glutKeyboardFunc(teclado);
   glutMainLoop();
   return 0; 
}