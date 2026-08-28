#ifndef IA_COMUM_FASE2_H
#define IA_COMUM_FASE2_H

#include <algorithm>
#include <cmath>
#include <ctime>
#include <utility>
#include <vector>

#include "faseJogo.h"
#include "gerenciaBomba.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"

extern Tanque tanque;
extern std::vector<BombaInimiga> balasInimigas;

namespace IAComumFase2
{
    constexpr float PI = 3.14159265358979323846f;

    struct Caixa2D { float minX, maxX, minY, maxY; };

    inline float alertaGlobalX = 0.0f;
    inline float alertaGlobalY = 0.0f;
    inline time_t alertaGlobalTempo = 0;
    inline bool alertaGlobalAtivo = false;
    constexpr float DURACAO_ALERTA_GLOBAL = 7.0f; 

    inline void dispararAlertaGlobal(float jogadorX, float jogadorY) {
        alertaGlobalX = jogadorX; alertaGlobalY = jogadorY;
        alertaGlobalTempo = time(nullptr); alertaGlobalAtivo = true;
    }

    inline float normalizaAngulo(float angulo) {
        while (angulo < 0.0f) angulo += 360.0f;
        while (angulo >= 360.0f) angulo -= 360.0f;
        return angulo;
    }

    inline float diferencaAngular(float destino, float atual) {
        float diferenca = normalizaAngulo(destino) - normalizaAngulo(atual);
        while (diferenca > 180.0f) diferenca -= 360.0f;
        while (diferenca < -180.0f) diferenca += 360.0f;
        return diferenca;
    }

    inline int calcularDirecaoDisparo(float origemX, float origemY, float alvoX, float alvoY) {
        float anguloMatematico = std::atan2(alvoY - origemY, alvoX - origemX) * 180.0f / PI;
        return static_cast<int>(normalizaAngulo(anguloMatematico - 90.0f));
    }

    inline float direcaoParaAlvo(float origemX, float origemY, float alvoX, float alvoY) {
        float anguloMatematico = std::atan2(alvoY - origemY, alvoX - origemX) * 180.0f / PI;
        return normalizaAngulo(anguloMatematico - 90.0f);
    }

    inline void giraCanhaoSuavemente(TanqueInimigo& inimigo, float alvo, float passoMaximo) {
        float diferenca = diferencaAngular(alvo, inimigo.direcaoCanhao);
        diferenca = std::clamp(diferenca, -passoMaximo, passoMaximo);
        inimigo.direcaoCanhao = normalizaAngulo(inimigo.direcaoCanhao + diferenca);
    }

    inline const std::vector<Caixa2D>& obstaculosPredios() {
        static const std::vector<Caixa2D> caixas = {
            {-84.0f, -74.0f, 12.0f, 44.0f}, {-67.5f, -57.5f, 12.0f, 44.0f}, {-50.0f, -40.0f, 12.0f, 44.0f},
            { 40.0f,  50.0f, 12.0f, 44.0f}, { 57.5f,  67.5f, 12.0f, 44.0f}, { 74.0f,  84.0f, 12.0f, 44.0f},
            {-84.0f, -74.0f, -42.0f, -10.0f}, {-67.0f, -57.0f, -42.0f, -10.0f}, {-50.0f, -40.0f, -42.0f, -10.0f},
            {-22.0f, -12.0f, -42.0f, -10.0f}, { -5.0f,   5.0f, -42.0f, -10.0f}, { 12.0f,  22.0f, -42.0f, -10.0f},
            { 40.0f,  50.0f, -42.0f, -10.0f}, { 57.0f,  67.0f, -42.0f, -10.0f}, { 74.0f,  84.0f, -42.0f, -10.0f},
            {-14.0f, 14.0f, 30.1f, 44.0f}, {-14.0f, -5.04f, 10.5f, 30.1f}, {  5.04f, 14.0f, 10.5f, 30.1f}
        };
        return caixas;
    }

