#ifndef OCLUSAO_PREDIOS_H
#define OCLUSAO_PREDIOS_H

#include <cmath>
#include <algorithm>
#include "prediosBunker.h"

// ============================================================================
// OCLUSÃO POR PRÉDIOS (RAYCAST 2D, IGNORA ALTURA)
// ============================================================================
// Testa se o segmento (x1,y1)-(x2,y2) cruza a caixa [minX,maxX]x[minY,maxY].
// Se cruzar, tEntrada = fração (0..1) ao longo do segmento onde ele "bate".
inline bool testaSegmentoAABB(float x1, float y1, float x2, float y2,
                               float minX, float maxX, float minY, float maxY,
                               float& tEntrada) {
    float dx = x2 - x1, dy = y2 - y1;
    float tmin = 0.0f, tmax = 1.0f;

    if (std::fabs(dx) < 1e-6f) {
        if (x1 < minX || x1 > maxX) return false;
    } else {
        float t1 = (minX - x1) / dx, t2 = (maxX - x1) / dx;
        if (t1 > t2) std::swap(t1, t2);
        tmin = std::max(tmin, t1);
        tmax = std::min(tmax, t2);
        if (tmin > tmax) return false;
    }

    if (std::fabs(dy) < 1e-6f) {
        if (y1 < minY || y1 > maxY) return false;
    } else {
        float t1 = (minY - y1) / dy, t2 = (maxY - y1) / dy;
        if (t1 > t2) std::swap(t1, t2);
        tmin = std::max(tmin, t1);
        tmax = std::min(tmax, t2);
        if (tmin > tmax) return false;
    }

    tEntrada = tmin;
    return true;
}

// Varre todos os prédios da fase 2 e devolve o t (0..1) do bloqueio mais
// próximo da origem do segmento, se houver algum.
inline bool linhaBloqueadaPorPredio(float x1, float y1, float x2, float y2, float& tBloqueio) {
    float melhorT = 2.0f;
    bool achou = false;

    for (const auto& pr : listaPrediosFase2) {
        float minX = pr.x,               maxX = pr.x + pr.largura;
        float maxY = pr.y,               minY = pr.y - pr.profundidade;
        float t;
        if (testaSegmentoAABB(x1, y1, x2, y2, minX, maxX, minY, maxY, t)) {
            if (t >= 0.0f && t <= 1.0f && t < melhorT) {
                melhorT = t;
                achou = true;
            }
        }
    }
    if (achou) tBloqueio = melhorT;
    return achou;
}

#endif // OCLUSAO_PREDIOS_H
