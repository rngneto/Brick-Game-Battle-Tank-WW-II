#ifndef COLISAO_SINUCA_H
#define COLISAO_SINUCA_H

#include "colisaoConstantes.h"
#include "fisicaDeteccao.h"
#include "gerenciaAudio.h"
#include <algorithm>
#include <cmath>
#include <ctime>
#include <iostream>
#include <vector>

class AudioManager;
extern AudioManager audioManager;

struct BolaPunicaoWitcher {
    bool ativa = false;
    float x = 0.0f;
    float y = 0.0f;
    float z = 1.0f;
    float raio = 1.2f;
    float direcaoTiro = 0.0f;
    float velocidade = 0.3f;
    bool retornando = false;
    float caçapaDestinoX = 0.0f;
    float caçapaDestinoY = 0.0f;
};

inline BolaPunicaoWitcher bolaPunicaoGlobal;
inline int contadorTirosCaçapa = 0;
inline time_t ultimoTempoTiroCaçapa = 0;

template <typename T>
inline void verificarRicocheteBalasMesaSinuca(std::vector<T>& listaBalas, bool ehTiroDoJogador) {
    constexpr float MIN_X = -83.6f;
    constexpr float MAX_X =  83.6f;
    constexpr float MIN_Y = -45.6f;
    constexpr float MAX_Y =  45.6f;

    struct CacapaCollider { 
        float x; 
        float y; 
        float raioBuraco; 
        float raioAro; 
    };

    CacapaCollider cacapas[6] = {
        {-84.4f,  46.4f, 4.0f, 4.7f},
        {  0.0f,  47.1f, 3.6f, 4.3f},
        { 84.4f,  46.4f, 4.0f, 4.7f},
        {-84.4f, -46.4f, 4.0f, 4.7f},
        {  0.0f, -47.1f, 3.6f, 4.3f},
        { 84.4f, -46.4f, 4.0f, 4.7f}
    };

    for (auto& bala : listaBalas) {
        if (!bala.tiroAtivo || bala.colidiu) continue;

        float bx = bala.xInicial;
        float by = bala.yInicial;
        float raioBala = bala.esferaBomba.raio;
        bool tratadoNaCacapa = false;

        for (int i = 0; i < 6; ++i) {
            float dx = bx - cacapas[i].x;
            float dy = by - cacapas[i].y;
            float distQuadrada = (dx * dx) + (dy * dy);
            float raioAroSq = cacapas[i].raioAro * cacapas[i].raioAro;

            if (distQuadrada <= raioAroSq) {
                if (ehTiroDoJogador) {
                    time_t agora = std::time(nullptr);
                    if (agora - ultimoTempoTiroCaçapa <= (time_t)LIMITE_TEMPO_SEGUNDOS) {
                        contadorTirosCaçapa++;
                    } else {
                        contadorTirosCaçapa = 1;
                    }
                    ultimoTempoTiroCaçapa = agora;

                    if (contadorTirosCaçapa >= LIMITE_TIROS_SPAM_CACAPA && !bolaPunicaoGlobal.ativa) {
                        bolaPunicaoGlobal.ativa = true;
                        bolaPunicaoGlobal.retornando = false;
                        bolaPunicaoGlobal.velocidade = 0.3f;
                        
                        float cx = cacapas[i].x;
                        float cy = cacapas[i].y;
                        float dirX = -cx;
                        float dirY = -cy;
                        float len = std::sqrt(dirX * dirX + dirY * dirY);
                        if (len > 0.0001f) { dirX /= len; dirY /= len; }

                        bolaPunicaoGlobal.x = cx + dirX * 6.0f;
                        bolaPunicaoGlobal.y = cy + dirY * 6.0f;
                        
                        std::cout << "[WITCHER 3] Spam detectado na caçapa! Bola punitiva enviada!" << std::endl;
                        contadorTirosCaçapa = 0;
                    }
                }

                int destinoAleatorio = rand() % 6;
                bala.direcaoTiro = rand() % 360;

                float destX = cacapas[destinoAleatorio].x;
                float destY = cacapas[destinoAleatorio].y;

                float dirX = -destX; 
                float dirY = -destY;
                float dirLen = std::sqrt(dirX * dirX + dirY * dirY);
                if (dirLen > 0.0001f) { dirX /= dirLen; dirY /= dirLen; }

                float distanciaSeguranca = cacapas[destinoAleatorio].raioAro + raioBala + 0.5f;

                bala.xInicial = destX + dirX * distanciaSeguranca;
                bala.yInicial = destY + dirY * distanciaSeguranca;

                bala.esferaBomba.x = bala.xInicial;
                bala.esferaBomba.y = bala.yInicial;

                tratadoNaCacapa = true;
                break;
            }
        }

        if (tratadoNaCacapa) continue;

        bool ricocheteou = false;
        if (bx <= MIN_X + raioBala) {
            bala.xInicial = MIN_X + raioBala;
            bala.direcaoTiro = 360 - bala.direcaoTiro;
            ricocheteou = true;
        } 
        else if (bx >= MAX_X - raioBala) {
            bala.xInicial = MAX_X - raioBala;
            bala.direcaoTiro = 360 - bala.direcaoTiro;
            ricocheteou = true;
        }

        if (by <= MIN_Y + raioBala) {
            bala.yInicial = MIN_Y + raioBala;
            bala.direcaoTiro = 180 - bala.direcaoTiro; 
            ricocheteou = true;
        }
        else if (by >= MAX_Y - raioBala) {
            bala.yInicial = MAX_Y - raioBala;
            bala.direcaoTiro = 180 - bala.direcaoTiro; 
            ricocheteou = true;
        }

        if (ricocheteou) {
            while (bala.direcaoTiro < 0) bala.direcaoTiro += 360;
            bala.direcaoTiro %= 360;

            bala.esferaBomba.x = bala.xInicial;
            bala.esferaBomba.y = bala.yInicial;
        }
    }
}

