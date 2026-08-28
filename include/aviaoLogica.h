#ifndef AVIAO_LOGICA_H
#define AVIAO_LOGICA_H

#include <cmath>
#include <cstdlib>
#include "dependencias.h"
#include "aviaoColisao.h"
#include "aviaoGeometria.h"
#include "aviaoVariaveisGlobais.h"
#include "tanqueChefaoAlemanha.h"

extern Chefao tigerII;
extern bool exibeEsferasDepuracao;

inline void sorteiaNovaRota() {
    if (alemaoCaiuNoChao) return;

    // GATILHO: Dispara a queda apenas quando o Tiger II for destruído
    if (!tigerII.vivo) {
        quedaFinalIniciada = true;
        
        aviaoX = 28.0f; 
        aviaoY = 19.25f;
        aviaoZ = 6.0f;

        dirX = -0.80f; 
        dirY = -0.51f;
        
        anguloVoo = (std::atan2(dirY, dirX) * 180.0f / M_PI) - 90.0f;
        
        tirosAereos.clear();
        tempoZigZag = 0.0f;
        emVoo = true;
        colisaoCadastrada = false;
        brasilTerminouPassadaAtual = false;
        return;
    }

    int rota = std::rand() % 4;

    switch (rota) {
    case 0:
        aviaoX = -50.0f; aviaoY = 10.0f;
        dirX = 1.0f; dirY = 0.0f;
        break;
    case 1:
        aviaoX = -45.0f; aviaoY = 35.0f;
        dirX = 0.707f; dirY = -0.707f;
        break;
    case 2:
        aviaoX = -45.0f; aviaoY = -25.0f;
        dirX = 0.707f; dirY = 0.707f;
        break;
    case 3:
        aviaoX = 10.0f; aviaoY = 40.0f;
        dirX = 0.0f; dirY = -1.0f;
        break;
    }

    aviaoZ = 6.0f;
    anguloVoo = (std::atan2(dirY, dirX) * 180.0f / M_PI) - 90.0f;
    tirosAereos.clear();
    tempoZigZag = 0.0f;
    emVoo = true;
}

inline void processaERenderizaAlemao() {
    if (alemaoCaiuNoChao) {
        glPushMatrix();
            glTranslatef(alemaoCaidoX, alemaoCaidoY, 0.0f);
            glRotatef(anguloVoo, 0.0f, 0.0f, 1.0f);
            desenhaGeometriaAviaoAlemao(true, true);
        glPopMatrix();

        if (exibeEsferasDepuracao || exibeWireframeColisao) {
            desenhaWireframeAviaoAlemao();
        }
        return;
    }

    if (!emVoo) return;

    float perpX = -dirY;
    float perpY = dirX;

    if (quedaFinalIniciada) {
        float progressoQueda = (28.0f - aviaoX) / 42.0f;
        if (progressoQueda < 0.0f) progressoQueda = 0.0f;
        if (progressoQueda > 1.0f) progressoQueda = 1.0f;

        aviaoZ = 6.0f - (progressoQueda * 6.0f);

        if (aviaoZ <= 0.01f || aviaoX <= -14.0f || aviaoY <= -10.5f) {
            aviaoZ = 0.0f;
            alemaoCaiuNoChao = true;
            
            alemaoCaidoX = aviaoX;
            alemaoCaidoY = aviaoY;

            if (!colisaoCadastrada) {
                float rad = anguloVoo * M_PI / 180.0f;
                float cosA = std::cos(rad);
                float sinA = std::sin(rad);

                gradeColisaoAviao.clear();

                auto cadastraPontoFisico = [&](float relX, float relY) {
                    float gx = aviaoX + (relX * cosA - relY * sinA);
                    float gy = aviaoY + (relX * sinA + relY * cosA);
                    gradeColisaoAviao.push_back({gx, gy});
                };

                cadastraPontoFisico(0.0f,  2.0f);
                cadastraPontoFisico(0.0f,  1.0f);
                cadastraPontoFisico(0.0f,  0.0f);
                cadastraPontoFisico(0.0f, -1.0f);
                cadastraPontoFisico(0.0f, -2.0f);

                cadastraPontoFisico(-1.0f, 0.0f);
                cadastraPontoFisico(-2.0f, 0.0f);
                cadastraPontoFisico(-3.15f, 0.05f);

                cadastraPontoFisico( 1.0f, 0.0f);
                cadastraPontoFisico( 2.0f, 0.0f);
                cadastraPontoFisico( 3.15f, -0.05f);

                cadastraPontoFisico(-1.0f, -2.0f);
                cadastraPontoFisico( 1.0f, -2.0f);

                colisaoCadastrada = true;
            }
        }
    }

    float desvioAlemao = quedaFinalIniciada ? 0.0f : (std::sin(tempoZigZag) * 0.5f); 
    float posAlemaoX = aviaoX + (perpX * desvioAlemao);
    float posAlemaoY = aviaoY + (perpY * desvioAlemao);

    float anguloCurvaAlemao = anguloVoo + (std::cos(tempoZigZag) * 4.0f);

    glPushMatrix();
        glTranslatef(posAlemaoX, posAlemaoY, aviaoZ);
        glRotatef(anguloCurvaAlemao, 0.0f, 0.0f, 1.0f);
        desenhaGeometriaAviaoAlemao(quedaFinalIniciada, false);
    glPopMatrix();
}

