#ifndef GERENCIA_COLISAO_H
#define GERENCIA_COLISAO_H

#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include "tanqueChefaoAlemanha.h"
#include "gerenciaAudio.h"
#include "caixaEnvolvente.h"
#include "cilindroEnvolvente.h"
#include "fisicaDeteccao.h"

// Submódulos de colisão refatorados
#include "colisaoConstantes.h"
#include "colisaoSinuca.h"
#include "colisaoTanques.h"
#include "colisaoProjeteis.h"
#include "terrenoLimite.h"

class AudioManager;
extern AudioManager audioManager;

// Função de verificação de esferas genérica mantida na raiz para compatibilidade total
inline bool verificarColisaoEsferas(const EsferaEnvolvente &esfera1, const EsferaEnvolvente &esfera2) {
    return FisicaDeteccao::checarEsferaEsferaBool(esfera1, esfera2);
}

// === Delegação para a Nova Classe Matemática ===

inline bool verificaColisaoEsferaCaixa(const EsferaEnvolvente& esfera, const CaixaEnvolvente& caixa) {
    return FisicaDeteccao::checarEsferaCaixa(esfera, caixa);
}

inline bool verificaColisaoTanqueCaixa(const Tanque& tanque, const CaixaEnvolvente& caixa) {
    return FisicaDeteccao::checarEsferaCaixa(tanque.esfera, caixa);
}

inline bool verificaColisaoEsferaCilindro(const EsferaEnvolvente& esfera, const CilindroEnvolvente& cilindro) {
    return FisicaDeteccao::checarEsferaCilindro(esfera, cilindro);
}

inline bool verificaColisaoTanqueCilindro(const Tanque& tanque, const CilindroEnvolvente& cilindro) {
    return FisicaDeteccao::checarEsferaCilindro(tanque.esfera, cilindro);
}

inline void verificaColisaoTanqueLimiteMundo(Tanque& tanque) {
    if (foraDoLimiteMundo(tanque.esfera.x, tanque.esfera.y)) {
        youDied = true;
        reposicionarDentroDoLimite(tanque.x, tanque.y);
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
    }
}

#endif // GERENCIA_COLISAO_H