    inline bool segmentoIntersecaCaixa(float x0, float y0, float x1, float y1, const Caixa2D& caixa, float margem = 0.35f) {
        float minX = caixa.minX - margem, maxX = caixa.maxX + margem;
        float minY = caixa.minY - margem, maxY = caixa.maxY + margem;
        float dx = x1 - x0, dy = y1 - y0, tMin = 0.0f, tMax = 1.0f;

        auto recorta = [&](float p, float q) -> bool {
            if (std::abs(p) < 0.00001f) return q >= 0.0f;
            float r = q / p;
            if (p < 0.0f) { if (r > tMax) return false; if (r > tMin) tMin = r; }
            else { if (r < tMin) return false; if (r < tMax) tMax = r; }
            return true;
        };

        return recorta(-dx, x0 - minX) && recorta( dx, maxX - x0) && recorta(-dy, y0 - minY) && recorta( dy, maxY - y0);
    }

    inline bool linhaVisaoLivre(float origemX, float origemY, float alvoX, float alvoY) {
        if (faseAtual == 1) return true; // Na sinuca, a visão é sempre livre

        for (const Caixa2D& caixa : obstaculosPredios()) {
            if (segmentoIntersecaCaixa(origemX, origemY, alvoX, alvoY, caixa)) return false;
        }
        return true;
    }

    inline bool posicaoLivre(float x, float y, float raio) {
        if (faseAtual == 1) {
            // Limites básicos da mesa de sinuca
            return (x > -83.6f && x < 83.6f && y > -42.0f && y < 42.0f);
        }

        // Limites dos Muros da Fase 2
        if (x - raio < -98.0f || x + raio > 98.0f || y - raio < -58.0f || y + raio > 58.0f) return false;

        // Prédios
        for (const Caixa2D& cx : obstaculosPredios()) {
            if (x + raio > cx.minX && x - raio < cx.maxX && y + raio > cx.minY && y - raio < cx.maxY) {
                return false;
            }
        }
        return true;
    }

    inline bool jogadorNoCampoDeVisao(const TanqueInimigo& inimigo, float alcanceVisao, float aberturaGraus) {
        if (!tanque.vivo) return false;
        float dx = tanque.x - inimigo.x, dy = tanque.y - inimigo.y;
        if (dx * dx + dy * dy > alcanceVisao * alcanceVisao) return false;
        float direcaoJogador = direcaoParaAlvo(inimigo.x, inimigo.y, tanque.x, tanque.y);
        if (std::abs(diferencaAngular(direcaoJogador, inimigo.direcaoCanhao)) > aberturaGraus * 0.5f) return false;
        return linhaVisaoLivre(inimigo.x, inimigo.y, tanque.x, tanque.y);
    }

    inline bool aindaEnxergaJogador(const TanqueInimigo& inimigo, float alcancePerseguicao) {
        if (!tanque.vivo) return false;
        float dx = tanque.x - inimigo.x, dy = tanque.y - inimigo.y;
        if (dx * dx + dy * dy > alcancePerseguicao * alcancePerseguicao) return false;
        return linhaVisaoLivre(inimigo.x, inimigo.y, tanque.x, tanque.y);
    }