inline void processaERenderizaBrasil() {
    if (vooVitoriaAtivo) {
        const float velocidadeVitoria = 0.12f;
        const float altitudeInicial = 6.0f;
        const float subidaMaxima = 3.0f;
        const float distanciaParaSubir = 60.0f;
        const float inclinacaoNariz = 8.0f;

        vooVitoriaX += velocidadeVitoria;
        vooVitoriaDistancia += velocidadeVitoria;

        float progressoSubida = vooVitoriaDistancia / distanciaParaSubir;
        if (progressoSubida > 1.0f) progressoSubida = 1.0f;
        float alturaVitoria = altitudeInicial + (subidaMaxima * progressoSubida);

        glPushMatrix();
            glTranslatef(vooVitoriaX, vooVitoriaY, alturaVitoria);
            glRotatef(vooVitoriaAngulo, 0.0f, 0.0f, 1.0f);
            glRotatef(inclinacaoNariz, 1.0f, 0.0f, 0.0f);
            desenhaGeometriaAviaoBrasil();
        glPopMatrix();

        if (vooVitoriaX > 70.0f) {
            vooVitoriaAtivo = false;
        }
        return;
    }

    float posFabX = aviaoX - (dirX * 16.0f);              
    float posFabY = aviaoY - (dirY * 16.0f);

    float progressoQueda = 0.0f;
    if (quedaFinalIniciada) {
        progressoQueda = (28.0f - aviaoX) / 42.0f;
    }

    bool atiraNaQueda = quedaFinalIniciada && (progressoQueda < 0.5f);
    if ((!quedaFinalIniciada || atiraNaQueda) && emVoo) {
        contadorTiroFab++;
        if (contadorTiroFab >= 10) {
            contadorTiroFab = 0;
            ProjetilAereo tiro;
            tiro.x = posFabX;
            tiro.y = posFabY;
            tiro.z = 6.0f;
            tiro.dx = dirX * 0.168f;
            tiro.dy = dirY * 0.168f;
            tiro.vida = 140.0f;     
            tirosAereos.push_back(tiro);
        }
    }

    glDisable(GL_LIGHTING);
    for (size_t i = 0; i < tirosAereos.size();) {
        tirosAereos[i].x += tirosAereos[i].dx;
        tirosAereos[i].y += tirosAereos[i].dy;
        tirosAereos[i].vida -= 1.0f;

        if (tirosAereos[i].vida <= 0) {
            tirosAereos.erase(tirosAereos.begin() + i);
        } else {
            glPushMatrix();
                glTranslatef(tirosAereos[i].x, tirosAereos[i].y, tirosAereos[i].z);
                glRotatef(anguloVoo, 0.0f, 0.0f, 1.0f);
                glColor3f(1.0f, 0.9f, 0.1f);
                desenhaCubo(0.0f, 0.0f, 0.0f, 0.4f, 1.0f, 0.9f, 0.1f);
            glPopMatrix();
            i++;
        }
    }
    glEnable(GL_LIGHTING);

    if (posFabX < 70.0f && posFabX > -70.0f && posFabY < 70.0f && posFabY > -70.0f) {
        glPushMatrix();
            glTranslatef(posFabX, posFabY, 6.0f);
            glRotatef(anguloVoo, 0.0f, 0.0f, 1.0f);
            desenhaGeometriaAviaoBrasil();
        glPopMatrix();
    } else if (alemaoCaiuNoChao && !brasilTerminouPassadaAtual) {
        brasilTerminouPassadaAtual = true;
        vooVitoriaAtivo = true;
        vooVitoriaX = -70.0f;
        vooVitoriaY = 0.0f;
        vooVitoriaAngulo = -90.0f;
        vooVitoriaDistancia = 0.0f;
    }
}

inline void renderAviao() {
    if (!emVoo && !alemaoCaiuNoChao) {
        tempoEspera++;
        if (tempoEspera > 350) {
            tempoEspera = 0;
            sorteiaNovaRota();
        }
        return;
    }

    float velAviaoAumentada = 0.06f; 
    tempoZigZag += 0.03f;

    aviaoX += dirX * velAviaoAumentada;
    aviaoY += dirY * velAviaoAumentada;

    if (!quedaFinalIniciada && (aviaoX > 65.0f || aviaoX < -65.0f || aviaoY > 65.0f || aviaoY < -65.0f)) {
        emVoo = false;
        tempoEspera = 0;
        tirosAereos.clear();
    }

    processaERenderizaAlemao();
    processaERenderizaBrasil();

    if (exibeEsferasDepuracao || exibeWireframeColisao) {
        renderWireframeColisao(true);
    }
}

#endif // AVIAO_LOGICA_H