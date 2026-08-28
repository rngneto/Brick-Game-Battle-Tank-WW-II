#ifndef MAPA_H
#define MAPA_H

#include <cstdlib>
#include <cmath>
#include <algorithm>
#include "dependencias.h"

inline GLuint idTexturaMesaVerde = 0;
inline GLuint idTexturaPapelMapa = 0;
inline bool texturasMesaCarregadas = false;

// -----------------------------------------------------------------------------
// 1. GERADOR PROCEDURAL DO TECIDO VERDE-OLIVA CONTINUO
// -----------------------------------------------------------------------------
inline void geraTexturaMesaVerdeOliva() {
    const int TEX_SIZE = 256;
    GLubyte pixels[TEX_SIZE][TEX_SIZE][3];

    std::srand(1944);

    for (int y = 0; y < TEX_SIZE; ++y) {
        for (int x = 0; x < TEX_SIZE; ++x) {
            int r = 46, g = 71, b = 46;

            int ruído = (std::rand() % 9) - 4;
            r = std::min(255, std::max(0, r + ruído));
            g = std::min(255, std::max(0, g + ruído));
            b = std::min(255, std::max(0, b + ruído));

            pixels[y][x][0] = (GLubyte)r;
            pixels[y][x][1] = (GLubyte)g;
            pixels[y][x][2] = (GLubyte)b;
        }
    }

    glGenTextures(1, &idTexturaMesaVerde);
    glBindTexture(GL_TEXTURE_2D, idTexturaMesaVerde);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, TEX_SIZE, TEX_SIZE, GL_RGB, GL_UNSIGNED_BYTE, pixels);
}

// -----------------------------------------------------------------------------
// 2. TEXTURA DO PAPEL TÁTICO
// -----------------------------------------------------------------------------
inline void geraTexturaPapelTatico() {
    const int TEX_SIZE = 256;
    GLubyte pixels[TEX_SIZE][TEX_SIZE][3];

    std::srand(101);

    for (int y = 0; y < TEX_SIZE; ++y) {
        for (int x = 0; x < TEX_SIZE; ++x) {
            int r = 215, g = 195, b = 150;

            if (x % 32 == 0 || y % 32 == 0) {
                r -= 35; g -= 25; b -= 15;
            }

            int ruido = (std::rand() % 10) - 5;
            pixels[y][x][0] = (GLubyte)std::min(255, std::max(0, r + ruido));
            pixels[y][x][1] = (GLubyte)std::min(255, std::max(0, g + ruido));
            pixels[y][x][2] = (GLubyte)std::min(255, std::max(0, b + ruido));
        }
    }

    glGenTextures(1, &idTexturaPapelMapa);
    glBindTexture(GL_TEXTURE_2D, idTexturaPapelMapa);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, TEX_SIZE, TEX_SIZE, GL_RGB, GL_UNSIGNED_BYTE, pixels);

    texturasMesaCarregadas = true;
}

// -----------------------------------------------------------------------------
// RENDERIZAÇÃO DA BASE DA MESA MILITAR (EXPANDIDA EM 40% - 16:9)
// -----------------------------------------------------------------------------
inline void desenhaMesaMilitarVerde() {
    if (!texturasMesaCarregadas) {
        geraTexturaMesaVerdeOliva();
        geraTexturaPapelTatico();
    }

    // PROPORÇÃO 16:9 EXPANDIDA (+40%)
    float tamanhoX = 86.8f;
    float tamanhoY = 48.8f;
    float alturaZ  = -0.05f;

    // FELTRO VERDE MILITAR LISO
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, idTexturaMesaVerde);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-tamanhoX, -tamanhoY, alturaZ);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( tamanhoX, -tamanhoY, alturaZ);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( tamanhoX,  tamanhoY, alturaZ);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-tamanhoX,  tamanhoY, alturaZ);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

#endif // MAPA_H