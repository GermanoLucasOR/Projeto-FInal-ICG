#include "configuracoes.h"
#include "texturas.h"
#include "shaders.h"

#include <stdio.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Texturas do cenario
GLuint texturaChao = 0;
GLuint texturaPisoMadruga = 0;
GLuint texturaPisoFlorinda = 0;
GLuint texturaPisoClotilde = 0;
GLuint texturaReboco = 0;
GLuint texturaPortao = 0;

// Texturas dos quadros
GLuint texturaQuadroMadruga1 = 0;
GLuint texturaQuadroMadruga2 = 0;
GLuint texturaQuadroMadruga3 = 0;
GLuint texturaQuadroFlorinda1 = 0;
GLuint texturaQuadroFlorinda2 = 0;
GLuint texturaQuadroFlorinda3 = 0;
GLuint texturaQuadroFlorinda4 = 0;
GLuint texturaQuadroClotilde1 = 0;
GLuint texturaQuadroClotilde2 = 0;
GLuint texturaQuadroClotilde3 = 0;
GLuint texturaTelaMadruga = 0;
GLuint texturaTelaFlorinda = 0;

GLuint carregarTextura(const char *caminho){
    GLuint textura;
    int largura, altura, canais;
    unsigned char *dados;

    // Inverter a imagem verticalmente
    stbi_set_flip_vertically_on_load(1);

    // Carregar a imagem
    dados = stbi_load(caminho, &largura, &altura, &canais, STBI_rgb_alpha);

    // Verificar se a imagem foi carregada
    if(dados == NULL){
        fprintf(stderr, "Erro ao carregar textura: %s\n", caminho);
        return 0;
    }

    // Selecionar a unidade de textura dos objetos
    glActiveTexture(GL_TEXTURE1);

    // Criar a textura
    glGenTextures(1, &textura);
    glBindTexture(GL_TEXTURE_2D, textura);

    // Configurar a repeticao da textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Configurar os filtros da textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Enviar a imagem para a memoria grafica
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, largura, altura, 0, GL_RGBA, GL_UNSIGNED_BYTE, dados);

    // Gerar os mipmaps
    glGenerateMipmapEXT(GL_TEXTURE_2D);

    // Liberar os dados da imagem
    stbi_image_free(dados);

    // Desvincular a textura
    glBindTexture(GL_TEXTURE_2D, 0);

    // Retornar a unidade de textura principal
    glActiveTexture(GL_TEXTURE0);

    //printf("Textura carregada: %s (%dx%d)\n", caminho, largura, altura);

    return textura;
}

void ativarTextura(GLuint textura){
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, textura);
    glActiveTexture(GL_TEXTURE0);

    definirUsoTextura(textura != 0);
}

void desativarTextura(void){
    definirUsoTextura(0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
}

void liberarTextura(GLuint textura){
    if(textura != 0){
        glDeleteTextures(1, &textura);
    }
}

