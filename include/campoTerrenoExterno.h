#ifndef CAMPO_TERRENO_EXTERNO_H
#define CAMPO_TERRENO_EXTERNO_H

#include <cmath>
#include "dependencias.h"
#include "campoConstantes.h"

inline void desenhaEstradaExterna(float x1, float y1, float x2, float y2, float largura) {
    float dx = x2 - x1, dy = y2 - y1;
    float comprimento = std::sqrt(dx * dx + dy * dy);
    if (comprimento < 0.0001f) return;
    float nx = -dy / comprimento * (largura * 0.5f);
    float ny =  dx / comprimento * (largura * 0.5f);

    glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x1 + nx, y1 + ny, 0.01f);
        glVertex3f(x2 + nx, y2 + ny, 0.01f);
        glVertex3f(x2 - nx, y2 - ny, 0.01f);
        glVertex3f(x1 - nx, y1 - ny, 0.01f);
    glEnd();
}

#endif // CAMPO_TERRENO_EXTERNO_H
