#ifndef FASE_JOGO_H
#define FASE_JOGO_H

#include "gerenciadorSave.h"

// Variável global que controla a fase atual
inline int faseAtual = 1;

// Função para sincronizar a fase com o arquivo player.save ao iniciar o jogo
inline void inicializarFaseDoSave() {
    DadosSave save = carregarProgresso();
    
    // Se o save diz que a fase atual é válida, assume ela. 
    // (Caso contrário, força a fase 1 por segurança).
    if (save.faseAtual == 1 || save.faseAtual == 2) {
        faseAtual = save.faseAtual;
    } else {
        faseAtual = 1;
    }
}

#endif // FASE_JOGO_H