#ifndef GULAG_MINIGAME_H
#define GULAG_MINIGAME_H

#include <cmath>
#include <ctime>
#include <vector>
#include <string>
#include <algorithm>
#include "dependencias.h"
#include "tanqueGulag.h"
#include "tanqueJogador.h"
#include "gameState.h"
#include "gerenciaSpawn.h"

// Declaração externa do estado global do jogo
extern GameState currentState;

// Estados e variáveis globais de controle do Gulag
inline bool jogoNoGulag = false;
inline bool jaFoiAoGulag = false; 
inline float posXJogadorGulag = 0.0f;
inline float posXInimigoGulag = 0.0f;
inline float posYInimigoGulag = 10.0f;
inline time_t tempoInicioGulag = 0;
inline float tempoLimiteGulag = 15.0f;
inline int vidaInimigoGulag = 5; 
inline int vidaJogadorGulag = 5; 

struct TiroGulag {
    float x, y;
    bool ativo;
    bool doJogador;
};

inline std::vector<TiroGulag> tirosGulag;
inline time_t ultimoTiroInimigoGulag = 0;

// ============================================================================
// SAÍDA SEGURA DO GULAG (Trata Vitória e Derrota para ambas as fases)
// ============================================================================
inline void sairDoGulagFase2(bool vitoria = true) {
    jogoNoGulag = false;

    if (vitoria) {
        currentState = STATE_PLAYING;
        youDied = false;

        if (faseAtual == 2) {
            float novoX, novoY;
            if (achaPosicaoAleatoriaSegura(novoX, novoY, listaInimigos)) {
                tanque.x = novoX;
                tanque.y = novoY;
                tanque.esfera.x = novoX;
                tanque.esfera.y = novoY; // Sincroniza a esfera física
            }
            std::cout << "[DEBUG_GULAG] Vitória! Saiu do Gulag na Fase 2 salvo e invencível." << std::endl;
        } else {
            std::cout << "[DEBUG_GULAG] Vitória! Saiu do Gulag na Fase 1 salvo." << std::endl;
        }
        
        // Restaura a vida e as proteções independentemente da fase
        tanque.vidaRestante = 5;
        tanque.vivo = true;
        tanque.tempoInvencivel = 3.0f; 
        balasInimigas.clear();        
    } else {
        // Punição: Se morrer no Gulag, é Game Over real no jogo
        tanque.vidaRestante = 0;
        tanque.vivo = false;
        youDied = true;
        std::cout << "[DEBUG_GULAG] Derrota no Gulag! Game Over definitivo." << std::endl;
    }
}

// Desenha o pip de vida (Visual)
inline void desenhaPipVidaGulag(float cx, float cy, float raio, float cr, float cg, float cb) {
    const int lados = 8;
    glColor3f(cr * 0.25f, cg * 0.25f, cb * 0.25f);
    glBegin(GL_POLYGON);
        for (int i = 0; i < lados; i++) {
            float ang = (float)i / lados * 2.0f * 3.14159265f + 0.3927f;
            glVertex2f(cx + cosf(ang) * (raio + 0.09f), cy + sinf(ang) * (raio + 0.09f));
        }
    glEnd();
    glColor3f(cr, cg, cb);
    glBegin(GL_POLYGON);
        for (int i = 0; i < lados; i++) {
            float ang = (float)i / lados * 2.0f * 3.14159265f + 0.3927f;
            glVertex2f(cx + cosf(ang) * raio, cy + sinf(ang) * raio);
        }
    glEnd();
    glColor3f(std::min(cr + 0.4f, 1.0f), std::min(cg + 0.4f, 1.0f), std::min(cb + 0.4f, 1.0f));
    glBegin(GL_POLYGON);
        for (int i = 0; i < lados; i++) {
            float ang = (float)i / lados * 2.0f * 3.14159265f + 0.3927f;
            glVertex2f(cx - raio * 0.28f + cosf(ang) * raio * 0.35f, cy + raio * 0.28f + sinf(ang) * raio * 0.35f);
        }
    glEnd();
}

inline void ativarGulag() {
    jogoNoGulag = true;
    posXJogadorGulag = 0.0f;
    posXInimigoGulag = 0.0f;
    posYInimigoGulag = 10.0f;
    tempoInicioGulag = time(NULL);
    vidaInimigoGulag = 5;
    vidaJogadorGulag = 5;
    tirosGulag.clear();
    balasInimigas.clear(); 
    ultimoTiroInimigoGulag = tempoInicioGulag;

    // HACK REMOVIDO: O jogador DEVE continuar com vida 0 aqui para o loop de update funcionar!
    std::cout << "[DEBUG_GULAG] >>> ENTROU NO GULAG! <<<" << std::endl;
}

inline bool tentarAtivarGulag() {
    if (jaFoiAoGulag) {
        return false; 
    }
    jaFoiAoGulag = true;
    ativarGulag();
    return true;
}

