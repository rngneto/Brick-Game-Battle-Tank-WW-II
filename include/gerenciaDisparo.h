#ifndef GERENCIA_DISPARO_H
#define GERENCIA_DISPARO_H

#include <cmath>
#include <vector>
#include "gerenciaBomba.h"
#include "dependencias.h"

extern std::vector<Bomba> balas;
extern std::vector<BombaInimiga> balasInimigas;

inline void tiroDeCanhao(int value)
{
    // ========================================================================
    // REDUÇÃO DO TEMPO DE INVENCIBILIDADE DO JOGADOR (3 Segundos)[cite: 18]
    // ========================================================================
    if (tanque.tempoInvencivel > 0.0f)
    {
        tanque.tempoInvencivel -= 0.02f; // Decrementa com base no intervalo do timer (20ms)[cite: 18]
        if (tanque.tempoInvencivel < 0.0f)
        {
            tanque.tempoInvencivel = 0.0f;
        }
    }
    
    for (size_t i = 0; i < balas.size(); ++i)
    {
        if (balas[i].tiroAtivo)
        {
            // CORREÇÃO: Usar 90.0f + direcaoTiro inverte o eixo horizontal
            // sem quebrar o alinhamento vertical de Cima e Baixo[cite: 18]
            float anguloCorrigido = 90.0f + balas[i].direcaoTiro;
            float radianos = anguloCorrigido * M_PI / 180.0f;

            balas[i].xInicial += balas[i].velocidadeTiro * cos(radianos);
            balas[i].yInicial += balas[i].velocidadeTiro * sin(radianos);
            balas[i].alcanceTiro -= balas[i].velocidadeTiro;

            if (balas[i].alcanceTiro <= 0.0)
            {
                balas[i].tiroAtivo = false;
            }
        }
    }

    for (size_t i = 0; i < balasInimigas.size(); ++i)
    {
        if (balasInimigas[i].tiroAtivo)
        {
            // SE O JOGADOR ESTIVER NOS 3 SEGUNDOS DE INVENCIBILIDADE, DESLIGA/DESATIVA OS TIROS INIMIGOS
            if (tanque.tempoInvencivel > 0.0f)
            {
                balasInimigas[i].tiroAtivo = false;
                continue;
            }

            // Aplica a mesma correção geométrica para os tiros dos inimigos[cite: 18]
            float anguloCorrigidoInimigo = 90.0f + balasInimigas[i].direcaoTiro;
            float radianosInimigo = anguloCorrigidoInimigo * M_PI / 180.0f;

            balasInimigas[i].xInicial += balasInimigas[i].velocidadeTiro * cos(radianosInimigo);
            balasInimigas[i].yInicial += balasInimigas[i].velocidadeTiro * sin(radianosInimigo);
            balasInimigas[i].alcanceTiro -= balasInimigas[i].velocidadeTiro;

            if (balasInimigas[i].alcanceTiro <= 0.0)
            {
                balasInimigas[i].tiroAtivo = false;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(20, tiroDeCanhao, 0);
}

#endif // GERENCIA_DISPARO_H