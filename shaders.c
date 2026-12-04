#include "shaders.h"
#include "globais.h"

#include <GL/glext.h>
#include <stdio.h>

// Conversao de constantes em strings para o GLSL
#define STRINGIFICAR_AUX(x) #x
#define STRINGIFICAR(x) STRINGIFICAR_AUX(x)

// Identificador do programa de shaders
static GLuint programaSombras = 0;

// Codigo do Vertex Shader
static const char *codigoVertexShader =
    "#version 120\n"

    "uniform mat4 matrizProjecaoSol;\n"
    "uniform mat4 matrizVisaoSol;\n"
    "uniform mat4 inversaVisaoCamera;\n"

    "varying vec3 normal;\n"
    "varying vec3 posicaoFragmentoCamera;\n"
    "varying vec4 corObjeto;\n"
    "varying vec4 coordenadaSombra;\n"
    "varying vec2 coordenadaTextura;\n"

    "void main()\n"
    "{\n"
    "    vec4 posicaoCamera = gl_ModelViewMatrix * gl_Vertex;\n"

    "    posicaoFragmentoCamera = posicaoCamera.xyz;\n"

    "    vec4 posicaoMundo = inversaVisaoCamera * posicaoCamera;\n"

    "    coordenadaSombra = matrizProjecaoSol * matrizVisaoSol * posicaoMundo;\n"

    "    normal = normalize(gl_NormalMatrix * gl_Normal);\n"

    "    corObjeto = gl_Color;\n"

    "    coordenadaTextura = gl_MultiTexCoord1.st;\n"

    "    gl_Position = ftransform();\n"
    "}\n";

