#ifndef IA_CHEFAO_H
#define IA_CHEFAO_H

#include <cmath>
#include <ctime>
#include <vector>

#include "dependencias.h"
#include "faseJogo.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueBigChico.h"
#include "tanqueJogador.h"
#include "gerenciaBomba.h"
#include "gerenciaColisao.h"

extern Chefao tigerII;
extern BigChico bigChico;
extern Tanque tanque;
extern std::vector<BombaInimiga> balasInimigas;

inline time_t ultimoTiroTiger = 0;
inline time_t ultimoTiroBigChico = 0;

inline float intervaloTiroTiger = 2.1f;
inline float intervaloTiroBigChico = 1.6f;

inline time_t ultimoTiroTigerNoJogador = 0;
inline float intervaloTiroTigerNoJogador = 2.3f;

inline bool direcaoLivreTiger = true;
inline bool direcaoLivreChico = true;

inline constexpr float VEL_DUELO_TIGER = 0.026f;
inline constexpr float VEL_DUELO_CHICO = 0.034f;
inline constexpr float VEL_LATERAL_TIGER = 0.017f;
inline constexpr float VEL_LATERAL_CHICO = 0.023f;

inline constexpr float VEL_VERTICAL_TIGER = 0.038f;
inline constexpr float VEL_VERTICAL_CHICO = 0.052f;
inline constexpr float VEL_HORIZONTAL_TIGER = 0.017f;
inline constexpr float VEL_HORIZONTAL_CHICO = 0.023f;

inline constexpr float VEL_PATRULHA_TIGER = 0.034f;
inline constexpr float VEL_PATRULHA_CHICO = 0.046f;

inline int normalizaDirecaoChefao(float direcao)
{
    int resultado = static_cast<int>(std::round(direcao)) % 360;
    if (resultado < 0) resultado += 360;
    return resultado;
}

inline int calculaDirecaoEntrePontosChefao(
    float origemX,
    float origemY,
    float destinoX,
    float destinoY)
{
    float deltaX = destinoX - origemX;
    float deltaY = destinoY - origemY;

    float anguloCartesiano = std::atan2(deltaY, deltaX) * 180.0f / static_cast<float>(M_PI);
    return normalizaDirecaoChefao(anguloCartesiano - 90.0f);
}

inline void calculaVetorDirecaoChefao(int direcao, float& vetorX, float& vetorY)
{
    float radianos = (90.0f + static_cast<float>(direcao)) *
                     static_cast<float>(M_PI) / 180.0f;

    vetorX = std::cos(radianos);
    vetorY = std::sin(radianos);
}

inline void criaTiroChefao(
    float origemX,
    float origemY,
    int direcao,
    int corMunicao,
    time_t agora,
    time_t& ultimoTiro,
    float intervaloTiro)
{
    float folgaAleatoria = ((static_cast<float>(rand() % 1000) / 1000.0f) - 0.5f) * (intervaloTiro * 0.3f);
    float intervaloComJitter = intervaloTiro + folgaAleatoria;

    if (agora - ultimoTiro < intervaloComJitter) return;

    float vetorX = 0.0f;
    float vetorY = 0.0f;
    calculaVetorDirecaoChefao(direcao, vetorX, vetorY);

    BombaInimiga bomba{};
    bomba.tiroAtivo = true;
    bomba.colidiu = false;

    bomba.xInicial = origemX + vetorX * 3.0f;
    bomba.yInicial = origemY + vetorY * 3.0f;
    bomba.zInicial = 1.0f;

    bomba.velocidadeTiro = 0.5f;
    bomba.alcanceTiro = 100.0f;
    bomba.direcaoTiro = normalizaDirecaoChefao(static_cast<float>(direcao));
    bomba.corMunicao = corMunicao;
    bomba.disparoChefao = true;

    balasInimigas.push_back(bomba);
    ultimoTiro = agora;
}

