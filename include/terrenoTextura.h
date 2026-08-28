#ifndef TERRENO_TEXTURA_H
#define TERRENO_TEXTURA_H

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include "dependencias.h"
#include "terrenoConstantes.h"

inline GLuint idTexturaLamaQueimada = 0;
inline bool texturaTerrenoExteriorCarregada = false;

inline void geraTexturaLamaQueimada() {
    GLubyte pixels[TAMANHO_TEXTURA_LAMA][TAMANHO_TEXTURA_LAMA][3];
    std::srand(SEMENTE_LAMA_INICIAL);

    for (int y = 0; y < TAMANHO_TEXTURA_LAMA; ++y) {
        for (int x = 0; x < TAMANHO_TEXTURA_LAMA; ++x) {
            int r = 26, g = 22, b = 20;

            float mancha = std::sin(x * 0.09f) * std::cos(y * 0.11f);
            int variacaoMancha = (int)(mancha * 8.0f);
            int ruido = (std::rand() % 12) - 6;

            r = std::min(255, std::max(0, r + variacaoMancha + ruido));
            g = std::min(255, std::max(0, g + variacaoMancha + ruido));
            b = std::min(255, std::max(0, b + variacaoMancha / 2 + ruido));

            pixels[y][x][0] = (GLubyte)r;
            pixels[y][x][1] = (GLubyte)g;
            pixels[y][x][2] = (GLubyte)b;
        }
    }

    glGenTextures(1, &idTexturaLamaQueimada);
    glBindTexture(GL_TEXTURE_2D, idTexturaLamaQueimada);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, TAMANHO_TEXTURA_LAMA, TAMANHO_TEXTURA_LAMA, GL_RGB, GL_UNSIGNED_BYTE, pixels);

    texturaTerrenoExteriorCarregada = true;
}

#endif // TERRENO_TEXTURA_H