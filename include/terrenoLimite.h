#ifndef TERRENO_LIMITE_H
#define TERRENO_LIMITE_H

#include "terrenoConstantes.h"
#include <cmath>

// "bool youDied = true;" é DEFINIDA (criada) na main. Aqui só declaramos
// que ela existe em outro arquivo, pra poder setar de dentro do terreno —
// mesmo padrão já usado em gerenciaMinas.h, gerenciaTeclado.h e
// renderizaCena.h (cada header que usa youDied redeclara o extern).
extern bool youDied;

// true se (x, y) caiu fora da elipse do terreno externo
inline bool foraDoLimiteMundo(float x, float y,
                               float raioX = RAIO_TERRENO_X,
                               float raioY = RAIO_TERRENO_Y) {
    float nx = x / raioX;
    float ny = y / raioY;
    return (nx * nx + ny * ny) > 1.0f;
}

// Se (x, y) estiver fora da elipse, traz de volta pra dentro (com uma
// pequena margem de segurança), na mesma direção em que o ponto estava.
// Não faz nada se já estiver dentro.
inline void reposicionarDentroDoLimite(float& x, float& y,
                                        float raioX = RAIO_TERRENO_X,
                                        float raioY = RAIO_TERRENO_Y) {
    float nx = x / raioX;
    float ny = y / raioY;
    float dist = std::sqrt(nx * nx + ny * ny);
    if (dist <= 1.0f) return;

    float fator = 0.9f / dist; // 90% do raio — deixa uma folga da borda
    x *= fator;
    y *= fator;
}

// Chame isso a cada frame com a posição atual do tanque do jogador
// (ex.: dentro do loop de update/colisão, ou no início do display()).
// Se o jogador estiver fora da elipse, mata o jogador.
inline void verificaLimiteMundo(float xJogador, float yJogador) {
    if (foraDoLimiteMundo(xJogador, yJogador)) {
        youDied = true;
    }
}

#endif // TERRENO_LIMITE_H