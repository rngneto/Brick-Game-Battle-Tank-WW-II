#ifndef CORPO_HOLOFOTE_H
#define CORPO_HOLOFOTE_H

#include <cmath>
#include <algorithm>
#include "dependencias.h"

// ============================================================================
// CORPO FÍSICO DO HOLOFOTE ("tambor" cortado com lente na frente)
// ============================================================================
inline void desenhaCorpoHolofote(float px, float py, float pz,
                                  float dx, float dy, float dz) {
    float len = std::sqrt(dx*dx + dy*dy + dz*dz);
    if (len < 0.0001f) return;
    dx/=len; dy/=len; dz/=len;

    float upx=0, upy=0, upz=1;
    if (std::fabs(dz) > 0.95f) { upx=1; upy=0; upz=0; }
    float rx = dy*upz - dz*upy, ry = dz*upx - dx*upz, rz = dx*upy - dy*upx;
    float rlen = std::sqrt(rx*rx+ry*ry+rz*rz);
    rx/=rlen; ry/=rlen; rz/=rlen;
    float ux = ry*dz - rz*dy, uy = rz*dx - rx*dz, uz = rx*dy - ry*dx;

    const float raio        = 0.75f;  
    const float comprimento = 1.10f;  
    const int   NSEG        = 20;
    const float PI2 = 2.0f * 3.14159265f;

    float trasX = px, trasY = py, trasZ = pz;
    float frenteX = px + dx*comprimento, frenteY = py + dy*comprimento, frenteZ = pz + dz*comprimento;

    float lx = 0.35f, ly = 0.45f, lz = 0.82f;
    float llen = std::sqrt(lx*lx+ly*ly+lz*lz);
    lx/=llen; ly/=llen; lz/=llen;
    const float SOMBRA_MIN = 0.32f; 

    auto tomColor = [&](float nx, float ny, float nz, float br, float bg, float bb) {
        float d = nx*lx + ny*ly + nz*lz;
        float f = SOMBRA_MIN + (1.0f - SOMBRA_MIN) * std::max(0.0f, d*0.5f + 0.5f);
        glColor3f(br*f, bg*f, bb*f);
    };

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT |
                 GL_COLOR_BUFFER_BIT | GL_POLYGON_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);  
    glDisable(GL_BLEND);      

    // Casco lateral do tambor 
    glBegin(GL_QUAD_STRIP);
    for (int j = 0; j <= NSEG; ++j) {
        float a = j * (PI2/NSEG);
        float ca = std::cos(a), sa = std::sin(a);
        float ox = rx*ca + ux*sa, oy = ry*ca + uy*sa, oz = rz*ca + uz*sa;
        tomColor(ox, oy, oz, 0.30f, 0.30f, 0.33f);
        glVertex3f(trasX + ox*raio,   trasY + oy*raio,   trasZ + oz*raio);
        glVertex3f(frenteX + ox*raio, frenteY + oy*raio, frenteZ + oz*raio);
    }
    glEnd();

    // Tampa de trás 
    tomColor(-dx, -dy, -dz, 0.16f, 0.16f, 0.18f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(trasX, trasY, trasZ);
    for (int j = 0; j <= NSEG; ++j) {
        float a = j * (PI2/NSEG);
        float ca = std::cos(a), sa = std::sin(a);
        float ox = rx*ca + ux*sa, oy = ry*ca + uy*sa, oz = rz*ca + uz*sa;
        glVertex3f(trasX + ox*raio, trasY + oy*raio, trasZ + oz*raio);
    }
    glEnd();

    // Aro da lente
    float raioAro = raio * 1.12f;
    glBegin(GL_QUAD_STRIP);
    for (int j = 0; j <= NSEG; ++j) {
        float a = j * (PI2/NSEG);
        float ca = std::cos(a), sa = std::sin(a);
        float ox = rx*ca + ux*sa, oy = ry*ca + uy*sa, oz = rz*ca + uz*sa;
        tomColor(ox*0.4f + dx*0.6f, oy*0.4f + dy*0.6f, oz*0.4f + dz*0.6f, 0.55f, 0.50f, 0.34f);
        glVertex3f(frenteX + ox*raio,    frenteY + oy*raio,    frenteZ + oz*raio);
        glVertex3f(frenteX + ox*raioAro, frenteY + oy*raioAro, frenteZ + oz*raioAro);
    }
    glEnd();

    // Lente/lâmpada acesa 
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 0.98f, 0.82f, 0.95f);
    glVertex3f(frenteX + dx*0.03f, frenteY + dy*0.03f, frenteZ + dz*0.03f);
    glColor4f(0.90f, 0.85f, 0.50f, 0.55f);
    for (int j = 0; j <= NSEG; ++j) {
        float a = j * (PI2/NSEG);
        float ca = std::cos(a), sa = std::sin(a);
        float ox = rx*ca + ux*sa, oy = ry*ca + uy*sa, oz = rz*ca + uz*sa;
        glVertex3f(frenteX + ox*raio*0.92f, frenteY + oy*raio*0.92f, frenteZ + oz*raio*0.92f);
    }
    glEnd();
    glDisable(GL_BLEND);

    glPopAttrib();
}

#endif // CORPO_HOLOFOTE_H
