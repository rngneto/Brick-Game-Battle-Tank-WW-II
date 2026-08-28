#ifndef IA_JAPAO_H
#define IA_JAPAO_H

#include <cmath>
#include <ctime>
#include <utility>
#include <vector>

#include "dependencias.h"
#include "faseJogo.h"
#include "gerenciaBomba.h"
#include "iaComumFase2.h"
#include "tanquesInimigos.h"

extern int dificuldadeAtual;
inline float IntervaloTiroJapones = 1.797f;
inline std::vector<std::pair<float, float>> pontosPatrulhaJapones;
inline std::vector<std::pair<float, float>> rotaJaponesaFase2;

inline void inicializaPontosPatrulhaJaponesa() {
    pontosPatrulhaJapones = { {15.5f, 2.0f}, {10.5f, 2.0f}, {11.0f, 4.0f}, {11.0f, 2.0f} };

    rotaJaponesaFase2 = {
        {-71.0f,   0.0f}, {-71.0f,  50.0f}, {-54.0f,  50.0f}, {-54.0f,   0.0f},
        {-54.0f, -52.0f}, {-31.0f, -52.0f}, {-31.0f,   0.0f}, {-71.0f,   0.0f},
        {-88.0f,   0.0f}, {-88.0f, -52.0f}, {-71.0f, -52.0f}
    };
}

inline void atualizaPatrulhaJaponesaFase1(TanqueInimigo& inimigo) {
    if (pontosPatrulhaJapones.empty()) return;

    float destinoX = pontosPatrulhaJapones[inimigo.indiceRota].first;
    float destinoY = pontosPatrulhaJapones[inimigo.indiceRota].second;
    float deltaX = destinoX - inimigo.x;
    float deltaY = destinoY - inimigo.y;
    float velocidadeMovimento = inimigo.velocidade * 0.4f;

    if (std::abs(deltaY) > 0.05f) {
        inimigo.y += (deltaY > 0) ? velocidadeMovimento : -velocidadeMovimento;
        inimigo.direcaoCanhao = (deltaY > 0) ? 0.0f : 180.0f;
    } else if (std::abs(deltaX) > 0.05f) {
        inimigo.x += (deltaX > 0) ? velocidadeMovimento : -velocidadeMovimento;
        inimigo.direcaoCanhao = (deltaX > 0) ? 270.0f : 90.0f;
    } else {
        inimigo.indiceRota = (inimigo.indiceRota + 1) % static_cast<int>(pontosPatrulhaJapones.size());
    }

    time_t agora = time(nullptr);
    if (agora - inimigo.ultimoTiro >= IntervaloTiroJapones) {
        inimigo.bomba.tiroAtivo = true; inimigo.bomba.colidiu = false;
        inimigo.bomba.xInicial = inimigo.x; inimigo.bomba.yInicial = inimigo.y;
        inimigo.bomba.zInicial = 1.0f; inimigo.bomba.velocidadeTiro = 0.25f;
        inimigo.bomba.alcanceTiro = 70; inimigo.bomba.direcaoTiro = inimigo.direcaoCanhao;
        inimigo.bomba.corMunicao = 4; inimigo.bomba.disparoChefao = false;

        float anguloRad = (90.0f + inimigo.direcaoCanhao) * M_PI / 180.0f;
        inimigo.bomba.xInicial += 2.0f * std::cos(anguloRad);
        inimigo.bomba.yInicial += 2.0f * std::sin(anguloRad);

        balasInimigas.push_back(inimigo.bomba);
        inimigo.ultimoTiro = agora;
    }
}

inline void atualizarIAJaponesa(TanqueInimigo& inimigo) {
    if (faseAtual == 1 && dificuldadeAtual == 1) {
        atualizaPatrulhaJaponesaFase1(inimigo);
        return;
    }

    auto rota = (faseAtual == 1) ? std::vector<std::pair<float, float>>() : rotaJaponesaFase2;
    float visao = (faseAtual == 1) ? 200.0f : 30.0f;
    float abertura = (faseAtual == 1) ? 360.0f : 95.0f;

    IAComumFase2::atualizaEstadoCombate(inimigo, inimigo.estadoIA, visao, abertura, visao + 15.0f, 4.0f);

    if (inimigo.estadoIA.emCombate) {
        IAComumFase2::persegueJogador(inimigo, std::max(0.070f, inimigo.velocidade * 0.70f), 12.0f);
        IAComumFase2::disparaSeAlinhado(inimigo, inimigo.ultimoTiro, IntervaloTiroJapones, 4, 0.42f, 80.0f, 6.0f);
    } else if (inimigo.estadoIA.emBusca) {
        IAComumFase2::buscaUltimaPosicao(inimigo, inimigo.estadoIA, std::max(0.065f, inimigo.velocidade * 0.65f));
    } else {
        if (!IAComumFase2::respondeAlertaGlobal(inimigo, inimigo.estadoIA, 45.0f, std::max(0.06f, inimigo.velocidade * 0.6f))) {
            IAComumFase2::patrulhaPorPontos(inimigo, rota, inimigo.indiceRota, std::max(0.065f, inimigo.velocidade * 0.65f));
        }
    }
}

#endif // IA_JAPAO_H