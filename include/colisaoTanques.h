#ifndef COLISAO_TANQUES_H
#define COLISAO_TANQUES_H

#include "colisaoConstantes.h"
#include "fisicaDeteccao.h"
#include "gerenciaAudio.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"

class AudioManager;
extern AudioManager audioManager;

inline void resolverColisaoEsferas(EsferaEnvolvente& esfera1, EsferaEnvolvente& esfera2) {
    ManifoldColisao m = FisicaDeteccao::checarEsferaEsfera(esfera1, esfera2);
    if (m.colidiu) {
        esfera1.x -= m.ajusteX;
        esfera1.y -= m.ajusteY;
        esfera1.z -= m.ajusteZ;
        esfera2.x += m.ajusteX;
        esfera2.y += m.ajusteY;
        esfera2.z += m.ajusteZ;
    }
}

inline void verificarColisoes(
    Tanque& tanque, Chefao& tigerII, 
    float& velocidadeTanque, float velocidadeOriginalTanque) 
{
    bool colidiu = false;

    // Colisão Bate-Bate com todos os tanques inimigos
    for (auto& inimigo : listaInimigos) {
        if (inimigo.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(tanque.esfera, inimigo.esfera)) {
            resolverColisaoEsferas(tanque.esfera, inimigo.esfera);
            tanque.x += (RECUO_COLISAO * -1.0f); 
            tanque.y += (RECUO_COLISAO * -1.0f);
            colidiu = true;
            if (tanque.vidaRestante > 0) audioManager.playAudio(TRACK0);
        }
    }

    // Colisão com o Chefão
    if (tigerII.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(tanque.esfera, tigerII.esferaChefao)) {
        resolverColisaoEsferas(tanque.esfera, tigerII.esferaChefao);
        tanque.x += (RECUO_COLISAO * 1.0f); 
        tanque.y += (RECUO_COLISAO * 1.0f);
        colidiu = true;
        if (tanque.vidaRestante > 0) audioManager.playAudio(TRACK0);
    }

    if (!colidiu) {
        velocidadeTanque = velocidadeOriginalTanque;
    }
}

#endif // COLISAO_TANQUES_H