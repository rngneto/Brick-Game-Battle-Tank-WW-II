#ifndef PREDIOS_BUNKER_H
#define PREDIOS_BUNKER_H

#include "dependencias.h"
#include "ambienteConstantes.h"
#include "prediosComuns.h"
#include "desenhaPredios.h"
#include "desenhaCasarao.h"
#include "desenhaGrama.h"
#include "todasTexturas.h"
#include <vector>

// Vetores globais de colisão/posicionamento dos prédios da Fase 2
inline PredioIndividual admCasaraoGlobal = {
    -14.0f, 44.0f,  
    28.0f,  14.0f,  
    5.2f,   2.1f,   
    PREDIO_CASARAO, 0.40f
};

inline std::vector<PredioIndividual> listaPrediosFase2 = {
    // Fileira Superior (p1 a p6)
    { -84.0f, 44.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.10f },
    { -67.5f, 44.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.35f },
    { -50.0f, 44.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.60f },
    {  40.0f, 44.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.25f },
    {  57.5f, 44.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.70f },
    {  74.0f, 44.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.85f },

    // Fileira Inferior (p7 a p15)
    { -84.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.20f },
    { -67.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.45f },
    { -50.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.80f },
    { -22.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.15f },
    {  -5.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.50f },
    {  12.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.90f },
    {  40.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.30f },
    {  57.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.55f },
    {  74.0f, -10.0f, 10.0f, 32.0f, 11.0f, 1.0f, PREDIO_TORRE, 0.75f }
};

inline void desenhaPrediosBunker() {
    glPushAttrib(GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_POLYGON_BIT | GL_DEPTH_BUFFER_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LEQUAL);
    glDisable(GL_CULL_FACE);

    // 1. O CASARÃO DA ADMINISTRAÇÃO
    desenhaGrama(-26.0f, 48.0f, 52.0f, 40.0f);
    desenhaCasarao(admCasaraoGlobal);

    // 2. FILEIRA SUPERIOR (Canteiros e Prédios)
    desenhaGrama(-88.0f, 48.0f, 52.0f, 40.0f);
    desenhaGrama(36.0f, 48.0f, 52.0f, 40.0f);

    // 3. FILEIRA INFERIOR (Canteiros)
    desenhaGrama(-88.0f, -6.0f, 52.0f, 40.0f);
    desenhaGrama(-26.0f, -6.0f, 52.0f, 40.0f);
    desenhaGrama(36.0f, -6.0f, 52.0f, 40.0f);

    // Renderiza iterando pelo vetor
    for (const auto& predio : listaPrediosFase2) {
        desenhaPredios(predio);
    }

    glPopMatrix();
    glPopAttrib();
}

#endif // PREDIOS_BUNKER_H