    inline bool moveEmDirecao(TanqueInimigo& inimigo, float destinoX, float destinoY, float velocidade, bool orientarCanhao) {
        float dx = destinoX - inimigo.x, dy = destinoY - inimigo.y;
        float distancia = std::sqrt(dx * dx + dy * dy);

        if (distancia <= 0.30f) return true;

        float passo = std::min(velocidade, distancia);
        float direcaoDesejadaRad = std::atan2(dy, dx);

        // O SEGREDO DA INTELIGÊNCIA: "Bigodes" virtuais (Whiskers)
        // Se o caminho reto bater num prédio, ele tenta olhar para os lados 
        // em ângulos crescentes até achar o caminho óbvio livre.
        static const float desviosGraus[] = {
            0.0f, 25.0f, -25.0f, 50.0f, -50.0f, 75.0f, -75.0f, 90.0f, -90.0f
        };

        bool achouCaminho = false;
        float melhorAnguloVisial = direcaoDesejadaRad;

        for (float desvio : desviosGraus) {
            float anguloTeste = direcaoDesejadaRad + (desvio * PI / 180.0f);
            float nx = inimigo.x + std::cos(anguloTeste) * passo;
            float ny = inimigo.y + std::sin(anguloTeste) * passo;

            if (posicaoLivre(nx, ny, inimigo.esfera.raio)) {
                inimigo.x = nx;
                inimigo.y = ny;
                achouCaminho = true;
                melhorAnguloVisial = anguloTeste;
                break;
            }
        }

        // Se está num beco sem saída completo, tenta ir reto pra física global cuidar do caso extremo
        if (!achouCaminho) {
            inimigo.x += std::cos(direcaoDesejadaRad) * passo;
            inimigo.y += std::sin(direcaoDesejadaRad) * passo;
        }

        if (orientarCanhao) {
            // Vira a cara do tanque para a direção que ele ACHOU livre
            float direcaoParaOndeAnda = normalizaAngulo((melhorAnguloVisial * 180.0f / PI) - 90.0f);
            giraCanhaoSuavemente(inimigo, direcaoParaOndeAnda, 6.0f);
        }

        return false;
    }

    inline void patrulhaPorPontos(TanqueInimigo& inimigo, const std::vector<std::pair<float, float>>& rota, int& indice, float velocidade, bool orientarCanhao = true) {
        if (rota.empty()) return;
        if (indice < 0 || indice >= static_cast<int>(rota.size())) indice = 0;

        const auto& destino = rota[indice];
        bool chegou = moveEmDirecao(inimigo, destino.first, destino.second, velocidade, orientarCanhao);

        // O SEGREDO DO "TENTA OUTRO CAMINHO": Pula o ponto se perceber que ficou agarrado numa parede
        if (chegou || inimigo.estadoIA.contagemPreso >= 2) {
            indice = (indice + 1) % static_cast<int>(rota.size());
            inimigo.estadoIA.contagemPreso = 0; 
        }
    }

    inline void persegueJogador(TanqueInimigo& inimigo, float velocidade, float distanciaPreferida) {
        float dx = tanque.x - inimigo.x, dy = tanque.y - inimigo.y;
        float distancia = std::sqrt(dx * dx + dy * dy);
        if (distancia > distanciaPreferida + 2.0f) {
            moveEmDirecao(inimigo, tanque.x, tanque.y, velocidade, false);
        } else if (distancia < distanciaPreferida - 3.0f && distancia > 0.001f) {
            float destinoX = inimigo.x - (dx / distancia) * 5.0f;
            float destinoY = inimigo.y - (dy / distancia) * 5.0f;
            moveEmDirecao(inimigo, destinoX, destinoY, velocidade * 0.75f, false);
        }
    }

    inline void disparaSeAlinhado(TanqueInimigo& inimigo, time_t& ultimoTiro, float intervaloTiro, int corMunicao, float velocidadeTiro, float alcanceTiro, float toleranciaAlinhamento = 5.0f) {
        float direcaoJogador = direcaoParaAlvo(inimigo.x, inimigo.y, tanque.x, tanque.y);
        giraCanhaoSuavemente(inimigo, direcaoJogador, 7.0f);

        if (std::abs(diferencaAngular(direcaoJogador, inimigo.direcaoCanhao)) > toleranciaAlinhamento) return;

        time_t agora = time(nullptr);
        if (agora - ultimoTiro < intervaloTiro) return;

        BombaInimiga bomba{};
        bomba.tiroAtivo = true; bomba.colidiu = false; bomba.zInicial = 1.0f;
        bomba.velocidadeTiro = velocidadeTiro; bomba.alcanceTiro = alcanceTiro;
        bomba.direcaoTiro = calcularDirecaoDisparo(inimigo.x, inimigo.y, tanque.x, tanque.y);
        bomba.corMunicao = corMunicao; bomba.disparoChefao = false;

        float radianos = (90.0f + bomba.direcaoTiro) * PI / 180.0f;
        bomba.xInicial = inimigo.x + 2.0f * std::cos(radianos);
        bomba.yInicial = inimigo.y + 2.0f * std::sin(radianos);

        balasInimigas.push_back(bomba);
        ultimoTiro = agora;
    }

