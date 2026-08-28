#ifndef MENU_UI_H
#define MENU_UI_H

#include <vector>
#include <string>
#include <functional>
#include <iostream>
#include <chrono>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include "gameState.h"
#include "gerenciadorSave.h"
#include "stb_image.h"
#include "gerenciaAudio.h"

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

extern GameState currentState;
extern int faseAtual;
extern bool fase2Desbloqueada;
extern int dificuldadeAtual;
extern void ResetGame();
extern AudioManager audioManager;

struct MenuButton
{
    float xMin, xMax, yMin, yMax;
    std::string label;
    std::function<void()> onClick;
};

class MenuUI
{
public:
    int hoverX = -1;
    int hoverY = -1;
    std::chrono::steady_clock::time_point tempoInicioCreditos;

    inline GLuint LoadMenuTexture(const char *filepath)
    {
        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        int width, height, nrChannels;
        stbi_set_flip_vertically_on_load(true);
        unsigned char *data = stbi_load(filepath, &width, &height, &nrChannels, 4);

        if (data)
        {
            glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        }
        else
        {
            std::cout << "FALHA AO CARREGAR TEXTURA DO MENU: " << filepath << std::endl;
        }
        stbi_image_free(data);
        return textureID;
    }

    inline void Init()
    {
        bgMenu = LoadMenuTexture("assets/imagens/bg_menu.png");
        bgFases = LoadMenuTexture("assets/imagens/bg_fases.png");
        bgFase2Lock = LoadMenuTexture("assets/imagens/bg_fase2lock.png");
        bgDificuldade = LoadMenuTexture("assets/imagens/bg_dificuldade.png");
        bgControles = LoadMenuTexture("assets/imagens/bg_controles.png");        
        bgCreditos = LoadMenuTexture("assets/imagens/bg_creditos.png");

        DadosSave saveAtual = carregarProgresso();
        fase2Desbloqueada = saveAtual.fase1Concluida;

        buttonsMenu = {
            {140.0f, 356.0f, 356.0f, 420.0f, "Operacoes", []()
             { currentState = STATE_SELECAO_FASE; }},
            {140.0f, 356.0f, 284.0f, 348.0f, "Controles", []()
             { currentState = STATE_CONTROLES; }},
            {140.0f, 356.0f, 212.0f, 276.0f, "Creditos", [this]()
             { 
                 currentState = STATE_CREDITOS; 
                 audioManager.stopMusic();
                 HWND hWinamp = FindWindowA("WinampPlayerClass", NULL);
                 if (hWinamp) { SetDlgItemTextA(hWinamp, 1007, "Parado"); }
                 audioManager.playAudio(TRACK11);
                 tempoInicioCreditos = std::chrono::steady_clock::now();
             }}, 
            {140.0f, 356.0f, 140.0f, 204.0f, "Sair", []()
             { exit(0); }}};

        buttonsFases = {
            {80.0f, 720.0f, 280.0f, 460.0f, "Fase 1", []() {
                faseAtual = 1; currentState = STATE_DIFICULDADE; 
            }},
            {80.0f, 720.0f, 80.0f, 260.0f, "Fase 2", []() {
                DadosSave saveChecagem = carregarProgresso();
                if (saveChecagem.fase1Concluida) {
                    faseAtual = 2;
                    currentState = STATE_DIFICULDADE;
                } else {
                    std::cout << "[BLOQUEADO] Zere a Fase 1 primeiro para destravar a Fase 2!" << std::endl;
                }
            }},            
            {720.0f, 800.0f, 400.0f, 460.0f, "Novo Jogo", []() {
                resetarProgressoTotal(); 
                faseAtual = 1;
                fase2Desbloqueada = false;
                ResetGame(); 
                currentState = STATE_DIFICULDADE; 
                std::cout << "[SAVE] Jogo resetado com sucesso pelo botão Novo Jogo!" << std::endl;
            }}
        };

        buttonsDificuldade = {
            {220.0f, 580.0f, 296.0f, 360.0f, "Facil", []()
             { dificuldadeAtual = 1; ResetGame(); currentState = STATE_PLAYING; }},
            {220.0f, 580.0f, 224.0f, 288.0f, "Normal", []()
             { dificuldadeAtual = 2; ResetGame(); currentState = STATE_PLAYING; }},
            {220.0f, 580.0f, 152.0f, 216.0f, "Dificil", []()
             { dificuldadeAtual = 3; ResetGame(); currentState = STATE_PLAYING; }},
            {220.0f, 580.0f, 80.0f, 144.0f, "Insanidade", []()
             { dificuldadeAtual = 4; ResetGame(); currentState = STATE_PLAYING; }}};
    }