inline void atualizaDueloChefoesFase1(time_t agora)
{
    if (bigChico.vivo && tigerII.vivo)
    {
        bigChico.direcaoCanhao = 0.0f;
        tigerII.direcaoCanhao = 180.0f;

        static bool indoDireitaChico = true;
        static bool indoDireitaTiger = false;

        float tabelaInferior = -45.0f;
        float tabelaSuperior = 45.0f;

        float chicoYMin = tabelaInferior + bigChico.esferaBigChico.raio;
        float chicoYMax = -18.0f;

        if (direcaoLivreChico)
        {
            bigChico.y += VEL_DUELO_CHICO;
            if (bigChico.y >= chicoYMax) direcaoLivreChico = false;
        }
        else
        {
            bigChico.y -= VEL_DUELO_CHICO;
            if (bigChico.y <= chicoYMin) direcaoLivreChico = true;
        }

        float chicoXMin = -70.0f;
        float chicoXMax = -60.0f;

        if (indoDireitaChico)
        {
            bigChico.x += VEL_LATERAL_CHICO;
            if (bigChico.x >= chicoXMax) indoDireitaChico = false;
        }
        else
        {
            bigChico.x -= VEL_LATERAL_CHICO;
            if (bigChico.x <= chicoXMin) indoDireitaChico = true;
        }

        float tigerYMin = 18.0f;
        float tigerYMax = tabelaSuperior - tigerII.esferaChefao.raio;

        if (direcaoLivreTiger)
        {
            tigerII.y -= VEL_DUELO_TIGER;
            if (tigerII.y <= tigerYMin) direcaoLivreTiger = false;
        }
        else
        {
            tigerII.y += VEL_DUELO_TIGER;
            if (tigerII.y >= tigerYMax) direcaoLivreTiger = true;
        }

        float tigerXMin = -70.0f;
        float tigerXMax = -60.0f;

        if (indoDireitaTiger)
        {
            tigerII.x += VEL_LATERAL_TIGER;
            if (tigerII.x >= tigerXMax) indoDireitaTiger = false;
        }
        else
        {
            tigerII.x -= VEL_LATERAL_TIGER;
            if (tigerII.x <= tigerXMin) indoDireitaTiger = true;
        }

        criaTiroChefao(
            bigChico.x,
            bigChico.y,
            0,
            1,
            agora,
            ultimoTiroBigChico,
            intervaloTiroBigChico);

        criaTiroChefao(
            tigerII.x,
            tigerII.y,
            180,
            2,
            agora,
            ultimoTiroTiger,
            intervaloTiroTiger);
    }
}

// ============================================================================
// FASE 2: DUELO NO CAMPO
// ============================================================================
extern bool chefoesPosicionadosFase2; // Puxa do inicializaTanques.h

inline void posicionaChefoesNaEsquerdaFase2()
{
    // Executa somente uma vez ao entrar na fase 2, mas é resetado no Novo Jogo!
    if (chefoesPosicionadosFase2) return;

    bigChico.x = -125.0f;
    bigChico.y = -25.0f;
    bigChico.xInicial = bigChico.x;
    bigChico.yInicial = bigChico.y;

    tigerII.x = -125.0f;
    tigerII.y = 25.0f;
    tigerII.xInicial = tigerII.x;
    tigerII.yInicial = tigerII.y;

    bigChico.esferaBigChico.x = bigChico.x;
    bigChico.esferaBigChico.y = bigChico.y;
    tigerII.esferaChefao.x = tigerII.x;
    tigerII.esferaChefao.y = tigerII.y;

    ultimoTiroBigChico = 0;
    ultimoTiroTiger = 0;

    chefoesPosicionadosFase2 = true;
}

inline void movimentaChefoesFase2()
{
    constexpr float chicoYMin = -40.0f;
    constexpr float chicoYMax = -10.0f;
    constexpr float tigerYMin = 10.0f;
    constexpr float tigerYMax = 40.0f;

    constexpr float xMin = -130.0f;
    constexpr float xMax = -120.0f;

    static bool chicoSubindo = true;
    static bool tigerSubindo = false;
    static bool chicoIndoDireita = true;
    static bool tigerIndoDireita = false;

    if (chicoSubindo)
    {
        bigChico.y += VEL_VERTICAL_CHICO;
        if (bigChico.y >= chicoYMax) chicoSubindo = false;
    }
    else
    {
        bigChico.y -= VEL_VERTICAL_CHICO;
        if (bigChico.y <= chicoYMin) chicoSubindo = true;
    }

    if (tigerSubindo)
    {
        tigerII.y += VEL_VERTICAL_TIGER;
        if (tigerII.y >= tigerYMax) tigerSubindo = false;
    }
    else
    {
        tigerII.y -= VEL_VERTICAL_TIGER;
        if (tigerII.y <= tigerYMin) tigerSubindo = true;
    }

    if (chicoIndoDireita)
    {
        bigChico.x += VEL_HORIZONTAL_CHICO;
        if (bigChico.x >= xMax) chicoIndoDireita = false;
    }
    else
    {
        bigChico.x -= VEL_HORIZONTAL_CHICO;
        if (bigChico.x <= xMin) chicoIndoDireita = true;
    }

    if (tigerIndoDireita)
    {
        tigerII.x += VEL_HORIZONTAL_TIGER;
        if (tigerII.x >= xMax) tigerIndoDireita = false;
    }
    else
    {
        tigerII.x -= VEL_HORIZONTAL_TIGER;
        if (tigerII.x <= xMin) tigerIndoDireita = true;
    }

    bigChico.esferaBigChico.x = bigChico.x;
    bigChico.esferaBigChico.y = bigChico.y;
    tigerII.esferaChefao.x = tigerII.x;
    tigerII.esferaChefao.y = tigerII.y;
}