inline void atualizarGulag() {
    if (!jogoNoGulag) return;

    time_t agora = time(NULL);
    float tempoDecorrido = difftime(agora, tempoInicioGulag);

    // 1. Condição de Derrota
    if (vidaJogadorGulag <= 0) {
        sairDoGulagFase2(false);
        return;
    }

    // 2. Condição de Vitória ou Timeout
    if (tempoDecorrido >= tempoLimiteGulag || vidaInimigoGulag <= 0) {
        sairDoGulagFase2(true);
        return;
    }

    // Lógica de movimentação inimiga
    static int direcaoInimigo = 1;
    posXInimigoGulag += 0.04f * direcaoInimigo;
    if (posXInimigoGulag > 6.0f) direcaoInimigo = -1;
    if (posXInimigoGulag < -6.0f) direcaoInimigo = 1;

    // Atualiza os tiros na tela
    for (auto& tiro : tirosGulag) {
        if (!tiro.ativo) continue;
        if (tiro.doJogador) {
            tiro.y += 0.5f;
            if (std::abs(tiro.x - posXInimigoGulag) < 2.0f && std::abs(tiro.y - posYInimigoGulag) < 2.0f) {
                tiro.ativo = false;
                vidaInimigoGulag--;
            }
            if (tiro.y > 15.0f) tiro.ativo = false;
        } else {
            tiro.y -= 0.4f;
            if (std::abs(tiro.x - posXJogadorGulag) < 2.0f && std::abs(tiro.y - (-12.0f)) < 2.0f) {
                tiro.ativo = false;
                vidaJogadorGulag--;
            }
            if (tiro.y < -15.0f) tiro.ativo = false;
        }
    }

    // Disparo automático do inimigo do Gulag
    if (agora - ultimoTiroInimigoGulag >= 1) {
        TiroGulag tiroInim;
        tiroInim.x = posXInimigoGulag;
        tiroInim.y = posYInimigoGulag - 2.0f;
        tiroInim.ativo = true;
        tiroInim.doJogador = false;
        tirosGulag.push_back(tiroInim);
        ultimoTiroInimigoGulag = agora;
    }
}

inline void desenhaGulag() {
    if (!jogoNoGulag) return;

    GLint shadeModelAnterior;
    glGetIntegerv(GL_SHADE_MODEL, &shadeModelAnterior); // guarda o estado atual pra restaurar no final

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glDisable(GL_POLYGON_SMOOTH);
    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_POINT_SMOOTH);
    glShadeModel(GL_FLAT);

    glClearColor(0.015f, 0.015f, 0.025f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(-12.0, 12.0, -15.0, 15.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glColor3f(0.42f, 0.42f, 0.48f);
        glLineWidth(4.0f);
        glBegin(GL_LINE_LOOP);
            glVertex2f(-10.0f, -13.0f);
            glVertex2f( 10.0f, -13.0f);
            glVertex2f( 10.0f,  13.0f);
            glVertex2f(-10.0f,  13.0f);
        glEnd();

        desenhaTanqueGulagInimigo(posXInimigoGulag, posYInimigoGulag);

        {
            glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT);
            glEnable(GL_TEXTURE_2D);
            
            glPushMatrix();
            glTranslatef(posXJogadorGulag, -12.0f, 0.0f);
            glScalef(0.5f, 0.5f, 0.5f);
            desenhaBrasilGulag(0.0f, 0.0f, 0);
            glPopMatrix();

            glPopAttrib();
        }

        glDisable(GL_TEXTURE_2D);
        glDisable(GL_BLEND);
        glDisable(GL_LIGHTING);

        for (const auto& tiro : tirosGulag) {
           if (tiro.ativo && !(tiro.x == 0.0f && tiro.y == 0.0f)) {
                glPushMatrix();
                glTranslatef(tiro.x, tiro.y, 0.0f);
                glColor3f(0.95f, 0.10f, 0.10f);
                glBegin(GL_QUADS);
                    glVertex2f(-0.3f, -0.5f);
                    glVertex2f( 0.3f, -0.5f);
                    glVertex2f( 0.3f,  0.5f);
                    glVertex2f(-0.3f,  0.5f);
                glEnd();
                glPopMatrix();
            }
        }

        for (int i = 0; i < vidaInimigoGulag; i++) {
            float px = -9.0f + i * 1.0f;
            float py = 12.2f;
            desenhaPipVidaGulag(px, py, 0.38f, 0.9f, 0.15f, 0.15f);
        }

        for (int i = 0; i < vidaJogadorGulag; i++) {
            float px = -9.0f + i * 1.0f;
            float py = -12.2f;
            desenhaPipVidaGulag(px, py, 0.38f, 0.2f, 0.85f, 0.3f);
        }

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);

    glPopMatrix();
    glEnable(GL_LIGHTING);
    glShadeModel(shadeModelAnterior); // restaura o estado original em vez de deixar GL_FLAT vazar pro resto do jogo
}

#endif // GULAG_MINIGAME_H