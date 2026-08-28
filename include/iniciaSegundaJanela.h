#ifndef INICIA_SEGUNDA_JANELA_H
#define INICIA_SEGUNDA_JANELA_H

#include "stb_image.h"
#include <iostream>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#define ESC 27

// Dimensões e Posições da Segunda Janela padronizadas em 512x512
inline int window2Width = 512;
inline int window2Height = 512;
inline int window2PosX = 900; 
inline int window2PosY = 50; 

inline int indiceImagemAtual = 0; 
inline int isFullscreen2 = 1;
inline int isFullscreen = 0; 

// IDs das texturas OpenGL geradas para as imagens
inline GLuint texturaInfoID = 0;
inline GLuint texturaHanslandaID = 0;

inline void toggleFullscreen2()
{
    if (isFullscreen2)
    {
        glutReshapeWindow(window2Width, window2Height);
        glutPositionWindow(window2PosX, window2PosY);
        isFullscreen2 = 0;
    }
    else
    {
        window2Width = glutGet(GLUT_WINDOW_WIDTH);
        window2Height = glutGet(GLUT_WINDOW_HEIGHT);
        window2PosX = glutGet(GLUT_WINDOW_X);
        window2PosY = glutGet(GLUT_WINDOW_Y);
        glutFullScreen();
        isFullscreen2 = 1;
    }
}

inline GLuint criarTexturaDaImagem(const char *caminho)
{
    int largura, altura, canais;
    stbi_set_flip_vertically_on_load(true); 
    
    unsigned char *pixels = stbi_load(caminho, &largura, &altura, &canais, 3);
    
    if (!pixels)
    {
        std::cout << "[ERRO] Falha ao carregar arquivo de imagem: " << caminho << std::endl;
        return 0;
    }

    GLuint texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    // Filtros lineares para remover o serrilhado no modo janela
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, largura, altura, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);

    stbi_image_free(pixels);
    std::cout << "[SUCESSO] Imagem convertida em textura OpenGL: " << caminho << " (" << largura << "x" << altura << ")" << std::endl;
    
    return texID;
}

inline void initSecondWindow()
{
    texturaInfoID = criarTexturaDaImagem("assets/imagens/sw_info.png");
    texturaHanslandaID = criarTexturaDaImagem("assets/imagens/sw_hanslanda.png");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Fundo preto para as tarjas (letterbox/pillarbox)
}

// Display baseado no mesmo padrão do debriefing: viewport quadrada proporcional e coordenadas de 0 a 800
inline void displaySecondWindow()
{
    glClear(GL_COLOR_BUFFER_BIT);

    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    int ladoQuadrado = (w < h) ? w : h;
    int margemX = (w - ladoQuadrado) / 2;
    int margemY = (h - ladoQuadrado) / 2;
    
    // Mantém a proporção exata centralizada, criando tarjas pretas automáticas se necessário
    glViewport(margemX, margemY, ladoQuadrado, ladoQuadrado);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 800.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    GLuint texAtual = (indiceImagemAtual == 0) ? texturaInfoID : texturaHanslandaID;

    if (texAtual != 0)
    {
        glBindTexture(GL_TEXTURE_2D, texAtual);
        glColor3f(1.0f, 1.0f, 1.0f);

        // Desenha preenchendo a área exata de 0 a 800 por 0 a 800
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(0.0f, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(800.0f, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(800.0f, 800.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(0.0f, 800.0f);
        glEnd();
    }

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glutSwapBuffers();
}

inline void reshapeSecondWindow(int w, int h)
{
    // O viewport dinâmico já trata o redimensionamento dentro do display SecondWindow
    glViewport(0, 0, w, h);
}

inline void keyboardSecondWindow(unsigned char key, int x, int y)
{
    if (key == ESC) exit(0);
    else if (key == 'f' || key == 'F') toggleFullscreen2();
}

inline void specialKeysSecondWindow(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT || key == GLUT_KEY_RIGHT)
    {
        indiceImagemAtual = 1 - indiceImagemAtual; 
        std::cout << "[JANELA 2] Alternando imagem para o índice: " << indiceImagemAtual << std::endl;
    }
    glutPostRedisplay();
}

#endif // INICIA_SEGUNDA_JANELA_H