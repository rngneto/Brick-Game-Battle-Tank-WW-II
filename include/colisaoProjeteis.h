#ifndef COLISAO_PROJETEIS_H
#define COLISAO_PROJETEIS_H

#include "colisaoConstantes.h"
#include "fisicaDeteccao.h"
#include "gerenciaAudio.h"
#include "gerenciaBlocosTetris.h"
#include "renderizaAvioes.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

class AudioManager;
extern AudioManager audioManager;

inline void aplicarRicochete(BombaInimiga& bomba, int anguloDesvio) {
    bomba.velocidadeTiro *= 1.20f; 
    bomba.direcaoTiro = (bomba.direcaoTiro + anguloDesvio) % 360;

    float rad = (90.0f + bomba.direcaoTiro) * M_PI / 180.0f;
    bomba.xInicial += std::cos(rad) * OFFSET_RICOCHETE;
    bomba.yInicial += std::sin(rad) * OFFSET_RICOCHETE;

    std::cout << "RICOCHETE INIMIGO! Bala desviada em " << anguloDesvio << " graus!" << std::endl;
}

inline void verificaColisoesBombaVsInimigos(Bomba& bomba, Chefao& tigerII) {
    if (bomba.colidiu || !bomba.tiroAtivo) return;

    for (auto& inimigo : listaInimigos) {
        if (inimigo.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, inimigo.esfera)) {
            inimigo.vidaRestante--;
            bomba.colidiu = true; 
            bomba.tiroAtivo = false;
            
            if (inimigo.vidaRestante <= 0) {
                inimigo.vivo = false;
                inimigo.x = COORDENADA_MORTE; 
                inimigo.y = COORDENADA_MORTE;
                
                AudioEvent som = TRACK6;
                if(inimigo.tipo == ITALIANO) som = TRACK5;
                if(inimigo.tipo == JAPONES) som = TRACK7;
                audioManager.playAudio(som);
            } else {
                inimigo.x -= 1.0f; // Recuo ao tomar tiro
            }
            return; 
        }
    }

    if (tigerII.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, tigerII.esferaChefao)) {
        tigerII.vidaRestante--;
        bomba.colidiu = true; 
        bomba.tiroAtivo = false;
        if (tigerII.vidaRestante <= 0) {
            tigerII.vivo = false;
            tigerII.x = COORDENADA_MORTE; 
            tigerII.y = COORDENADA_MORTE;
            audioManager.playAudio(TRACK1);
        } else {
            tigerII.esferaChefao.x = tigerII.x;
            tigerII.esferaChefao.y = tigerII.y;
        }
    }
}

inline void verificaColisoesBombaInimigosVsTanqueBR(BombaInimiga& bomba, Tanque& tanque) {
    if (bomba.colidiu || !bomba.tiroAtivo) return;

    if (FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, tanque.esfera)) {
        std::cout << "[DEBUG_BALA] Colisão detectada! Bala inimiga ID na cord (X:" << bomba.xInicial << ", Y:" << bomba.yInicial << ") bateu no Tanque BR." << std::endl;

        if (tanque.vidaRestante > 0) {
            bomba.colidiu = true;
            bomba.tiroAtivo = false;

            // Se o tanque estiver invencível, a bala some mas NÃO tira vida
            if (tanque.tempoInvencivel > 0.0f) {
                std::cout << "[DEBUG_BALA] BLOQUEADO! Tanque está invencível (Tempo Restante: " << tanque.tempoInvencivel << "s). Nenhuma vida perdida." << std::endl;
                return; 
            }

            tanque.vidaRestante--;
            tanque.x -= 0.5f; 
            tanque.y -= 0.5f;
            
            std::cout << "[DEBUG_BALA] ⚠️ TOMOU TIRO! Vida restante do Tanque BR: " << tanque.vidaRestante << std::endl;

            if (tanque.vidaRestante > 0) audioManager.playAudio(TRACK4);
        }
        if (tanque.vidaRestante <= 0) {
            tanque.x = COORDENADA_MORTE; 
            tanque.y = COORDENADA_MORTE;
            tanque.vivo = false;
            std::cout << "[DEBUG_BALA] 💀 TANQUE DESTRUIDO POR TIRO INIMIGO!" << std::endl;
            audioManager.playAudio(TRACK8);
        }
    }
}

