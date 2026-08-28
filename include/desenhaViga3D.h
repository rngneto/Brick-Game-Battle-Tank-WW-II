#ifndef GEOMETRIA_VIGA_3D_H
#define GEOMETRIA_VIGA_3D_H

#include <cmath>
#include "dependencias.h"

// Função genérica de VIGA SÓLIDA (caixa real em 3D, com seção
// perpendicular calculada a partir da própria direção da viga) —
// ao contrário de um quad achatado, nunca vira "fio de cabelo" nem
// some dependendo do ângulo de câmera.
inline void desenhaViga3D(float x1, float y1, float z1,
                           float x2, float y2, float z2, float esp) {
    float dx = x2-x1, dy = y2-y1, dz = z2-z1;
    float len = std::sqrt(dx*dx+dy*dy+dz*dz);
    if (len < 0.0001f) return;
    dx/=len; dy/=len; dz/=len;

    float upx=0, upy=0, upz=1;
    if (std::fabs(dz) > 0.95f) { upx=1; upy=0; upz=0; }

    float rx = dy*upz - dz*upy;
    float ry = dz*upx - dx*upz;
    float rz = dx*upy - dy*upx;
    float rlen = std::sqrt(rx*rx+ry*ry+rz*rz);
    rx/=rlen; ry/=rlen; rz/=rlen;

    float ux = ry*dz - rz*dy;
    float uy = rz*dx - rx*dz;
    float uz = rx*dy - ry*dx;

    rx*=esp; ry*=esp; rz*=esp;
    ux*=esp; uy*=esp; uz*=esp;

    float a1[3]={x1+rx+ux, y1+ry+uy, z1+rz+uz}, a2[3]={x1+rx-ux, y1+ry-uy, z1+rz-uz};
    float a3[3]={x1-rx-ux, y1-ry-uy, z1-rz-uz}, a4[3]={x1-rx+ux, y1-ry+uy, z1-rz+uz};
    float b1[3]={x2+rx+ux, y2+ry+uy, z2+rz+uz}, b2[3]={x2+rx-ux, y2+ry-uy, z2+rz-uz};
    float b3[3]={x2-rx-ux, y2-ry-uy, z2-rz-uz}, b4[3]={x2-rx+ux, y2-ry+uy, z2-rz+uz};

    glBegin(GL_QUADS);
        glVertex3fv(a1); glVertex3fv(a2); glVertex3fv(b2); glVertex3fv(b1);
        glVertex3fv(a2); glVertex3fv(a3); glVertex3fv(b3); glVertex3fv(b2);
        glVertex3fv(a3); glVertex3fv(a4); glVertex3fv(b4); glVertex3fv(b3);
        glVertex3fv(a4); glVertex3fv(a1); glVertex3fv(b1); glVertex3fv(b4);
    glEnd();
}

#endif // GEOMETRIA_VIGA_3D_H
