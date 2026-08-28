#ifndef DESENHA_JANELAS_FACHADA_PREDIO_H
#define DESENHA_JANELAS_FACHADA_PREDIO_H

#include "desenhaJanelaPredio.h"

// ========================================================================
// JANELAS DA FACHADA: 1 fileira de 3 no andar + 2 no térreo (ladeando a porta)
// Prédio com térreo + 1 andar (conforme referência)
// ========================================================================
inline void desenhaJanelasFachadaPredio(float x, float y, float l,
                                         float larguraJanela, float alturaJanela,
                                         float zTerreo, float zAndar) {
    float pxCentro = x + l * 0.5f;

    // Atalho para janela da fachada (varia em X, normal +Y para fora)
    auto desenhaJanelaFachada = [&](float jx, float zBase) {
        desenhaJanelaPredio(jx, y, jx + larguraJanela, y, zBase, alturaJanela, 0.0f, 1.0f);
    };

    // --- Andar (1 fileira, 3 janelas) ---
    {
        float espacamento = l * 0.28f;
        for (int col = -1; col <= 1; ++col) {
            float jx = pxCentro + col * espacamento - larguraJanela * 0.5f;
            desenhaJanelaFachada(jx, zAndar);
        }
    }

    // --- Térreo: uma janela à esquerda e uma à direita da porta ---
    {
        float deslocamentoPorta = l * 0.28f;
        float jxEsq = pxCentro - deslocamentoPorta - larguraJanela * 0.5f;
        float jxDir = pxCentro + deslocamentoPorta - larguraJanela * 0.5f;
        desenhaJanelaFachada(jxEsq, zTerreo);
        desenhaJanelaFachada(jxDir, zTerreo);
    }
}

#endif // DESENHA_JANELAS_FACHADA_PREDIO_H