inline void verificaColisoesBombaInimigosVsInimigos(BombaInimiga& bomba, Chefao& tigerII) {
    if (!bomba.tiroAtivo || bomba.colidiu) return;

    for (auto& inimigo : listaInimigos) {
        if (inimigo.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, inimigo.esfera)) {
            float diffAngulo = std::abs((float)bomba.direcaoTiro - inimigo.direcaoCanhao);
            if (diffAngulo > 5.0f && diffAngulo < 355.0f) { 
                int anguloRicochete = 45;
                if(inimigo.tipo == ITALIANO) anguloRicochete = 60;
                if(inimigo.tipo == JAPONES) anguloRicochete = 30;
                
                aplicarRicochete(bomba, anguloRicochete); 
                return; 
            }
        }
    }

    if (tigerII.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, tigerII.esferaChefao)) {
        float diffAngulo = std::abs((float)bomba.direcaoTiro - tigerII.direcaoCanhao);
        if (diffAngulo > 5.0f && diffAngulo < 355.0f) { aplicarRicochete(bomba, 90); return; }
    }
}

inline void verificaColisoesBombaInimigosVsBombaInimigos(std::vector<BombaInimiga>& vetorBalasInimigas) {
    for (size_t i = 0; i < vetorBalasInimigas.size(); ++i) {
        if (!vetorBalasInimigas[i].tiroAtivo || vetorBalasInimigas[i].colidiu) continue;

        for (size_t j = i + 1; j < vetorBalasInimigas.size(); ++j) {
            if (!vetorBalasInimigas[j].tiroAtivo || vetorBalasInimigas[j].colidiu) continue;

            if (FisicaDeteccao::checarEsferaEsferaBool(vetorBalasInimigas[i].esferaBomba, vetorBalasInimigas[j].esferaBomba)) {
                vetorBalasInimigas[i].direcaoTiro = (vetorBalasInimigas[i].direcaoTiro + 180) % 360;
                vetorBalasInimigas[j].direcaoTiro = (vetorBalasInimigas[j].direcaoTiro + 180) % 360;

                float radI = (90.0f + vetorBalasInimigas[i].direcaoTiro) * M_PI / 180.0f;
                vetorBalasInimigas[i].xInicial += std::cos(radI) * OFFSET_BALA_VS_BALA;
                vetorBalasInimigas[i].yInicial += std::sin(radI) * OFFSET_BALA_VS_BALA;

                float radJ = (90.0f + vetorBalasInimigas[j].direcaoTiro) * M_PI / 180.0f;
                vetorBalasInimigas[j].xInicial += std::cos(radJ) * OFFSET_BALA_VS_BALA;
                vetorBalasInimigas[j].yInicial += std::sin(radJ) * OFFSET_BALA_VS_BALA;
            }
        }
    }
}

inline void verificaColisoesBombaPlayerVsBombaInimigos(std::vector<Bomba>& vetorBalas, std::vector<BombaInimiga>& vetorBalasInimigas) {
    for (size_t i = 0; i < vetorBalas.size(); ++i) {
        if (!vetorBalas[i].tiroAtivo || vetorBalas[i].colidiu) continue;

        for (size_t j = 0; j < vetorBalasInimigas.size(); ++j) {
            if (!vetorBalasInimigas[j].tiroAtivo || vetorBalasInimigas[j].colidiu) continue;

            if (FisicaDeteccao::checarEsferaEsferaBool(vetorBalas[i].esferaBomba, vetorBalasInimigas[j].esferaBomba)) {
                vetorBalas[i].direcaoTiro = (vetorBalas[i].direcaoTiro + 20) % 360;
                if (vetorBalas[i].direcaoTiro < 0) vetorBalas[i].direcaoTiro += 360;

                vetorBalasInimigas[j].direcaoTiro = (vetorBalasInimigas[j].direcaoTiro - 20) % 360;
                if (vetorBalasInimigas[j].direcaoTiro < 0) vetorBalasInimigas[j].direcaoTiro += 360;

                float radPlayer = (90.0f + vetorBalas[i].direcaoTiro) * M_PI / 180.0f;
                vetorBalas[i].xInicial += std::cos(radPlayer) * OFFSET_BALA_VS_BALA;
                vetorBalas[i].yInicial += std::sin(radPlayer) * OFFSET_BALA_VS_BALA;

                float radInimigo = (90.0f + vetorBalasInimigas[j].direcaoTiro) * M_PI / 180.0f;
                vetorBalasInimigas[j].xInicial += std::cos(radInimigo) * OFFSET_BALA_VS_BALA;
                vetorBalasInimigas[j].yInicial += std::sin(radInimigo) * OFFSET_BALA_VS_BALA;
            }
        }
    }
}

