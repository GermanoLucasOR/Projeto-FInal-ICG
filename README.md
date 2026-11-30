# Projeto-FInal-ICG

## Como executar o projeto

### 1. Instalação das dependências

No Ubuntu, instale as bibliotecas e ferramentas necessárias:

```bash
sudo apt update
sudo apt install build-essential libgl1-mesa-dev libglu1-mesa-dev freeglut3-dev
```

### 2. Compilação

No terminal, dentro do diretório principal do projeto, execute:

```bash
make
```

### 3. Execução

Após a compilação, execute:

```bash
make run
```

### 4. Limpeza

Para remover o executável e os arquivos gerados durante a compilação, execute:

```bash
make clean
```

**Observação:** o projeto utiliza OpenGL 2.1, GLSL 1.20, GLU e FreeGLUT. O Makefile já contém as configurações necessárias para compilação e execução no ambiente Ubuntu.
