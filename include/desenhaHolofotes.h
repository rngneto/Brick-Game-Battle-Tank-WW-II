#ifndef DESENHA_HOLOFOTES_H
#define DESENHA_HOLOFOTES_H

#include <cmath>
#include "dependencias.h"
#include "campoConstantes.h"
#include "tanqueJogador.h"
#include "prediosBunker.h"
#include "oclusaoPredios.h"
#include "desenhaViga3D.h"
#include "desenhaCorpoHolofote.h"
#include "desenhaTorreHofolote.h"

static int vidaTanqueAnterior = 5; 
static float tempoFimPerseguicao[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

inline void configura4Holofotes() {
    GLfloat ambiente[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat difusa[]   = { 0.80f, 0.85f, 0.75f, 1.0f };

    for (int i = GL_LIGHT3; i <= GL_LIGHT6; ++i) {
        glEnable(i);
        glLightfv(i, GL_AMBIENT, ambiente);
        glLightfv(i, GL_DIFFUSE, difusa);
        glLightf(i, GL_SPOT_CUTOFF, 32.0f);
        glLightf(i, GL_SPOT_EXPONENT, 25.0f);
        glLightf(i, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(i, GL_LINEAR_ATTENUATION, 0.012f);
        glLightf(i, GL_QUADRATIC_ATTENUATION, 0.001f);
    }
}

inline void atualiza4Holofotes() {
    float t = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    extern Tanque tanque;

    float px = CAMPO_MEIA_LARGURA_X + 21.0f;
    float py = CAMPO_MEIA_PROFUNDIDADE_Y + 21.0f;
    float pz = 22.0f;

    float posicoes[4][3] = {
        { 0.0f,  py, pz },  // T1: Norte
        { 0.0f, -py, pz },  // T2: Sul
        {  px, 0.0f, pz },  // T3: Leste
        { -px, 0.0f, pz }   // T4: Oeste
    };

    if (tanque.vidaRestante < vidaTanqueAnterior) {
        vidaTanqueAnterior = tanque.vidaRestante;
        float minDist = 999999.0f;
        int torreMaisProxima = 0;
        for (int i = 0; i < 4; ++i) {
            float dx = posicoes[i][0] - tanque.x;
            float dy = posicoes[i][1] - tanque.y;
            float dist = dx*dx + dy*dy;
            if (dist < minDist) { minDist = dist; torreMaisProxima = i; }
        }
        tempoFimPerseguicao[torreMaisProxima] = t + 8.0f; 
    } else if (tanque.vidaRestante > vidaTanqueAnterior) {
        vidaTanqueAnterior = tanque.vidaRestante;
    }

    const float ALCANCE_MAXIMO = 55.0f;       
    const float COS_CONE_DETECCAO = 0.82f;    

    for (int i = 0; i < 4; ++i) {
        float speed = 0.6f + (i * 0.15f);

        const float PATIO_X_ALCANCE = 78.0f;
        const float PATIO_Y_SUPERIOR = 40.0f; 
        const float PATIO_Y_INFERIOR = -20.0f;
        const float PATIO_Y_ALCANCE = 35.0f;
        const float PATIO_X_LESTE = 35.0f;
        const float PATIO_X_OESTE = -35.0f;

        float alvoX, alvoY;
        if (i < 2) { 
            alvoX = std::sin(t * speed) * PATIO_X_ALCANCE;
            alvoY = (i == 0) ? PATIO_Y_SUPERIOR : PATIO_Y_INFERIOR;
        } else { 
            alvoX = (i == 2) ? PATIO_X_OESTE : PATIO_X_LESTE;
            alvoY = std::sin(t * speed) * PATIO_Y_ALCANCE;
        }

        float dirPatrulha[3] = { alvoX - posicoes[i][0], alvoY - posicoes[i][1], 0.0f - posicoes[i][2] };
        float magP = std::sqrt(dirPatrulha[0]*dirPatrulha[0] + dirPatrulha[1]*dirPatrulha[1] + dirPatrulha[2]*dirPatrulha[2]);
        dirPatrulha[0] /= magP; dirPatrulha[1] /= magP; dirPatrulha[2] /= magP;

        float dirTanque[3] = { tanque.x - posicoes[i][0], tanque.y - posicoes[i][1], 0.0f - posicoes[i][2] };
        float distTanque = std::sqrt(dirTanque[0]*dirTanque[0] + dirTanque[1]*dirTanque[1] + dirTanque[2]*dirTanque[2]);
        float dirTanqueN[3] = { dirTanque[0]/distTanque, dirTanque[1]/distTanque, dirTanque[2]/distTanque };

        bool estaPerseguindo = (t < tempoFimPerseguicao[i]);

        if (!estaPerseguindo) {
            float dot = dirPatrulha[0]*dirTanqueN[0] + dirPatrulha[1]*dirTanqueN[1] + dirPatrulha[2]*dirTanqueN[2];
            float tBloqueioDeteccao;
            bool temPredioNoMeio = linhaBloqueadaPorPredio(posicoes[i][0], posicoes[i][1], tanque.x, tanque.y, tBloqueioDeteccao);

            if (dot > COS_CONE_DETECCAO && distTanque < ALCANCE_MAXIMO && !temPredioNoMeio) {
                estaPerseguindo = true;
                tempoFimPerseguicao[i] = t + 3.0f;
            }
        }

        float dir[3];
        if (estaPerseguindo) {
            dir[0] = dirTanqueN[0]; dir[1] = dirTanqueN[1]; dir[2] = dirTanqueN[2];
            if (distTanque < ALCANCE_MAXIMO) tempoFimPerseguicao[i] = t + 3.0f;
        } else {
            dir[0] = dirPatrulha[0]; dir[1] = dirPatrulha[1]; dir[2] = dirPatrulha[2];
        }

        // Configuração de direção do foco
        glLightfv(GL_LIGHT3 + i, GL_SPOT_DIRECTION, dir);
        desenhaTorreBasica(posicoes[i][0], posicoes[i][1], posicoes[i][2]);

        // Posição de ancoragem física da torre
        float dirBaseX = -posicoes[i][0];
        float dirBaseY = -posicoes[i][1];
        float lenBase = std::sqrt(dirBaseX*dirBaseX + dirBaseY*dirBaseY);
        if (lenBase > 0.0001f) { dirBaseX /= lenBase; dirBaseY /= lenBase; }

        const float W_CABINE = 3.2f; 
        float montX = posicoes[i][0] + dirBaseX * W_CABINE;
        float montY = posicoes[i][1] + dirBaseY * W_CABINE;
        float zPiso = posicoes[i][2] - 6.0f;
        float montZ = posicoes[i][2] - 3.4f;

        desenhaViga3D(montX, montY, zPiso, montX, montY, montZ, 0.15f);
        desenhaCorpoHolofote(montX, montY, montZ, dir[0], dir[1], dir[2]);

        const float PROFUNDIDADE_HOLOFOTE = 1.1f;
        float origX = montX + dir[0]*PROFUNDIDADE_HOLOFOTE;
        float origY = montY + dir[1]*PROFUNDIDADE_HOLOFOTE;
        float origZ = montZ + dir[2]*PROFUNDIDADE_HOLOFOTE;

        GLfloat lightPosLente[] = { origX, origY, origZ, 1.0f };
        glLightfv(GL_LIGHT3 + i, GL_POSITION, lightPosLente);

        float tLen = -origZ / dir[2]; 
        float gx = origX + dir[0] * tLen;
        float gy = origY + dir[1] * tLen;

        bool feixeBloqueado = false;
        float tBloqueioVisual;
        if (linhaBloqueadaPorPredio(origX, origY, gx, gy, tBloqueioVisual)) {
            float gxOriginal = gx, gyOriginal = gy;
            gx = origX + (gxOriginal - origX) * tBloqueioVisual;
            gy = origY + (gyOriginal - origY) * tBloqueioVisual;
            feixeBloqueado = true;
        }

        // Renderização dos feixes visuais com proteção de profundidade
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL); 
        glDepthMask(GL_FALSE);  

        float PI_F = 3.14159265f;
        float raioChao = feixeBloqueado ? 1.3f : 9.5f;

        // Mancha de luz no solo
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.85f, 0.90f, 0.60f, 0.22f); 
        glVertex3f(gx, gy, 0.05f);
        glColor4f(0.85f, 0.90f, 0.60f, 0.0f);  
        for (int j = 0; j <= 24; ++j) {
            float a = j * (2.0f * PI_F / 24.0f);
            glVertex3f(gx + std::cos(a)*raioChao, gy + std::sin(a)*raioChao, 0.05f);
        }
        glEnd();

        // Feixe cônico translúcido
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.85f, 0.90f, 0.60f, 0.18f); 
        glVertex3f(origX, origY, origZ); 
        glColor4f(0.85f, 0.90f, 0.60f, 0.01f); 
        for (int j = 0; j <= 24; ++j) {
            float a = j * (2.0f * PI_F / 24.0f);
            glVertex3f(gx + std::cos(a)*raioChao, gy + std::sin(a)*raioChao, 0.05f);
        }
        glEnd();

        glDepthMask(GL_TRUE);
        glPopAttrib();
    }
}

#endif // DESENHA_HOLOFOTES_H