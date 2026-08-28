#ifndef DESENHA_JANELAS_LATERAIS_PREDIO_H
#define DESENHA_JANELAS_LATERAIS_PREDIO_H

#include "desenhaJanelaPredio.h"

// ========================================================================
// JANELAS DAS LATERAIS (2 no térreo + 2 no andar, em cada lateral)
// ========================================================================
inline void desenhaJanelasLateraisPredio(float x, float y, float l, float p, float h,
                                          float zTerreo, float zAndar) {
    float larguraJanelaLat = p * 0.14f * 1.3f;   // largura ao longo da profundidade, +30%
    float alturaJanelaLat  = h * 0.15f;

    // duas posições ao longo da profundidade (perto da frente / perto dos fundos)
    float frac[2] = { 0.28f, 0.72f };

    for (int i = 0; i < 2; ++i) {
        float jyCentro = y - p * frac[i];
        float jy0 = jyCentro - larguraJanelaLat * 0.5f;
        float jy1 = jyCentro + larguraJanelaLat * 0.5f;

        // Lateral esquerda (parede em x, normal aponta para -X)
        desenhaJanelaPredio(x, jy0, x, jy1, zTerreo, alturaJanelaLat, -1.0f, 0.0f);
        desenhaJanelaPredio(x, jy0, x, jy1, zAndar,  alturaJanelaLat, -1.0f, 0.0f);

        // Lateral direita (parede em x+l, normal aponta para +X)
        desenhaJanelaPredio(x + l, jy0, x + l, jy1, zTerreo, alturaJanelaLat, 1.0f, 0.0f);
        desenhaJanelaPredio(x + l, jy0, x + l, jy1, zAndar,  alturaJanelaLat, 1.0f, 0.0f);
    }
}

#endif // DESENHA_JANELAS_LATERAIS_PREDIO_H