    inline void buscaUltimaPosicao(TanqueInimigo& inimigo, EstadoCombateIA& estado, float velocidade) {
        bool chegou = moveEmDirecao(inimigo, estado.ultimoXVisto, estado.ultimoYVisto, velocidade, false);
        float direcaoBase = direcaoParaAlvo(inimigo.x, inimigo.y, estado.ultimoXVisto, estado.ultimoYVisto);
        if (chegou) {
            estado.faseVarredura += 0.06f;
            float oscilacao = 40.0f * std::sin(estado.faseVarredura);
            giraCanhaoSuavemente(inimigo, normalizaAngulo(direcaoBase + oscilacao), 4.0f);
        } else {
            giraCanhaoSuavemente(inimigo, direcaoBase, 5.0f);
        }
    }

    inline void atualizaEstadoCombate(TanqueInimigo& inimigo, EstadoCombateIA& estado, float alcanceVisao, float aberturaVisao, float alcancePerseguicao, float tempoMaximoBusca) {
        time_t agora = time(nullptr);
        
        // Verifica a cada 1 segundo se o tanque está andando mesmo ou preso escorregando numa parede
        if (agora - estado.tempoUltimaChecagem >= 1) {
            float dx = inimigo.x - estado.xChecagemAnterior;
            float dy = inimigo.y - estado.yChecagemAnterior;
            if (std::sqrt(dx*dx + dy*dy) < 1.0f) estado.contagemPreso++;
            else estado.contagemPreso = 0;
            
            estado.xChecagemAnterior = inimigo.x;
            estado.yChecagemAnterior = inimigo.y;
            estado.tempoUltimaChecagem = agora;
        }

        if (!estado.emCombate && !estado.emBusca) {
            if (jogadorNoCampoDeVisao(inimigo, alcanceVisao, aberturaVisao)) {
                estado.emCombate = true;
                estado.ultimoXVisto = tanque.x; estado.ultimoYVisto = tanque.y;
            }
        } else if (estado.emCombate) {
            if (aindaEnxergaJogador(inimigo, alcancePerseguicao)) {
                estado.ultimoXVisto = tanque.x; estado.ultimoYVisto = tanque.y;
            } else {
                estado.emCombate = false; estado.emBusca = true;
                estado.tempoPerdeuVisao = agora; estado.faseVarredura = 0.0f;
            }
        } else { 
            if (jogadorNoCampoDeVisao(inimigo, alcanceVisao, aberturaVisao) || aindaEnxergaJogador(inimigo, alcancePerseguicao)) {
                estado.emBusca = false; estado.emCombate = true;
                estado.ultimoXVisto = tanque.x; estado.ultimoYVisto = tanque.y;
            } else if (agora - estado.tempoPerdeuVisao >= tempoMaximoBusca || estado.contagemPreso >= 2) {
                estado.emBusca = false; estado.contagemPreso = 0;
            }
        }

        if (estado.emCombate) dispararAlertaGlobal(tanque.x, tanque.y);
    }

    inline bool respondeAlertaGlobal(TanqueInimigo& inimigo, EstadoCombateIA& estado, float raioResposta, float velocidade) {
        if (!alertaGlobalAtivo || time(nullptr) - alertaGlobalTempo > DURACAO_ALERTA_GLOBAL) {
            estado.respondendoAlerta = false; return false;
        }

        float dx = alertaGlobalX - inimigo.x, dy = alertaGlobalY - inimigo.y;
        if (dx * dx + dy * dy > raioResposta * raioResposta) {
            estado.respondendoAlerta = false; return false;
        }

        if (estado.contagemPreso >= 2) {
            estado.respondendoAlerta = false; estado.contagemPreso = 0;
            return false;
        }

        estado.respondendoAlerta = true;
        estado.ultimoXVisto = alertaGlobalX; estado.ultimoYVisto = alertaGlobalY;
        buscaUltimaPosicao(inimigo, estado, velocidade);
        return true;
    }
}
#endif // IA_COMUM_FASE2_H