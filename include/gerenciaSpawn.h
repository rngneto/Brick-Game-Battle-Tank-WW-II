#ifndef GERENCIA_SPAWN_H
#define GERENCIA_SPAWN_H

#include "dependencias.h"
#include "prediosBunker.h"
#include "tanqueInimigo.h"
#include "tanqueJogador.h"
#include "faseJogo.h"
#include <vector>
#include <cstdlib>

// Avisa ao arquivo que o tanque do jogador existe globalmente
extern Tanque tanque; 

// Verifica se um raio "R" a partir de (X,Y) está limpo
inline bool posicaoLivreSpawn(float x, float y, float raio, const std::vector<TanqueInimigo>& lista) {
    if (x - raio < -98.0f || x + raio > 98.0f || y - raio < -58.0f || y + raio > 58.0f) return false;

    for (const auto& pr : listaPrediosFase2) {
        if (x + raio > pr.x && x - raio < pr.x + pr.largura &&
            y + raio > pr.y - pr.profundidade && y - raio < pr.y) return false;
    }

    if (x + raio > admCasaraoGlobal.x && x - raio < admCasaraoGlobal.x + admCasaraoGlobal.largura &&
        y + raio > admCasaraoGlobal.y - admCasaraoGlobal.profundidade && y - raio < admCasaraoGlobal.y) return false;

    for (const auto& t : lista) {
        if (!t.vivo) continue;
        float dx = t.x - x;
        float dy = t.y - y;
        float distMinima = raio + t.esfera.raio + 2.0f; 
        if (dx*dx + dy*dy < distMinima * distMinima) return false;
    }

    float dxP = tanque.x - x;
    float dyP = tanque.y - y;
    if (dxP*dxP + dyP*dyP < 400.0f) return false; 

    return true;
}

inline bool achaPosicaoAleatoriaSegura(float& outX, float& outY, const std::vector<TanqueInimigo>& lista) {
    for (int i = 0; i < 50; ++i) { 
        float rx = -98.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX/(196.0f)));
        float ry = -58.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX/(116.0f)));

        if (posicaoLivreSpawn(rx, ry, 2.0f, lista)) {
            outX = rx;
            outY = ry;
            return true;
        }
    }
    return false;
}

#endif // GERENCIA_SPAWN_H