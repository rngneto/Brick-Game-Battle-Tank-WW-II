#ifndef DESENHA_PREDIOS_H
#define DESENHA_PREDIOS_H

#include "dependencias.h"
#include "prediosComuns.h"
#include "medidasPredios.h"
#include "flagsPredios.h"
#include "desenhaCorpoPredio.h"
#include "desenhaTelhadoPredio.h"
#include "desenhaEscadaEPortaPredio.h"
#include "desenhaJanelasFachadaPredio.h"
#include "desenhaJanelasLateraisPredio.h"
#include "desenhaCalhasPredio.h"

inline void desenhaPredios(const PredioIndividual& pr) {
    float x = pr.x, y = pr.y, l = pr.largura, p = pr.profundidade, h = pr.altura;
    float tom = pr.tomCor;

    // Cor base escurecida: como a parede usa GL_MODULATE (corFinal = corTextura * corBase),
    // esse valor multiplica diretamente a textura de tijolos. Reduzido para dar o clima noturno
    // certo mesmo antes da névoa de altura entrar em ação.
    float corBase[3] = { 0.42f + tom * 0.06f, 0.40f + tom * 0.05f, 0.36f + tom * 0.04f };

    float larguraJanela = l * 0.09f * 1.3f; 
    float alturaJanela = h * 0.15f;         
    float zTerreo = (alturaTotalEscadaPredio + alturaPortaPredio) - alturaJanela; 
    float zAndar  = h * 0.62f; 

    glPushMatrix();

    desenhaCorpoPredio(x, y, l, p, h, corBase);
    desenhaTelhadoPredio(x, y, l, p, h, beiralPredio, hTelhadoPredio);
    desenhaEscadaEPortaPredio(x, y, l, larguraPortaPredio, alturaPortaPredio,
                               quantidadeDegrausPredio, alturaDegrauPredio, alturaTotalEscadaPredio);
    desenhaJanelasFachadaPredio(x, y, l, larguraJanela, alturaJanela, zTerreo, zAndar);
    desenhaJanelasLateraisPredio(x, y, l, p, h, zTerreo, zAndar);
    desenhaCalhasPredio(x, y, l, p, h, beiralPredio);

    glPopMatrix();
}

#endif // DESENHA_PREDIOS_H