#ifndef CONTROLES_H
#define CONTROLES_H

// Controle pelo teclado
void teclado(unsigned char tecla, int x, int y);

// Controle pelo mouse
void mouseBotao(int botao, int estado, int x, int y);
void movimentoMouse(int x, int y);

#endif