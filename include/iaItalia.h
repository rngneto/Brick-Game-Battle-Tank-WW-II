#ifndef IA_ITALIA_H
#define IA_ITALIA_H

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

inline float IntervaloTiroItaliano = 2.35f;
inline float passoAnguloItaliano = 1.0f;
inline std::vector<std::pair<float, float>> rotaItalianaFase2;

inline void inicializaPatrulhaItaliana() {
    rotaItalianaFase2 = {
        { 30.0f,  0.0f}, { 30.0f, 52.0f}, {-18.0f, 52.0f}, {-18.0f, 18.0f},
        { 18.0f, 18.0f}, { 18.0f, 52.0f}, {-30.0f, 52.0f}, {-30.0f,  0.0f},
        {  0.0f,  0.0f}
    };
}

inline void movimentoTorretaItalianaFase1(TanqueInimigo& inimigo) {
    float velocidadeRotacao = 0.5f;
    float diferencaAngulo = inimigo.anguloAtual - inimigo.direcaoCanhao;

    while (diferencaAngulo < -180.0f) diferencaAngulo += 360.0f;
    while (diferencaAngulo > 180.0f) diferencaAngulo -= 360.0f;

    float novaDirecao = inimigo.direcaoCanhao + velocidadeRotacao * diferencaAngulo;

    if (novaDirecao < 90.0f) novaDirecao += 360.0f;
    else if (novaDirecao > 180.0f) novaDirecao -= 360.0f;

    if (novaDirecao >= 90.0f && novaDirecao <= 180.0f) {
        time_t agora = time(nullptr);
        if (agora - inimigo.ultimoTiro >= IntervaloTiroItaliano) {
            inimigo.bomba.tiroAtivo = true; inimigo.bomba.colidiu = false;
            inimigo.bomba.zInicial = 0.5f; inimigo.bomba.velocidadeTiro = 1.5f;
            inimigo.bomba.alcanceTiro = 80; inimigo.bomba.direcaoTiro = inimigo.direcaoCanhao;
            inimigo.bomba.corMunicao = 3; inimigo.bomba.disparoChefao = false;

            float radianos = (90.0f + inimigo.direcaoCanhao) * M_PI / 180.0f;
            inimigo.bomba.xInicial = inimigo.x + 1.8f * std::cos(radianos);
            inimigo.bomba.yInicial = inimigo.y + 1.8f * std::sin(radianos);

            balasInimigas.push_back(inimigo.bomba);
            inimigo.ultimoTiro = agora;
        }
    }

    inimigo.direcaoCanhao = novaDirecao;

    if (inimigo.direcaoCrescente) {
        inimigo.anguloAtual += passoAnguloItaliano;
        if (inimigo.anguloAtual >= 180.0f) inimigo.direcaoCrescente = false;
    } else {
        inimigo.anguloAtual -= passoAnguloItaliano;
        if (inimigo.anguloAtual <= 90.0f) inimigo.direcaoCrescente = true;
    }
}

inline void atualizaVarreduraItalianaFase2(TanqueInimigo& inimigo) {
    if (inimigo.direcaoCrescente) {
        inimigo.anguloAtual += passoAnguloItaliano * 0.45f;
        if (inimigo.anguloAtual >= 300.0f) inimigo.direcaoCrescente = false;
    } else {
        inimigo.anguloAtual -= passoAnguloItaliano * 0.45f;
        if (inimigo.anguloAtual <= 60.0f) inimigo.direcaoCrescente = true;
    }
    IAComumFase2::giraCanhaoSuavemente(inimigo, inimigo.anguloAtual, 2.0f);
}

inline void atualizarIAItaliana(TanqueInimigo& inimigo) {
    if (faseAtual == 1 && dificuldadeAtual == 1) {
        movimentoTorretaItalianaFase1(inimigo);
        return;
    }

    auto rota = (faseAtual == 1) ? std::vector<std::pair<float, float>>() : rotaItalianaFase2;
    float visao = (faseAtual == 1) ? 200.0f : 48.0f;
    float abertura = (faseAtual == 1) ? 360.0f : 130.0f;

    // Agora sim, passando as variáveis para a IA
    IAComumFase2::atualizaEstadoCombate(inimigo, inimigo.estadoIA, visao, abertura, visao + 10.0f, 5.0f);

    if (inimigo.estadoIA.emCombate) {
        IAComumFase2::persegueJogador(inimigo, std::max(0.045f, inimigo.velocidade * 0.45f), 22.0f);
        IAComumFase2::disparaSeAlinhado(inimigo, inimigo.ultimoTiro, IntervaloTiroItaliano, 3, 0.70f, 105.0f, 4.0f);
    } else if (inimigo.estadoIA.emBusca) {
        IAComumFase2::buscaUltimaPosicao(inimigo, inimigo.estadoIA, std::max(0.045f, inimigo.velocidade * 0.45f));
    } else {
        if (!IAComumFase2::respondeAlertaGlobal(inimigo, inimigo.estadoIA, 55.0f, std::max(0.05f, inimigo.velocidade * 0.5f))) {
            IAComumFase2::patrulhaPorPontos(inimigo, rota, inimigo.indiceRota, std::max(0.042f, inimigo.velocidade * 0.42f), false);
            atualizaVarreduraItalianaFase2(inimigo);
        }
    }
}

#endif // IA_ITALIA_H