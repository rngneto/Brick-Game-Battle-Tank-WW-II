#ifndef IA_GERAL_H
#define IA_GERAL_H

#include "tanquesInimigos.h"
#include "iaAlemanha.h"
#include "iaItalia.h"
#include "iaJapao.h"

// Chama a lógica correta para cada tanque do vetor
inline void atualizaTodasAsIAsInimigas() {
    for (auto& inimigo : listaInimigos) {
        if (!inimigo.vivo) continue;

        if (inimigo.tipo == ALEMAO_COMUM || inimigo.tipo == ALEMAO_ELITE) {
            atualizarIATAlemao(inimigo);
        } 
        else if (inimigo.tipo == ITALIANO) {
            atualizarIAItaliana(inimigo);
        } 
        else if (inimigo.tipo == JAPONES) {
            atualizarIAJaponesa(inimigo);
        }
    }
}

#endif // IA_GERAL_H