inline void atualizarE_RenderizarBolaPunicao(Tanque& tanque) {
    if (!bolaPunicaoGlobal.ativa) return;

    constexpr float MIN_X = -83.6f;
    constexpr float MAX_X =  83.6f;
    constexpr float MIN_Y = -45.6f;
    constexpr float MAX_Y =  45.6f;

    float cacapasX[6] = {-84.4f, 0.0f, 84.4f, -84.4f, 0.0f, 84.4f};
    float cacapasY[6] = {46.4f, 47.1f, 46.4f, -46.4f, -47.1f, -46.4f};

    if (!bolaPunicaoGlobal.retornando) {
        float dx = tanque.x - bolaPunicaoGlobal.x;
        float dy = tanque.y - bolaPunicaoGlobal.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 0.1f) {
            float vx = (dx / dist) * bolaPunicaoGlobal.velocidade;
            float vy = (dy / dist) * bolaPunicaoGlobal.velocidade;

            float proX = bolaPunicaoGlobal.x + vx;
            float proY = bolaPunicaoGlobal.y + vy;

            if (proX >= MIN_X + bolaPunicaoGlobal.raio && proX <= MAX_X - bolaPunicaoGlobal.raio) {
                bolaPunicaoGlobal.x = proX;
            } else {
                bolaPunicaoGlobal.velocidade *= -0.8f;
            }

            if (proY >= MIN_Y + bolaPunicaoGlobal.raio && proY <= MAX_Y - bolaPunicaoGlobal.raio) {
                bolaPunicaoGlobal.y = proY;
            } else {
                bolaPunicaoGlobal.velocidade *= -0.8f;
            }
        }

        EsferaEnvolvente esferaPunicao;
        esferaPunicao.x = bolaPunicaoGlobal.x;
        esferaPunicao.y = bolaPunicaoGlobal.y;
        esferaPunicao.z = bolaPunicaoGlobal.z;
        esferaPunicao.raio = bolaPunicaoGlobal.raio;

        if (tanque.vivo && tanque.vidaRestante > 0 && FisicaDeteccao::checarEsferaEsferaBool(esferaPunicao, tanque.esfera)) {
            tanque.vidaRestante = 0;
            tanque.vivo = false;
            tanque.x = COORDENADA_MORTE;
            tanque.y = COORDENADA_MORTE;
            audioManager.playAudio(TRACK8);
            std::cout << "[WITCHER 3] A bola branca punitiva eliminou o jogador por atirar demais na caçapa!" << std::endl;

            bolaPunicaoGlobal.retornando = true;
            bolaPunicaoGlobal.velocidade = 0.3f;

            int idxMaisDistante = 0;
            float maiorDistSq = -1.0f;
            for (int i = 0; i < 6; ++i) {
                float ddx = bolaPunicaoGlobal.x - cacapasX[i];
                float ddy = bolaPunicaoGlobal.y - cacapasY[i];
                float dsq = ddx * ddx + ddy * ddy;
                if (dsq > maiorDistSq) {
                    maiorDistSq = dsq;
                    idxMaisDistante = i;
                }
            }
            bolaPunicaoGlobal.caçapaDestinoX = cacapasX[idxMaisDistante];
            bolaPunicaoGlobal.caçapaDestinoY = cacapasY[idxMaisDistante];
        }
    } 
    else {
        float dx = bolaPunicaoGlobal.caçapaDestinoX - bolaPunicaoGlobal.x;
        float dy = bolaPunicaoGlobal.caçapaDestinoY - bolaPunicaoGlobal.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 1.5f) {
            bolaPunicaoGlobal.x += (dx / dist) * bolaPunicaoGlobal.velocidade;
            bolaPunicaoGlobal.y += (dy / dist) * bolaPunicaoGlobal.velocidade;
        } else {
            bolaPunicaoGlobal.ativa = false;
            std::cout << "[WITCHER 3] A bola punitiva caiu na caçapa distante e sumiu." << std::endl;
        }
    }

    glPushMatrix();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);
    glTranslatef(bolaPunicaoGlobal.x, bolaPunicaoGlobal.y, bolaPunicaoGlobal.z);
    
    GLUquadric* quad = gluNewQuadric();
    gluSphere(quad, bolaPunicaoGlobal.raio, 16, 16);
    gluDeleteQuadric(quad);

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

