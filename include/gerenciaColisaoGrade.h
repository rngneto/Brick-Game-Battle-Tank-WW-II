#ifndef GERENCIA_COLISAO_GRADE_H
#define GERENCIA_COLISAO_GRADE_H

#include <vector>
#include <cmath>
#include "dependencias.h"
#include "tanqueJogador.h"
#include "faseJogo.h"

struct CelulaColisao {
    float x, y, z;
};

inline std::vector<CelulaColisao> gradeColisao;
inline bool exibeWireframeColisao = false;
extern int faseAtual; // Declara a fase atual para controle de isolamento

inline void adicionaCelulaColisao(float x, float y, float z = 0.0f) {
    float cx = std::floor(x + 0.5f);
    float cy = std::floor(y + 0.5f);
    float cz = std::floor(z + 0.5f);

    for (const auto& c : gradeColisao) {
        if (std::abs(c.x - cx) < 0.1f && std::abs(c.y - cy) < 0.1f && std::abs(c.z - cz) < 0.1f) {
            return;
        }
    }

    gradeColisao.push_back({cx, cy, cz});
}

// Verifica colisão do tanque contra as células da grade (Isolado apenas para a Fase 1)
inline bool verificaColisaoTanqueComGrade(const Tanque& tanque) {
    if (faseAtual != 1) return false; // Isola completamente na Fase 2

    for (const auto& c : gradeColisao) {
        float dx = tanque.x - c.x;
        float dy = tanque.y - c.y;
        float distSq = (dx * dx) + (dy * dy);
        
        float raioColisao = tanque.esfera.raio + 0.5f;
        if (distSq <= (raioColisao * raioColisao)) {
            return true;
        }
    }
    return false;
}

// Resolve a colisão aplicando a lógica de recuo em X e Y
inline bool resolveColisaoTanqueComGrade(Tanque& tanque, float xAnterior, float yAnterior) {
    if (faseAtual != 1) return false;

    float xPretendido = tanque.x;
    float yPretendido = tanque.y;

    bool bloqueouX = false;
    bool bloqueouY = false;

    tanque.x = xPretendido;
    tanque.y = yAnterior;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComGrade(tanque)) {
        tanque.x = xAnterior - 0.5f;
        tanque.y = yAnterior - 0.5f;
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
        bloqueouX = true;
    }

    tanque.y = yPretendido;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComGrade(tanque)) {
        tanque.x = xAnterior - 0.5f;
        tanque.y = yAnterior - 0.5f;
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
        bloqueouY = true;
    }

    return bloqueouX || bloqueouY;
}

// Desenha o wireframe da grade apenas se estiver na fase correspondente
inline void renderWireframeColisao(bool exibe = true) {
    if (!exibe || !exibeWireframeColisao || faseAtual != 1) return;

    glDisable(GL_LIGHTING);
    glColor3f(0.0f, 1.0f, 0.0f); 

    for (const auto& c : gradeColisao) {
        glPushMatrix();
            glTranslatef(c.x, c.y, c.z + 0.5f);
            glutWireCube(1.0);
        glPopMatrix();
    }

    glEnable(GL_LIGHTING);
}

#endif // GERENCIA_COLISAO_GRADE_H