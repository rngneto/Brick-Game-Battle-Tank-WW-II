#ifndef TERRENO_MONTAGEM_H
#define TERRENO_MONTAGEM_H

#include <cmath>
#include "dependencias.h"
#include "ambienteConstantes.h" 
#include "terrenoElementos.h"
#include "terrenoNevoa.h"
#include "terrenoLimite.h"

inline void desenhaAnelTerrenoExterior() {
    ativaNevoaCarmesim();

    //float limitX = LIMIT_IN_X + ESPESSURA_MURO + 1.0f;
    float limitY = LIMIT_IN_Y + ESPESSURA_MURO + 1.0f;
    
    // =======================================================
    // 1. PARÂMETROS DA ESTRADA (Sem números mágicos)
    // =======================================================
    const float MEIA_LARGURA_ORIGINAL = 14.0f;
    const float FATOR_AUMENTO_LARGURA = 1.25f;
    const float CENTRO_ORIGINAL_X = 0.0f;
    const float DESLOCAMENTO_ESTRADA_X = 25.0f; // Move as 25 unidades solicitadas
    
    float novaMeiaLargura = MEIA_LARGURA_ORIGINAL * FATOR_AUMENTO_LARGURA; 
    float centroEstradaX = CENTRO_ORIGINAL_X + DESLOCAMENTO_ESTRADA_X;

    // =======================================================
    // 2. PARÂMETROS DOS ELEMENTOS LATERAIS
    // =======================================================
    // Distância a partir da borda da estrada para posicionar as coisas
    const float MARGEM_HOLOFOTES = 2.0f;  

    desenhaTerrenoLama(RAIO_TERRENO_X, RAIO_TERRENO_Y);
   
    float yEstradaFim = limitY + 82.0f;
    
    // Desenha a estrada no novo centro calculado
    desenhaEstradaAcesso(centroEstradaX, limitY, yEstradaFim, novaMeiaLargura * 2.0f);

    // Holofotes (posicionados na margem da estrada)
    for (int p = 0; p < 6; ++p) {
        float y = limitY + 12.0f + p * 13.0f;
        desenhaPosteHolofoteExterior(centroEstradaX - novaMeiaLargura - MARGEM_HOLOFOTES, y, 4.5f, true);
        desenhaPosteHolofoteExterior(centroEstradaX + novaMeiaLargura + MARGEM_HOLOFOTES, y, 4.5f, true);
    }

    desativaNevoaCarmesim();
}

#endif // TERRENO_MONTAGEM_H