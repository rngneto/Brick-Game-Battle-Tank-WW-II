#ifndef RENDERIZA_MUNICAO_H
#define RENDERIZA_MUNICAO_H

#include <vector>
#include "gerenciaBomba.h"

// Protótipos das funções de munição e depuração de projéteis
void municao(float x, float y, float direcao, int tipo1, int tipo2);
void desenharEsferaEnvolventeBomba(const EsferaEnvolvente& e);

// Desenha e sincroniza as bombas do jogador
void renderMunicaoPlayer(std::vector<Bomba>& balas, bool youDied, bool exibeEsferasDepuracao)
{
    for (size_t i = 0; i < balas.size(); ++i)
    {
        if (balas[i].tiroAtivo && !youDied)
        {
            // Sincroniza a esfera física milimetricamente
            balas[i].esferaBomba.x = balas[i].xInicial;
            balas[i].esferaBomba.y = balas[i].yInicial;
            balas[i].esferaBomba.z = balas[i].zInicial;
            balas[i].esferaBomba.raio = 0.6f;

            municao(balas[i].xInicial, balas[i].yInicial, balas[i].direcaoTiro, 1, balas[i].corMunicao);

            if (exibeEsferasDepuracao)
            {
                desenharEsferaEnvolventeBomba(balas[i].esferaBomba);
            }
        }
    }
}

// Desenha e sincroniza as bombas enviadas pelas IAs
inline void renderMunicaoInimiga(std::vector<BombaInimiga>& balasInimigas, bool exibeEsferasDepuracao)
{
    for (size_t i = 0; i < balasInimigas.size(); ++i)
    {
        if (balasInimigas[i].tiroAtivo)
        {
            // Sincroniza a esfera física milimetricamente
            balasInimigas[i].esferaBomba.x = balasInimigas[i].xInicial;
            balasInimigas[i].esferaBomba.y = balasInimigas[i].yInicial;
            balasInimigas[i].esferaBomba.z = balasInimigas[i].zInicial;
            balasInimigas[i].esferaBomba.raio = 0.6f;

            municao(balasInimigas[i].xInicial, balasInimigas[i].yInicial, balasInimigas[i].direcaoTiro, 2, balasInimigas[i].corMunicao);

            if (exibeEsferasDepuracao)
            {
                desenharEsferaEnvolventeBomba(balasInimigas[i].esferaBomba);
            }
        }
    }
}

#endif // RENDERIZA_MUNICAO_H