template <typename T>
void verificaColisaoBalasVsBlocosTetris(std::vector<T>& listaBalas) {
    for (size_t i = 0; i < listaBalas.size(); ++i) {
        if (!listaBalas[i].tiroAtivo || listaBalas[i].colidiu) continue;

        for (size_t j = 0; j < colisoresCenario.size(); ++j) {
            if (!colisoresCenario[j].ativo) continue;

            if (listaBalas[i].xInicial >= colisoresCenario[j].xMin && listaBalas[i].xInicial <= colisoresCenario[j].xMax &&
                listaBalas[i].yInicial >= colisoresCenario[j].yMin && listaBalas[i].yInicial <= colisoresCenario[j].yMax) {
                
                listaBalas[i].colidiu = true;
                listaBalas[i].tiroAtivo = false;

                int danoDoTiro = (listaBalas[i].corMunicao == 2) ? 2 : 1;
                colisoresCenario[j].vida -= danoDoTiro;

                if (colisoresCenario[j].vida <= 0) colisoresCenario[j].ativo = false;
                break;
            }
        }

        if (!listaBalas[i].tiroAtivo || !alemaoCaiuNoChao) continue;

        float raioPontoAviaoQuadrado = 0.6f * 0.6f;
        for (size_t k = 0; k < gradeColisaoAviao.size(); ++k) {
            float dx = listaBalas[i].xInicial - gradeColisaoAviao[k].x;
            float dy = listaBalas[i].yInicial - gradeColisaoAviao[k].y;

            if ((dx * dx + dy * dy) <= raioPontoAviaoQuadrado) {
                listaBalas[i].colidiu = true;
                listaBalas[i].tiroAtivo = false;
                break;
            }
        }
    }
}

inline void verificaColisoesChefesVsChefes(BombaInimiga& bomba, Chefao& tigerII, BigChico& bigChico) {
    if (bomba.colidiu || !bomba.tiroAtivo) return;

    if (bomba.corMunicao == 1 && tigerII.vidaRestante > 0) {
        if (FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, tigerII.esferaChefao)) {
            tigerII.vidaRestante -= 1;
            bomba.colidiu = true;
            bomba.tiroAtivo = false;

            if (tigerII.vidaRestante <= 0) {
                tigerII.vivo = false;
                tigerII.x = COORDENADA_MORTE;
                tigerII.y = COORDENADA_MORTE;
                audioManager.playAudio(TRACK1);
            } else {
                tigerII.esferaChefao.x = tigerII.x;
                tigerII.esferaChefao.y = tigerII.y;
            }
            return;
        }
    }

    if (bomba.corMunicao == 2 && bigChico.vidaRestante > 0) {
        EsferaEnvolvente esferaChico;
        esferaChico.x = bigChico.x;
        esferaChico.y = bigChico.y;
        esferaChico.z = 1.0f;
        esferaChico.raio = bigChico.esferaBigChico.raio;

        if (FisicaDeteccao::checarEsferaEsferaBool(bomba.esferaBomba, esferaChico)) {
            constexpr int DANO_TIRO_TIGER = 2;
            bigChico.vidaRestante -= DANO_TIRO_TIGER;
            bomba.colidiu = true;
            bomba.tiroAtivo = false;

            if (bigChico.vidaRestante <= 0) {
                bigChico.vivo = false;
                bigChico.x = COORDENADA_MORTE;
                bigChico.y = COORDENADA_MORTE;
                audioManager.playAudio(TRACK1);
            } else {
                bigChico.esferaBigChico.x = bigChico.x;
                bigChico.esferaBigChico.y = bigChico.y;
            }
            return;
        }
    }
}

inline void verificarColisaoTanqueVsBlocosTetris(Tanque& tanque) {
    float raioTanque = 1.0f;

    for (size_t j = 0; j < colisoresCenario.size(); ++j) {
        if (!colisoresCenario[j].ativo) continue; 

        bool colidiuX = (tanque.x + raioTanque >= colisoresCenario[j].xMin) && (colisoresCenario[j].xMax >= tanque.x - raioTanque);
        bool colidiuY = (tanque.y + raioTanque >= colisoresCenario[j].yMin) && (colisoresCenario[j].yMax >= tanque.y - raioTanque);

        if (colidiuX && colidiuY) {
            float centroCuboX = (colisoresCenario[j].xMin + colisoresCenario[j].xMax) / 2.0f;
            float centroCuboY = (colisoresCenario[j].yMin + colisoresCenario[j].yMax) / 2.0f;
            tanque.x += (tanque.x < centroCuboX) ? -0.1f : 0.1f;
            tanque.y += (tanque.y < centroCuboY) ? -0.1f : 0.1f;
            break;
        }
    }

    if (alemaoCaiuNoChao) {
        float distanciaMinimaQuadrada = (raioTanque + 0.7f) * (raioTanque + 0.7f);
        for (size_t k = 0; k < gradeColisaoAviao.size(); ++k) {
            float dx = tanque.x - gradeColisaoAviao[k].x;
            float dy = tanque.y - gradeColisaoAviao[k].y;

            if ((dx * dx + dy * dy) < distanciaMinimaQuadrada) {
                tanque.x += (tanque.x < gradeColisaoAviao[k].x) ? -0.1f : 0.1f;
                tanque.y += (tanque.y < gradeColisaoAviao[k].y) ? -0.1f : 0.1f;
                break;
            }
        }
    }
}

#endif // COLISAO_PROJETEIS_H