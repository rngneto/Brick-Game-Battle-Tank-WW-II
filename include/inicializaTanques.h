#ifndef INICIALIZA_TANQUES_H
#define INICIALIZA_TANQUES_H

#include <vector>
#include <cstdlib>
#include "faseJogo.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueBigChico.h"
#include "gerenciaSpawn.h"

// ============================================================================
// DEFINIÇÕES OFICIAIS DE BALANCEAMENTO
// ============================================================================
const int VIDA_PADRAO_JOGADOR = 9;
const int VIDA_PADRAO_TIGER = 10;
const int VIDA_PADRAO_BIGCHICO = 10;
const int VIDA_PADRAO_INIMIGO_COMUM = 3; // Tiros para morrer

// Avisamos a fábrica que a dificuldade existe no main.cpp
extern int dificuldadeAtual;

// Mantido para compatibilidade total com o restante do código
const int VIDA_INICIAL_JOGADOR = VIDA_PADRAO_JOGADOR;

// Controle global para permitir que os chefões spawnem corretamente se o jogo reiniciar
inline bool chefoesPosicionadosFase2 = false; 

// ============================================================================
// TANQUE DO JOGADOR E CHEFÕES
// ============================================================================
inline Tanque tanque =
    {
        -20.0f, // x
        4.0f,   // y
        1.0f,   // xInicial
        4.0f,   // yInicial
        1.5f,   // velocidade
        0.0f,   // direcaoCanhao

        1.0f, // corpoR
        1.0f, // corpoG
        0.0f, // corpoB

        1.0f, // esteiraR
        0.0f, // esteiraG
        0.0f, // esteiraB

        1.0f, // canhaoR
        0.0f, // canhaoG
        0.0f, // canhaoB

        VIDA_PADRAO_JOGADOR, // vidaRestante
        true                 // vivo
};

inline Chefao tigerII =
    {
        -65.0f, // x (Fixado na lateral esquerda)
        25.0f,  // y (Parte superior da lateral)
        -65.0f, // xInicial
        25.0f,  // yInicial
        0.2f,   // velocidade
        180.0f, // direcaoCanhao

        1.0f, // corpoR
        1.0f, // corpoG
        0.0f, // corpoB

        1.0f, // esteiraR
        0.0f, // esteiraG
        0.0f, // esteiraB

        1.0f, // canhaoR
        0.0f, // canhaoG
        0.0f, // canhaoB

        VIDA_PADRAO_TIGER, // vidaRestante
        true               // vivo
};

inline BigChico bigChico =
    {
        -65.0f, // x (Fixado na mesma coluna X na lateral esquerda)
        -25.0f, // y (Parte inferior da lateral)
        -65.0f, // xInicial
        -25.0f, // yInicial
        0.15f,  // velocidade
        0.0f,   // direcaoCanhao
        0.0f,   // direcaoCorpo

        0.0f,  // corpoR
        0.57f, // corpoG
        0.0f,  // corpoB

        0.97f, // esteiraR
        0.76f, // esteiraG
        0.0f,  // esteiraB

        0.97f, // canhaoR
        0.76f, // canhaoG
        0.0f,  // canhaoB

        VIDA_PADRAO_BIGCHICO, // vidaRestante 
        VIDA_PADRAO_BIGCHICO, // vidaMaxima 
        true,                 // vivo
        false                 // controladoPeloJogador
};

// ============================================================================
// FUNÇÕES DE RESET PADRONIZADAS
// ============================================================================
inline void resetarJogador()
{
    tanque.vidaRestante = VIDA_PADRAO_JOGADOR;
    tanque.vivo = true;
    tanque.x = -20.0f;
    tanque.y = 4.0f;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;
}

inline void resetarChefaoTigerII()
{
    tigerII.vidaRestante = VIDA_PADRAO_TIGER;
    tigerII.vivo = true;
    tigerII.x = -65.0f;
    tigerII.y = 25.0f;
    tigerII.esferaChefao.x = tigerII.x;
    tigerII.esferaChefao.y = tigerII.y;
    
    // O SEGREDO ESTÁ AQUI: Destrava o reposicionamento para a Fase 2!
    chefoesPosicionadosFase2 = false;
}

inline void resetarBigChico()
{
    bigChico.vidaRestante = VIDA_PADRAO_BIGCHICO;
    bigChico.vidaMaxima = VIDA_PADRAO_BIGCHICO;
    bigChico.vivo = true;
    bigChico.x = -65.0f;
    bigChico.y = -25.0f;
    bigChico.esferaBigChico.x = bigChico.x;
    bigChico.esferaBigChico.y = bigChico.y;
}