inline void atualizaDueloChefoesFase2(time_t agora)
{
    if (!(bigChico.vivo && tigerII.vivo)) return;

    posicionaChefoesNaEsquerdaFase2();
    movimentaChefoesFase2();

    int direcaoChico = calculaDirecaoEntrePontosChefao(
        bigChico.x,
        bigChico.y,
        tigerII.x,
        tigerII.y);

    int direcaoTiger = calculaDirecaoEntrePontosChefao(
        tigerII.x,
        tigerII.y,
        bigChico.x,
        bigChico.y);

    bigChico.direcaoCanhao = static_cast<float>(direcaoChico);
    tigerII.direcaoCanhao = static_cast<float>(direcaoTiger);

    criaTiroChefao(
        bigChico.x,
        bigChico.y,
        direcaoChico,
        1,
        agora,
        ultimoTiroBigChico,
        intervaloTiroBigChico);

    criaTiroChefao(
        tigerII.x,
        tigerII.y,
        direcaoTiger,
        2,
        agora,
        ultimoTiroTiger,
        intervaloTiroTiger);
}

inline void atualizaPatrulhaChefaoSobrevivente()
{
    if (faseAtual == 1)
    {
        if (bigChico.vivo && !tigerII.vivo)
        {
            if (direcaoLivreChico)
            {
                bigChico.x += VEL_PATRULHA_CHICO;
                bigChico.direcaoCanhao = 270.0f;

                if (bigChico.x >= 22.0f)
                    direcaoLivreChico = false;
            }
            else
            {
                bigChico.x -= VEL_PATRULHA_CHICO;
                bigChico.direcaoCanhao = 90.0f;

                if (bigChico.x <= -22.0f)
                    direcaoLivreChico = true;
            }

            bigChico.esferaBigChico.x = bigChico.x;
            bigChico.esferaBigChico.y = bigChico.y;
        }
        else if (tigerII.vivo && !bigChico.vivo)
        {
            if (direcaoLivreTiger)
            {
                tigerII.x += VEL_PATRULHA_TIGER;
                tigerII.direcaoCanhao = 270.0f;

                if (tigerII.x >= 22.0f)
                    direcaoLivreTiger = false;
            }
            else
            {
                tigerII.x -= VEL_PATRULHA_TIGER;
                tigerII.direcaoCanhao = 90.0f;

                if (tigerII.x <= -22.0f)
                    direcaoLivreTiger = true;
            }

            tigerII.esferaChefao.x = tigerII.x;
            tigerII.esferaChefao.y = tigerII.y;
        }

        return;
    }

    const float xPatrulhaExterna = -125.0f;
    const float yMinPatrulha = -48.0f;
    const float yMaxPatrulha = 48.0f;

    if (bigChico.vivo && !tigerII.vivo)
    {
        bigChico.x = xPatrulhaExterna;

        if (direcaoLivreChico)
        {
            bigChico.y += VEL_PATRULHA_CHICO;
            bigChico.direcaoCanhao = 0.0f;

            if (bigChico.y >= yMaxPatrulha)
            {
                bigChico.y = yMaxPatrulha;
                direcaoLivreChico = false;
            }
        }
        else
        {
            bigChico.y -= VEL_PATRULHA_CHICO;
            bigChico.direcaoCanhao = 180.0f;

            if (bigChico.y <= yMinPatrulha)
            {
                bigChico.y = yMinPatrulha;
                direcaoLivreChico = true;
            }
        }

        bigChico.esferaBigChico.x = bigChico.x;
        bigChico.esferaBigChico.y = bigChico.y;
    }
    else if (tigerII.vivo && !bigChico.vivo)
    {
        tigerII.x = xPatrulhaExterna;

        if (direcaoLivreTiger)
        {
            tigerII.y += VEL_PATRULHA_TIGER;
            tigerII.direcaoCanhao = 0.0f;

            if (tigerII.y >= yMaxPatrulha)
            {
                tigerII.y = yMaxPatrulha;
                direcaoLivreTiger = false;
            }
        }
        else
        {
            tigerII.y -= VEL_PATRULHA_TIGER;
            tigerII.direcaoCanhao = 180.0f;

            if (tigerII.y <= yMinPatrulha)
            {
                tigerII.y = yMinPatrulha;
                direcaoLivreTiger = true;
            }
        }

        tigerII.esferaChefao.x = tigerII.x;
        tigerII.esferaChefao.y = tigerII.y;
    }
}

inline void atualizaTigerAtiraNoJogador(time_t agora)
{
    if (!(tigerII.vivo && !bigChico.vivo)) return;
    if (!tanque.vivo) return;

    int direcaoParaJogador = calculaDirecaoEntrePontosChefao(
        tigerII.x,
        tigerII.y,
        tanque.x,
        tanque.y);

    tigerII.direcaoCanhao = static_cast<float>(direcaoParaJogador);

    criaTiroChefao(
        tigerII.x,
        tigerII.y,
        direcaoParaJogador,
        2,
        agora,
        ultimoTiroTigerNoJogador,
        intervaloTiroTigerNoJogador);
}

inline void atualizaDueloChefoes()
{
    time_t agora = time(NULL);

    if (faseAtual == 1)
    {
        atualizaDueloChefoesFase1(agora);
    }
    else
    {
        atualizaDueloChefoesFase2(agora);
    }

    atualizaPatrulhaChefaoSobrevivente();
    atualizaTigerAtiraNoJogador(agora);
}

#endif // IA_CHEFAO_H