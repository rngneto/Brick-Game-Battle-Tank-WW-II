#ifndef DESENHA_CASARAO_H
#define DESENHA_CASARAO_H

#include <cmath>
#include "dependencias.h"
#include "prediosComuns.h"
#include "tanqueJogador.h"

#include "desenhaCasaraoPorta.h"
#include "desenhaCasaraoParedes.h"
#include "desenhaCasaraoJanelas.h"
#include "desenhaCasaraoTelhado.h"

// ============================================================================
// FUNÇÃO PRINCIPAL REORGANIZADA
// ============================================================================

inline void desenhaCasarao(const PredioIndividual& pr) {
    float x = pr.x, y = pr.y, l = pr.largura, p = pr.profundidade;
    float h = pr.altura * 1.45f; 
    float hTelhado = pr.alturaTelhado * 1.25f;
    float tom = pr.tomCor;

    // Asas do "U"
    float wWing = l * 0.32f; 
    float pWing = p * 1.4f;  
    float hWing = h * 0.72f; 
    float hTWing = hTelhado * 0.75f;

    glPushMatrix();

    // Base de cor bem mais escura que o original (era 0.62/0.55/0.42):
    // o casarão deixa de parecer "iluminado de dia" e passa a se apoiar
    // nas luzes pontuais (poste, farol) pra aparecer.
    float bR = 0.30f + tom * 0.05f;
    float bG = 0.26f + tom * 0.04f;
    float bB = 0.21f + tom * 0.03f;

    // Moldura/peitoril/travessa das janelas também escurecidos (eram bem
    // claros e destoavam de tudo em volta)
    float corMoldura[3]  = { 0.38f, 0.37f, 0.32f };
    float corPeitoril[3] = { 0.32f, 0.31f, 0.27f };
    float corTravessa[3] = { 0.20f, 0.15f, 0.10f };

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);

    // 1. Paredes (Corpo e Asas)
    desenhaParedesCasarao(x, y, l, p, h, wWing, pWing, hWing, bR, bG, bB);

    // 2. Janelas 3D com texturas
    desenhaJanelasCasarao(x, y, l, p, h, wWing, pWing, hWing, corMoldura, corPeitoril, corTravessa);

    // 3. Porta Clássica Principal (Frente)
    float corPorta[3] = { 0.32f, 0.18f, 0.09f }; 
    float zBaseJanela = h * 0.22f; 
    float alturaJanela = h * 0.38f; 
    float hPorta = zBaseJanela + alturaJanela; 
    desenhaPorta(x + l * 0.5f, y, 1.8f, hPorta, corPorta, corMoldura);

    // 3.1. Porta Traseira posicionada no vão central do "U" (Com Rotação)
    glPushMatrix();
        float centroVaoX = x + wWing + (l - 2.0f * wWing) * 0.5f;
        glTranslatef(centroVaoX, y - p, 0.0f);
        glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
        desenhaPorta(0.0f, 0.0f, 1.8f, hPorta, corPorta, corMoldura);
    glPopMatrix();

    // 4. Telhados com Beiral e Empenas
    desenhaTelhadosECasarao(x, y, l, p, h, hTelhado, wWing, pWing, hWing, hTWing, bR, bG, bB);

    // 5. Chaminé
    float meioY = y - p * 0.5f;
    desenhaChamineCasarao(x, l, meioY, p, h, hTelhado);

    glPopAttrib(); 
    glPopMatrix();
}

#endif // DESENHA_CASARAO_H