    inline void HandleClick(int mouseX, int realMouseY, GameState &state)
    {
        auto checaClique = [&](const std::vector<MenuButton> &lista)
        {
            for (const auto &btn : lista)
            {
                if (mouseX >= btn.xMin && mouseX <= btn.xMax &&
                    realMouseY >= btn.yMin && realMouseY <= btn.yMax)
                {
                    btn.onClick();
                    return true;
                }
            }
            return false;
        };

        if (state == STATE_MENU)
            checaClique(buttonsMenu);
        else if (state == STATE_SELECAO_FASE)
        {
            if (!checaClique(buttonsFases))
                state = STATE_MENU;
        }
        else if (state == STATE_DIFICULDADE)
        {
            if (!checaClique(buttonsDificuldade))
                state = STATE_SELECAO_FASE;
        }
        else if (state == STATE_CONTROLES || state == STATE_CREDITOS)
        {
            if (state == STATE_CREDITOS) {
                audioManager.stopAudio(TRACK11);
            }
            state = STATE_MENU;
        }
    }

    inline void HandleHover(int mouseX, int realMouseY)
    {
        hoverX = mouseX;
        hoverY = realMouseY;
    }

    inline void Render(GameState state)
    {
        // ====================================================================
        // ESCUDO DE ÁUDIO: INTERCEPTA O VAZAMENTO DE QUALQUER ESTADO!
        // ====================================================================
        static GameState estadoAnteriorMenu = STATE_MENU;
        if (estadoAnteriorMenu != state)
        {
            if (state == STATE_MENU)
            {
                // Chegou no menu por qualquer motivo? Mata a vitória e os créditos!
                audioManager.stopAudio(TRACK10);
                audioManager.stopAudio(TRACK11);
            }
            else if (state == STATE_CREDITOS)
            {
                // Chegou nos créditos pulando rápido? Mata a música da vitória!
                audioManager.stopAudio(TRACK10);
            }
            estadoAnteriorMenu = state;
        }

        // ====================================================================
        // CRONÔMETRO DOS CRÉDITOS E DETECÇÃO DE PULO SEGURO
        // ====================================================================
        if (state == STATE_CREDITOS)
        {
            auto agora = std::chrono::steady_clock::now();
            float tempoDecorrido = std::chrono::duration<float>(agora - tempoInicioCreditos).count();
            
            bool espacoAtual = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
            static bool espacoAnteriorCred = true; 
            bool apertouEspaco = (espacoAtual && !espacoAnteriorCred);
            espacoAnteriorCred = espacoAtual;

            bool mAtual = (GetAsyncKeyState('M') & 0x8000) != 0;
            static bool mAnterior = true;
            bool apertouM = (mAtual && !mAnterior);
            mAnterior = mAtual;
            
            if (tempoDecorrido >= 145.0f || apertouEspaco || apertouM)
            {
                audioManager.stopAudio(TRACK11); 
                currentState = STATE_MENU;
                state = STATE_MENU; 
            }
        }

        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);
        int ladoQuadrado = (w < h) ? w : h;
        int margemX = (w - ladoQuadrado) / 2;
        int margemY = (h - ladoQuadrado) / 2;
        glViewport(margemX, margemY, ladoQuadrado, ladoQuadrado);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0.0, 800.0, 0.0, 800.0);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);

        GLuint currentBg = bgMenu;
        if (state == STATE_SELECAO_FASE)
        {
            DadosSave saveCheck = carregarProgresso();
            if (!saveCheck.fase1Concluida) currentBg = bgFase2Lock;
            else currentBg = bgFases;
        }
        else if (state == STATE_DIFICULDADE) currentBg = bgDificuldade;
        else if (state == STATE_CONTROLES) currentBg = bgControles;
        else if (state == STATE_CREDITOS) currentBg = bgCreditos;

        glBindTexture(GL_TEXTURE_2D, currentBg);
        glColor3f(1.0f, 1.0f, 1.0f);

        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(0.0f, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(800.0f, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(800.0f, 800.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(0.0f, 800.0f);
        glEnd();

        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        std::vector<MenuButton> *listaAtual = nullptr;
        if (state == STATE_MENU) listaAtual = &buttonsMenu;
        else if (state == STATE_SELECAO_FASE) listaAtual = &buttonsFases;
        else if (state == STATE_DIFICULDADE) listaAtual = &buttonsDificuldade;

        if (listaAtual != nullptr)
        {
            DadosSave saveCheck = carregarProgresso();
            for (const auto &btn : *listaAtual)
            {
                if (state == STATE_SELECAO_FASE && btn.label == "Fase 2" && !saveCheck.fase1Concluida)
                    continue;

                if (hoverX >= btn.xMin && hoverX <= btn.xMax && hoverY >= btn.yMin && hoverY <= btn.yMax)
                {
                    glColor4f(0.8f, 0.0f, 1.0f, 0.35f);
                    glBegin(GL_QUADS);
                    glVertex2f(btn.xMin, btn.yMin);
                    glVertex2f(btn.xMax, btn.yMin);
                    glVertex2f(btn.xMax, btn.yMax);
                    glVertex2f(btn.xMin, btn.yMax);
                    glEnd();
                }
            }
        }

        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);

        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
    }

private:
    GLuint bgMenu = 0;
    GLuint bgFases = 0;
    GLuint bgFase2Lock = 0;
    GLuint bgDificuldade = 0;
    GLuint bgControles = 0;
    GLuint bgCreditos = 0;

    std::vector<MenuButton> buttonsMenu;
    std::vector<MenuButton> buttonsFases;
    std::vector<MenuButton> buttonsDificuldade;
};

#endif // MENU_UI_H