// ============================================================================
// FÁBRICA E GERENCIAMENTO DE INIMIGOS
// ============================================================================
inline TanqueInimigo criarTanqueInimigo(TipoTanque tipo, float x, float y, float direcao)
{
    TanqueInimigo t{};
    t.tipo = tipo;
    t.x = x;
    t.y = y;
    t.xInicial = x;
    t.yInicial = y;
    t.direcaoCanhao = direcao;
    t.vivo = true;
    t.indiceRota = 0;
    t.ultimoTiro = 0;
    t.anguloAtual = 90.0f;
    t.direcaoCrescente = true;

    if (tipo == ALEMAO_COMUM)
    {
        t.velocidade = 0.2f;
        t.vidaRestante = VIDA_PADRAO_INIMIGO_COMUM;
        t.esfera.raio = 2.0f;
    }
    else if (tipo == ALEMAO_ELITE)
    {
        t.velocidade = 0.7f;
        t.vidaRestante = VIDA_PADRAO_INIMIGO_COMUM;
        t.esfera.raio = 2.0f * 1.3f;
    }
    else if (tipo == ITALIANO)
    {
        t.velocidade = 0.1f;
        t.vidaRestante = VIDA_PADRAO_INIMIGO_COMUM;
        t.esfera.raio = 2.0f;
    }
    else if (tipo == JAPONES)
    {
        t.velocidade = 0.1f;
        t.vidaRestante = VIDA_PADRAO_INIMIGO_COMUM;
        t.esfera.raio = 2.0f;
    }

    t.esfera.x = x;
    t.esfera.y = y;
    t.esfera.z = 1.0f;
    return t;
}

inline void inicializaListaInimigos()
{
    listaInimigos.clear();

    if (faseAtual == 1)
    {
        if (dificuldadeAtual == 1)
        {
            listaInimigos.push_back(criarTanqueInimigo(ALEMAO_COMUM, 2.0f, 10.2f, 180.0f));
            listaInimigos.push_back(criarTanqueInimigo(ALEMAO_ELITE, -5.0f, 10.2f, 180.0f));
            listaInimigos.push_back(criarTanqueInimigo(ITALIANO, 13.0f, 16.0f, 135.0f));
            listaInimigos.push_back(criarTanqueInimigo(JAPONES, 12.0f, 7.0f, 90.0f));
        }
        else
        {
            float cacapasX[6] = {-80.0f, 0.0f, 80.0f, -80.0f, 0.0f, 80.0f};
            float cacapasY[6] = {45.0f, 45.0f, 45.0f, -45.0f, -45.0f, -45.0f};

            int numInimigos = (dificuldadeAtual == 2) ? 6 : (dificuldadeAtual == 3) ? 8 : 12;
            TipoTanque todosTipos[4] = {ALEMAO_COMUM, ALEMAO_ELITE, ITALIANO, JAPONES};

            for (int i = 0; i < numInimigos; i++)
            {
                int sorteioCacapa = rand() % 6;
                TipoTanque tipoSorteado = todosTipos[rand() % 4];
                float direcaoAleatoria = static_cast<float>(rand() % 360);

                float espalhamentoX = ((rand() % 60) / 10.0f) - 3.0f;
                float espalhamentoY = ((rand() % 60) / 10.0f) - 3.0f;

                float posX = cacapasX[sorteioCacapa] + espalhamentoX;
                float posY = cacapasY[sorteioCacapa] + espalhamentoY;

                listaInimigos.push_back(criarTanqueInimigo(tipoSorteado, posX, posY, direcaoAleatoria));
            }
        }
    }
    else
    {
        auto spawnaSeguro = [](TipoTanque tipo, int quantidade)
        {
            for (int i = 0; i < quantidade; ++i)
            {
                float xSeguro = 0.0f, ySeguro = 0.0f;
                if (achaPosicaoAleatoriaSegura(xSeguro, ySeguro, listaInimigos))
                {
                    float direcaoAleatoria = static_cast<float>(rand() % 360);
                    listaInimigos.push_back(criarTanqueInimigo(tipo, xSeguro, ySeguro, direcaoAleatoria));
                }
            }
        };

        int qtdPorNacao = 1;
        if (dificuldadeAtual == 2)
            qtdPorNacao = 2;
        else if (dificuldadeAtual == 3)
            qtdPorNacao = 4;
        else if (dificuldadeAtual == 4)
            qtdPorNacao = 8;

        spawnaSeguro(ALEMAO_COMUM, qtdPorNacao);
        spawnaSeguro(ALEMAO_ELITE, qtdPorNacao);
        spawnaSeguro(ITALIANO, qtdPorNacao);
        spawnaSeguro(JAPONES, qtdPorNacao);
    }
}

inline void invocarReforcoAleatorio(TipoTanque tipo)
{
    float xSeguro, ySeguro;
    if (achaPosicaoAleatoriaSegura(xSeguro, ySeguro, listaInimigos))
    {
        listaInimigos.push_back(criarTanqueInimigo(tipo, xSeguro, ySeguro, rand() % 360));
    }
}

#endif // INICIALIZA_TANQUES_H