template <typename T, bool PossuiEsfera>
inline void verificarColisaoMesaSinuca(T& entidade, bool isBigChico) {
    if (!entidade.vivo || entidade.vidaRestante <= 0) {
        return; 
    }

    struct Cacapa { float x; float y; float raio; };
    Cacapa cacapas[6] = {
        {-84.4f,  46.4f, 4.0f},
        {  0.0f,  47.1f, 3.6f},
        { 84.4f,  46.4f, 4.0f},
        {-84.4f, -46.4f, 4.0f},
        {  0.0f, -47.1f, 3.6f},
        { 84.4f, -46.4f, 4.0f}
    };

    int cacapaOposta[6] = {5, 4, 3, 2, 1, 0};
    bool caiuNaCacapa = false;

    for (int i = 0; i < 6; ++i) {
        float dx = entidade.x - cacapas[i].x;
        float dy = entidade.y - cacapas[i].y;
        
        if ((dx * dx + dy * dy) < (cacapas[i].raio * cacapas[i].raio)) {
            if (!isBigChico) {
                caiuNaCacapa = true;
                int destino = cacapaOposta[i];
                entidade.x = cacapas[destino].x;
                entidade.y = cacapas[destino].y;
                
                float forcaEmpurrao = cacapas[destino].raio * 1.5f;
                if (entidade.x < 0.0f) entidade.x += forcaEmpurrao; 
                else if (entidade.x > 0.0f) entidade.x -= forcaEmpurrao;
                
                if (entidade.y < 0.0f) entidade.y += forcaEmpurrao; 
                else if (entidade.y > 0.0f) entidade.y -= forcaEmpurrao;
            } else {
                caiuNaCacapa = false; 
            }
            break;
        }
    }

    if (!caiuNaCacapa) {
        float r = 2.0f; // Raio seguro genérico caso seja o Big Chico
        
        // A mágica do C++17: O compilador ignora isso se for o BigChico
        if constexpr (PossuiEsfera) {
            r = entidade.esfera.raio;
        }
        
        float minX = -83.6f;
        float maxX =  83.6f;
        float minY = -45.6f;
        float maxY =  45.6f;
        
        entidade.x = std::clamp(entidade.x, minX + r, maxX - r);
        entidade.y = std::clamp(entidade.y, minY + r, maxY - r);
    }
    
    // Novamente, ignora essa atualização se a esfera não existir
    if constexpr (PossuiEsfera) {
        entidade.esfera.x = entidade.x;
        entidade.esfera.y = entidade.y;
    }
}

#endif // COLISAO_SINUCA_H