// Codigo do Fragment Shader
static const char *codigoFragmentShader =
    "#version 120\n"

    "#define NUM_LAMPADAS " STRINGIFICAR(NUM_LAMPADAS) "\n"
    "#define MAX_REGIOES " STRINGIFICAR(MAX_REGIOES) "\n"

    "uniform sampler2DShadow shadowMap;\n"
    "uniform sampler2D texturaObjeto;\n"
    "uniform bool usarTextura;\n"
    "uniform float emissao;\n"
    "uniform mat4 inversaVisaoCamera;\n"

    // Dados das lampadas
    "uniform vec3 posicoesLampadas[NUM_LAMPADAS];\n"
    "uniform int estadosLampadas[NUM_LAMPADAS];\n"
    "uniform vec3 coresLampadas[NUM_LAMPADAS];\n"
    "uniform float intensidadesLampadas[NUM_LAMPADAS];\n"

    // Regioes iluminadas
    "uniform int numRegioesLampadas[NUM_LAMPADAS];\n"

    "uniform vec3 limitesMin[NUM_LAMPADAS * MAX_REGIOES];\n"
    "uniform vec3 limitesMax[NUM_LAMPADAS * MAX_REGIOES];\n"

    "varying vec3 normal;\n"
    "varying vec3 posicaoFragmentoCamera;\n"
    "varying vec4 corObjeto;\n"
    "varying vec4 coordenadaSombra;\n"
    "varying vec2 coordenadaTextura;\n"

    "float calcularSombra()\n"
    "{\n"
    "    vec3 proj = coordenadaSombra.xyz / coordenadaSombra.w;\n"
    "    proj = proj * 0.5 + 0.5;\n"

    "    if (proj.x < 0.0 || proj.x > 1.0 ||\n"
    "        proj.y < 0.0 || proj.y > 1.0 ||\n"
    "        proj.z < 0.0 || proj.z > 1.0)\n"
    "        return 0.0;\n"

    "    vec3 N = normalize(normal);\n"
    "    vec3 L = normalize(gl_LightSource[0].position.xyz);\n"
    "    float angulo = max(dot(N, L), 0.0);\n"
    "    float bias = max(0.001 * (1.0 - angulo), 0.0002);\n"

    "    float sombra = 0.0;\n"

    "    vec2 tamanhoPixel = vec2(1.0 / 4096.0,\n"
    "                            1.0 / 4096.0);\n"

    "    for (int x = -1; x <= 1; x++)\n"
    "    {\n"
    "        for (int y = -1; y <= 1; y++)\n"
    "        {\n"
    "            vec2 deslocamento =\n"
    "                vec2(float(x), float(y)) * tamanhoPixel * 1.5;\n"

    "            float iluminado = shadow2D(\n"
    "                shadowMap,\n"
    "                vec3(proj.xy + deslocamento, proj.z - bias)\n"
    "            ).r;\n"

    "            sombra += 1.0 - iluminado;\n"
    "        }\n"
    "    }\n"

    "    return sombra / 9.0;\n"
    "}\n"

        "bool dentroRegiao(vec3 p, vec3 minimo, vec3 maximo)\n"
    "{\n"

    "    return p.x >= minimo.x && p.x <= maximo.x &&\n"
    "           p.y >= minimo.y && p.y <= maximo.y &&\n"
    "           p.z >= minimo.z && p.z <= maximo.z;\n"

    "}\n"

        "vec3 calcularLuzesLampadas(vec3 N)\n"
    "{\n"

    // Acumulador de iluminacao
    "    vec3 luzTotal = vec3(0.0);\n"

    // Posicao do fragmento no mundo
    "    vec3 p = (inversaVisaoCamera *\n"
    "              vec4(posicaoFragmentoCamera, 1.0)).xyz;\n"

    // Percorrer todas as lampadas
    "    for (int i = 0; i < NUM_LAMPADAS; i++)\n"
    "    {\n"

    // Ignorar lampadas desligadas
    "        if (estadosLampadas[i] == 0)\n"
    "            continue;\n"

    "        bool dentro = false;\n"

    // Verificar as regioes da lampada
    "        for (int j = 0; j < MAX_REGIOES; j++)\n"
    "        {\n"

    "            if (j >= numRegioesLampadas[i])\n"
    "                break;\n"

    "            int indice = i * MAX_REGIOES + j;\n"

    "            if (dentroRegiao(p,\n"
    "                             limitesMin[indice],\n"
    "                             limitesMax[indice]))\n"
    "            {\n"
    "                dentro = true;\n"
    "                break;\n"
    "            }\n"

    "        }\n"

    // Ignorar fragmentos fora das regioes
    "        if (!dentro)\n"
    "            continue;\n"

    // Direcao da luz
    "        vec3 direcaoLuz = posicoesLampadas[i] -\n"
    "                           posicaoFragmentoCamera;\n"

    // Distancia ate a lampada
    "        float distancia = length(direcaoLuz);\n"

    // Normalizar a direcao
    "        vec3 L = direcaoLuz / max(distancia, 0.0001);\n"

    // Componente difusa
    "        float difusa = max(dot(N, L), 0.0);\n"

    // Atenuacao da luz
    "        float atenuacao = 1.0 /\n"
    "            (1.0 + 0.09 * distancia +\n"
    "                   0.032 * distancia * distancia);\n"

    // Acumular a contribuicao da lampada
    "        luzTotal += coresLampadas[i] *\n"
    "                    difusa *\n"
    "                    atenuacao *\n"
    "                    intensidadesLampadas[i];\n"

    "    }\n"

    "    return luzTotal;\n"

    "}\n"

    "void main()\n"
    "{\n"
    "    vec3 N = normalize(normal);\n"
    "    vec3 L = normalize(gl_LightSource[0].position.xyz);\n"

    "    float difusa = max(dot(N, L), 0.0);\n"
    "    float sombra = calcularSombra();\n"

    "    vec3 ambiente = vec3(0.35, 0.35, 0.33);\n"
    "    vec3 luzSolar = vec3(1.0, 0.95, 0.85);\n"

    "    vec3 iluminacao = ambiente +\n"
    "        (1.0 - sombra) * difusa * luzSolar +\n"
    "        calcularLuzesLampadas(N);\n"

    // Cor base do objeto
    "    vec4 corBase = corObjeto;\n"

    // Aplicar textura quando habilitada
    "    if (usarTextura)\n"
    "    {\n"
    "        corBase *= texture2D(texturaObjeto, coordenadaTextura);\n"
    "    }\n"

    // Aplicar iluminacao e emissao
    "    vec3 corFinal = mix(corBase.rgb * iluminacao,\n"
    "                        corBase.rgb, emissao);\n"

    "    gl_FragColor = vec4(corFinal, corBase.a);\n"
    "}\n";

