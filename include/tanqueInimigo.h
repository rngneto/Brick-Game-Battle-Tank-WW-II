#ifndef TANQUE_INIMIGO_H
#define TANQUE_INIMIGO_H

#include "gerenciaBomba.h"
#include "esferaEnvolvente.h"
#include <ctime>

enum TipoTanque {
    ALEMAO_COMUM,
    ALEMAO_ELITE,
    ITALIANO,
    JAPONES
};

struct EstadoCombateIA {
    bool emCombate = false;
    bool emBusca = false;
    float ultimoXVisto = 0.0f;
    float ultimoYVisto = 0.0f;
    time_t tempoPerdeuVisao = 0;
    float faseVarredura = 0.0f;
    float xChecagemAnterior = 0.0f;
    float yChecagemAnterior = 0.0f;
    time_t tempoUltimaChecagem = 0;
    int contagemPreso = 0;
    bool respondendoAlerta = false;
};

// CORREÇÃO: Removido o 'typedef', agora é uma struct nomeada nativa do C++
struct TanqueInimigo {
    TipoTanque tipo;

    float x, y;
    float xInicial, yInicial;
    float velocidade;
    float direcaoCanhao;

    float corpoR, corpoG, corpoB;
    float esteiraR, esteiraG, esteiraB;
    float canhaoR, canhaoG, canhaoB;
    float detalheR, detalheG, detalheB;

    int vidaRestante;
    bool vivo;

    BombaInimiga bomba;
    EsferaEnvolvente esfera;

    int indiceRota = 0;
    time_t ultimoTiro = 0;
    EstadoCombateIA estadoIA;

    float anguloAtual = 90.0f;
    bool direcaoCrescente = true;
};

#endif // TANQUE_INIMIGO_H