#ifndef IA_ALEMANHA_H
#define IA_ALEMANHA_H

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
inline float IntervaloTiroAlemao = 1.95f; 

inline std::vector<std::pair<float, float>> pontosPatrulhaAlema;
inline std::vector<std::pair<float, float>> pontosPatrulhaAlema2;
inline std::vector<std::pair<float, float>> rotaAlemaoExternaFase2;
inline std::vector<std::pair<float, float>> rotaAlemaoEliteFase2;

inline void inicializaPontosPatrulhaAlema() {
    pontosPatrulhaAlema = { {5.0f, 10.0f}, {5.0f, 7.0f}, {7.0f, 12.0f} };
    pontosPatrulhaAlema2 = { {-5.0f, 10.0f}, {-5.0f, 7.0f}, {-7.0f, 12.0f} };

    rotaAlemaoExternaFase2 = {
        {-92.0f,   0.0f}, {-92.0f,  52.0f}, {-30.0f,  52.0f}, { 30.0f,  52.0f},
        { 92.0f,  52.0f}, { 92.0f,   0.0f}, { 92.0f, -52.0f}, { 30.0f, -52.0f},
        {-30.0f, -52.0f}, {-92.0f, -52.0f}
    };

    rotaAlemaoEliteFase2 = {
        {-88.0f,  0.0f}, {-30.0f,  0.0f}, { 30.0f,  0.0f}, { 88.0f,  0.0f},
        { 30.0f,  0.0f}, { 30.0f, 52.0f}, { 30.0f,  0.0f}, { 30.0f,-52.0f},
        {  0.0f,-52.0f}, {  0.0f,  0.0f}
    };
}

inline void processaInimigoAlemaoFase1(TanqueInimigo& inimigo, const std::vector<std::pair<float, float>>& rota) {
    if (rota.empty()) return;

    float destinoX = rota[inimigo.indiceRota].first;
    float destinoY = rota[inimigo.indiceRota].second;
    float deltaX = destinoX - inimigo.x;
    float deltaY = destinoY - inimigo.y;
    float velocidadeMovimento = 0.05f;

    if (std::abs(deltaY) > 0.05f) {
        inimigo.y += (deltaY > 0.0f) ? velocidadeMovimento : -velocidadeMovimento;
        inimigo.direcaoCanhao = (deltaY > 0.0f) ? 0.0f : 180.0f;
    } else if (std::abs(deltaX) > 0.05f) {
        inimigo.x += (deltaX > 0.0f) ? velocidadeMovimento : -velocidadeMovimento;
        inimigo.direcaoCanhao = (deltaX > 0.0f) ? 270.0f : 90.0f;
    } else {
        inimigo.indiceRota = (inimigo.indiceRota + 1) % static_cast<int>(rota.size());
    }

    time_t agora = time(nullptr);
    if (agora - inimigo.ultimoTiro >= IntervaloTiroAlemao) {
        inimigo.bomba.tiroAtivo = true; inimigo.bomba.colidiu = false;
        inimigo.bomba.xInicial = inimigo.x; inimigo.bomba.yInicial = inimigo.y;
        inimigo.bomba.zInicial = 1.0f; inimigo.bomba.velocidadeTiro = 0.5f;
        inimigo.bomba.alcanceTiro = 80; inimigo.bomba.direcaoTiro = inimigo.direcaoCanhao;
        inimigo.bomba.corMunicao = 2; inimigo.bomba.disparoChefao = false;

        float anguloRad = (90.0f + inimigo.direcaoCanhao) * M_PI / 180.0f;
        inimigo.bomba.xInicial += 2.0f * std::cos(anguloRad);
        inimigo.bomba.yInicial += 2.0f * std::sin(anguloRad);

        balasInimigas.push_back(inimigo.bomba);
        inimigo.ultimoTiro = agora;
    }
}

inline void processaAlemaoFase2(TanqueInimigo& inimigo, const std::vector<std::pair<float, float>>& rota, float alcanceVisao, float aberturaVisao, float alcancePerseguicao, float distanciaPreferida, float raioAlerta) {
    float velocidade = std::max(0.055f, inimigo.velocidade * 0.30f);
    if(inimigo.tipo == ALEMAO_ELITE) velocidade = std::max(0.075f, inimigo.velocidade * 0.22f);

    IAComumFase2::atualizaEstadoCombate(inimigo, inimigo.estadoIA, alcanceVisao, aberturaVisao, alcancePerseguicao, 5.0f);

    if (inimigo.estadoIA.emCombate) {
        IAComumFase2::persegueJogador(inimigo, velocidade * 1.15f, distanciaPreferida);
        IAComumFase2::disparaSeAlinhado(inimigo, inimigo.ultimoTiro, IntervaloTiroAlemao, 2, 0.55f, 95.0f);
    } else if (inimigo.estadoIA.emBusca) {
        IAComumFase2::buscaUltimaPosicao(inimigo, inimigo.estadoIA, velocidade);
    } else {
        if (!IAComumFase2::respondeAlertaGlobal(inimigo, inimigo.estadoIA, raioAlerta, velocidade * 1.3f)) {
            IAComumFase2::patrulhaPorPontos(inimigo, rota, inimigo.indiceRota, velocidade);
        }
    }
}

inline void atualizarIATAlemao(TanqueInimigo& inimigo) {
    if (faseAtual == 1 && dificuldadeAtual == 1) {
        if(inimigo.tipo == ALEMAO_COMUM) processaInimigoAlemaoFase1(inimigo, pontosPatrulhaAlema);
        else processaInimigoAlemaoFase1(inimigo, pontosPatrulhaAlema2);
    } 
    else {
        auto rota = (faseAtual == 1) ? std::vector<std::pair<float, float>>() : 
                    (inimigo.tipo == ALEMAO_COMUM ? rotaAlemaoExternaFase2 : rotaAlemaoEliteFase2);
                    
        float visao = (faseAtual == 1) ? 200.0f : (inimigo.tipo == ALEMAO_COMUM ? 42.0f : 36.0f);
        float abertura = (faseAtual == 1) ? 360.0f : (inimigo.tipo == ALEMAO_COMUM ? 105.0f : 120.0f);

        processaAlemaoFase2(inimigo, rota, visao, abertura, visao + 10.0f, 17.0f, 70.0f);
    }
}

#endif // IA_ALEMANHA_H