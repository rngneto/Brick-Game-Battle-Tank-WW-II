#ifndef TORRE_HOLOFOTE_H
#define TORRE_HOLOFOTE_H

#include "dependencias.h"
#include "desenhaViga3D.h"

inline void desenhaTorreBasica(float tx, float ty, float tz) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);

    float w = 3.2f;             
    float zPiso   = tz - 6.0f;  
    float zGuarda = zPiso + 1.6f; 
    float zTopo   = zPiso + 3.2f; 

    // 1. Piso da plataforma
    float pisoEsp = 0.30f;
    glBindTexture(GL_TEXTURE_2D, id_texturas[5]);
    glColor3f(0.24f, 0.19f, 0.15f);
    glBegin(GL_QUADS);
        // Topo (+Z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0,0); glVertex3f(tx-w, ty-w, zPiso);
        glTexCoord2f(1,0); glVertex3f(tx+w, ty-w, zPiso);
        glTexCoord2f(1,1); glVertex3f(tx+w, ty+w, zPiso);
        glTexCoord2f(0,1); glVertex3f(tx-w, ty+w, zPiso);
        
        // Frente (-Y)
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(0,0); glVertex3f(tx-w, ty-w, zPiso-pisoEsp); glTexCoord2f(1,0); glVertex3f(tx+w, ty-w, zPiso-pisoEsp);
        glTexCoord2f(1,1); glVertex3f(tx+w, ty-w, zPiso);          glTexCoord2f(0,1); glVertex3f(tx-w, ty-w, zPiso);
        
        // Trás (+Y)
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0,0); glVertex3f(tx+w, ty+w, zPiso-pisoEsp); glTexCoord2f(1,0); glVertex3f(tx-w, ty+w, zPiso-pisoEsp);
        glTexCoord2f(1,1); glVertex3f(tx-w, ty+w, zPiso);          glTexCoord2f(0,1); glVertex3f(tx+w, ty+w, zPiso);
        
        // Esquerda (-X)
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0,0); glVertex3f(tx-w, ty+w, zPiso-pisoEsp); glTexCoord2f(1,0); glVertex3f(tx-w, ty-w, zPiso-pisoEsp);
        glTexCoord2f(1,1); glVertex3f(tx-w, ty-w, zPiso);          glTexCoord2f(0,1); glVertex3f(tx-w, ty+w, zPiso);
        
        // Direita (+X)
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0,0); glVertex3f(tx+w, ty-w, zPiso-pisoEsp); glTexCoord2f(1,0); glVertex3f(tx+w, ty+w, zPiso-pisoEsp);
        glTexCoord2f(1,1); glVertex3f(tx+w, ty+w, zPiso);          glTexCoord2f(0,1); glVertex3f(tx+w, ty-w, zPiso);
    glEnd();

    // 2. Postes de canto
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.16f, 0.13f, 0.10f);
    float postT = 0.16f;
    float cornerDist = w - postT; 

    float cantos[4][2] = { { -1,-1 }, { 1,-1 }, { -1, 1 }, { 1, 1 } };
    for (int c = 0; c < 4; ++c) {
        float px = tx + cantos[c][0]*cornerDist;
        float py = ty + cantos[c][1]*cornerDist;
        desenhaViga3D(px, py, zPiso, px, py, zTopo, postT);
    }

    // Corrimão
    glColor3f(0.18f, 0.14f, 0.11f);
    float railT = 0.06f;
    float alturasCorrimao[2] = { zPiso + 0.35f, zGuarda };
    float facePostes[4][4] = {
        { -1,-1,  1,-1 },
        { -1, 1,  1, 1 },
        { -1,-1, -1, 1 },
        {  1,-1,  1, 1 },
    };
    for (int f = 0; f < 4; ++f) {
        float ax = tx + facePostes[f][0]*cornerDist, ay = ty + facePostes[f][1]*cornerDist;
        float bx = tx + facePostes[f][2]*cornerDist, by = ty + facePostes[f][3]*cornerDist;
        for (int r = 0; r < 2; ++r) {
            desenhaViga3D(ax, ay, alturasCorrimao[r], bx, by, alturasCorrimao[r], railT);
        }
    }

    // 3. Pernas em TRIPÉ
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[5]);
    glColor3f(0.14f, 0.11f, 0.09f);
    float pw = 0.35f;
    float distTopo = cornerDist;     
    float distBase = w + 3.2f;       

    auto perna = [&](float bx0, float by0, float tx0, float ty0) {
        glBegin(GL_QUADS);
            glNormal3f(0.0f, -1.0f, 0.0f);
            glTexCoord2f(0,0); glVertex3f(bx0-pw, by0-pw, 0);
            glTexCoord2f(1,0); glVertex3f(bx0+pw, by0-pw, 0);
            glTexCoord2f(1,1); glVertex3f(tx0+pw, ty0-pw, zPiso);
            glTexCoord2f(0,1); glVertex3f(tx0-pw, ty0-pw, zPiso);

            glNormal3f(0.0f, 1.0f, 0.0f);
            glTexCoord2f(0,0); glVertex3f(bx0-pw, by0+pw, 0);
            glTexCoord2f(1,0); glVertex3f(bx0+pw, by0+pw, 0);
            glTexCoord2f(1,1); glVertex3f(tx0+pw, ty0+pw, zPiso);
            glTexCoord2f(0,1); glVertex3f(tx0-pw, ty0+pw, zPiso);

            glNormal3f(-1.0f, 0.0f, 0.0f);
            glTexCoord2f(0,0); glVertex3f(bx0-pw, by0-pw, 0);
            glTexCoord2f(1,0); glVertex3f(bx0-pw, by0+pw, 0);
            glTexCoord2f(1,1); glVertex3f(tx0-pw, ty0+pw, zPiso);
            glTexCoord2f(0,1); glVertex3f(tx0-pw, ty0-pw, zPiso);

            glNormal3f(1.0f, 0.0f, 0.0f);
            glTexCoord2f(0,0); glVertex3f(bx0+pw, by0-pw, 0);
            glTexCoord2f(1,0); glVertex3f(bx0+pw, by0+pw, 0);
            glTexCoord2f(1,1); glVertex3f(tx0+pw, ty0+pw, zPiso);
            glTexCoord2f(0,1); glVertex3f(tx0+pw, ty0-pw, zPiso);
        glEnd();
    };
    perna(tx-distBase, ty-distBase, tx-distTopo, ty-distTopo);
    perna(tx+distBase, ty-distBase, tx+distTopo, ty-distTopo);
    perna(tx-distBase, ty+distBase, tx-distTopo, ty+distTopo);
    perna(tx+distBase, ty+distBase, tx+distTopo, ty+distTopo);

    // 4. Treliça
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.10f, 0.08f, 0.07f);
    float vw = 0.09f;
    for (int f = 0; f < 4; ++f) {
        float ax0 = tx + facePostes[f][0]*distBase, ay0 = ty + facePostes[f][1]*distBase;   
        float ax1 = tx + facePostes[f][0]*distTopo, ay1 = ty + facePostes[f][1]*distTopo;   
        float bx0 = tx + facePostes[f][2]*distBase, by0 = ty + facePostes[f][3]*distBase;   
        float bx1 = tx + facePostes[f][2]*distTopo, by1 = ty + facePostes[f][3]*distTopo;   
        desenhaViga3D(ax0, ay0, 0.0f, bx1, by1, zPiso, vw); 
        desenhaViga3D(bx0, by0, 0.0f, ax1, ay1, zPiso, vw); 
    }

    // 5. Escoras
    float rw = w + 0.8f; 
    for (int c = 0; c < 4; ++c) {
        float px = tx + cantos[c][0]*cornerDist, py = ty + cantos[c][1]*cornerDist;
        float ex = tx + cantos[c][0]*rw, ey = ty + cantos[c][1]*rw;
        desenhaViga3D(px, py, zTopo - 0.5f, ex, ey, zTopo, 0.07f);
    }

    // 6. Escada
    glColor3f(0.13f, 0.10f, 0.08f);
    {
        float lx1 = tx - 0.55f, lx2 = tx + 0.55f;
        float ly = ty - distBase * 0.55f;
        desenhaViga3D(lx1, ly, 0.0f, lx1, ly, zPiso, 0.06f);
        desenhaViga3D(lx2, ly, 0.0f, lx2, ly, zPiso, 0.06f);
        int nDegraus = 10;
        for (int d = 1; d < nDegraus; ++d) {
            float z = zPiso * ((float)d / nDegraus);
            desenhaViga3D(lx1, ly, z, lx2, ly, z, 0.06f);
        }
    }
    glEnable(GL_TEXTURE_2D);

    // 7. Telhado
    glBindTexture(GL_TEXTURE_2D, id_texturas[17]); 
    glColor3f(0.15f, 0.12f, 0.12f);
    float roofZ = zTopo + 3.5f;
    glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, -0.707f, 0.707f);
        glTexCoord2f(0,0); glVertex3f(tx-rw, ty-rw, zTopo);
        glTexCoord2f(1,0); glVertex3f(tx+rw, ty-rw, zTopo);
        glTexCoord2f(0.5,1); glVertex3f(tx, ty, roofZ);
        
        glNormal3f(0.0f, 0.707f, 0.707f);
        glTexCoord2f(0,0); glVertex3f(tx+rw, ty+rw, zTopo);
        glTexCoord2f(1,0); glVertex3f(tx-rw, ty+rw, zTopo);
        glTexCoord2f(0.5,1); glVertex3f(tx, ty, roofZ);
        
        glNormal3f(-0.707f, 0.0f, 0.707f);
        glTexCoord2f(0,0); glVertex3f(tx-rw, ty+rw, zTopo);
        glTexCoord2f(1,0); glVertex3f(tx-rw, ty-rw, zTopo);
        glTexCoord2f(0.5,1); glVertex3f(tx, ty, roofZ);
        
        glNormal3f(0.707f, 0.0f, 0.707f);
        glTexCoord2f(0,0); glVertex3f(tx+rw, ty-rw, zTopo);
        glTexCoord2f(1,0); glVertex3f(tx+rw, ty+rw, zTopo);
        glTexCoord2f(0.5,1); glVertex3f(tx, ty, roofZ);
    glEnd();

    glPopAttrib();
}

#endif // TORRE_HOLOFOTE_H