static GLuint compilarShader(GLenum tipo, const char *codigo){
    GLuint shader = glCreateShader(tipo);

    glShaderSource(shader, 1, &codigo, NULL);
    glCompileShader(shader);

    GLint sucesso;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &sucesso);

    if (!sucesso){
        char mensagem[2048];

        glGetShaderInfoLog(shader, 2048, NULL, mensagem);

        printf("Erro ao compilar shader:\n%s\n", mensagem);

        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

void inicializarShaders(void){
    GLuint vertexShader =
        compilarShader(GL_VERTEX_SHADER, codigoVertexShader);

    GLuint fragmentShader =
        compilarShader(GL_FRAGMENT_SHADER, codigoFragmentShader);

    if (!vertexShader || !fragmentShader){
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return;
    }

    programaSombras = glCreateProgram();

    glAttachShader(programaSombras, vertexShader);
    glAttachShader(programaSombras, fragmentShader);

    glLinkProgram(programaSombras);

    GLint sucesso;

    glGetProgramiv(programaSombras, GL_LINK_STATUS, &sucesso);

    if (sucesso){
        printf("Shaders de sombras criados com sucesso!\n");
    }else{
        char mensagem[2048];

        glGetProgramInfoLog(programaSombras, 2048, NULL, mensagem);

        printf("Erro ao criar programa:\n%s\n", mensagem);

        glDeleteProgram(programaSombras);
        programaSombras = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

// Verificar se o programa de shaders esta disponivel
int shadersDisponiveis(void){
    return programaSombras != 0;
}

void ativarSombras(void){
    glUseProgram(programaSombras);

    // Emissao inicial
    glUniform1f(glGetUniformLocation(programaSombras, "emissao"), 0.0);

    // Matriz de projecao do Sol
    glUniformMatrix4fv(glGetUniformLocation(programaSombras, "matrizProjecaoSol"), 1, GL_FALSE, matrizProjecaoSol);

    // Matriz de visao do Sol
    glUniformMatrix4fv(glGetUniformLocation(programaSombras, "matrizVisaoSol"), 1, GL_FALSE, matrizVisaoSol);

    // Matriz inversa da camera
    glUniformMatrix4fv(glGetUniformLocation(programaSombras, "inversaVisaoCamera"), 1, GL_FALSE, inversaVisaoCamera);

    // Ativa a textura do mapa de sombras
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, shadowMap);

    glUniform1i(glGetUniformLocation(programaSombras, "shadowMap"), 0);

    // Unidade de textura dos objetos
    glUniform1i(glGetUniformLocation(programaSombras, "texturaObjeto"), 1);

    // Texturizacao inicialmente desativada
    glUniform1i(glGetUniformLocation(programaSombras, "usarTextura"), 0);

    // Vetores com os dados das lampadas
    GLfloat posicoes[NUM_LAMPADAS][3];
    GLint estados[NUM_LAMPADAS];
    GLfloat cores[NUM_LAMPADAS][3];
    GLfloat intensidades[NUM_LAMPADAS];

    // Vetores com as regioes iluminadas
    GLint numRegioes[NUM_LAMPADAS];

    GLfloat minimos[NUM_LAMPADAS * MAX_REGIOES][3];
    GLfloat maximos[NUM_LAMPADAS * MAX_REGIOES][3];

    int i, j, k;

    // Percorrer todas as lampadas
    for (i = 0; i < NUM_LAMPADAS; ++i){
        Lampada *l = &lampadas[i];

        GLfloat lx = l->x;
        GLfloat ly = l->y;
        GLfloat lz = l->z;

        // Converter a posicao para o espaco da camera
        posicoes[i][0] = matrizVisaoCamera[0] * lx + matrizVisaoCamera[4] * ly + matrizVisaoCamera[8] * lz + matrizVisaoCamera[12];

        posicoes[i][1] = matrizVisaoCamera[1] * lx + matrizVisaoCamera[5] * ly + matrizVisaoCamera[9] * lz + matrizVisaoCamera[13];

        posicoes[i][2] = matrizVisaoCamera[2] * lx + matrizVisaoCamera[6] * ly + matrizVisaoCamera[10] * lz + matrizVisaoCamera[14];

        // Estado da lampada
        estados[i] = l->ligada;

        // Cor da luz
        cores[i][0] = l->cor[0];
        cores[i][1] = l->cor[1];
        cores[i][2] = l->cor[2];

        // Intensidade da luz
        intensidades[i] = l->intensidade;

        // Quantidade de regioes
        numRegioes[i] = l->numRegioes;

        // Copiar os limites das regioes
        for (j = 0; j < MAX_REGIOES; ++j){
            int indice = i * MAX_REGIOES + j;

            for (k = 0; k < 3; ++k){
                minimos[indice][k] = l->limiteMin[j][k];
                maximos[indice][k] = l->limiteMax[j][k];
            }
        }
    }

    // Enviar as posicoes das lampadas
    glUniform3fv(glGetUniformLocation(programaSombras, "posicoesLampadas[0]"), NUM_LAMPADAS, &posicoes[0][0]);

    // Enviar os estados das lampadas
    glUniform1iv(glGetUniformLocation(programaSombras, "estadosLampadas[0]"), NUM_LAMPADAS, estados);

    // Enviar as cores das lampadas
    glUniform3fv(glGetUniformLocation(programaSombras, "coresLampadas[0]"),  NUM_LAMPADAS, &cores[0][0]);

    // Enviar as intensidades
    glUniform1fv(glGetUniformLocation(programaSombras, "intensidadesLampadas[0]"), NUM_LAMPADAS, intensidades);

    // Enviar as quantidades de regioes
    glUniform1iv(glGetUniformLocation(programaSombras, "numRegioesLampadas[0]"), NUM_LAMPADAS, numRegioes);

    // Enviar os limites minimos
    glUniform3fv(glGetUniformLocation(programaSombras, "limitesMin[0]"), NUM_LAMPADAS * MAX_REGIOES, &minimos[0][0]);

    // Enviar os limites maximos
    glUniform3fv(glGetUniformLocation(programaSombras, "limitesMax[0]"), NUM_LAMPADAS * MAX_REGIOES, &maximos[0][0]);
}

void desativarSombras(void){
    glUseProgram(0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void definirEmissao(GLfloat valor){
    GLint programaAtual;

    glGetIntegerv(GL_CURRENT_PROGRAM, &programaAtual);

    if (programaAtual != 0 &&
        (GLuint)programaAtual == programaSombras)
    {
        GLint local = glGetUniformLocation(
            programaSombras, "emissao"
        );

        glUniform1f(local, valor);
    }
}

void definirUsoTextura(int estado){
    GLint programaAtual;

    glGetIntegerv(GL_CURRENT_PROGRAM, &programaAtual);

    if(programaAtual != 0 && (GLuint)programaAtual == programaSombras){
        GLint local = glGetUniformLocation(programaSombras, "usarTextura");

        glUniform1i(local, estado != 0);
    }
}

