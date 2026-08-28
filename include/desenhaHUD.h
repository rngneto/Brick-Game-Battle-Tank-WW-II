#ifndef DESENHA_HUD_H
#define DESENHA_HUD_H

#include <iostream>
#include <string>
#include <chrono>
#include "dependencias.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include "tanqueChefaoAlemanha.h"
#include "stb_image.h"

inline GLuint texLogoBrick = 0;
inline GLuint texBandeiraBrasil = 0;
inline GLuint texBandeiraAlemanha = 0;
inline GLuint texBandeiraItalia = 0;
inline GLuint texBandeiraJapao = 0;

// Variáveis externas do cronômetro da Fase 1
extern std::chrono::steady_clock::time_point inicioFase1Time;
extern bool cronometroFase1Ativo;
extern float tempoDeJogoSegundos;

inline GLuint carregarTexturaHUD(const char* caminho) {
    GLuint texturaID;
    glGenTextures(1, &texturaID);
    glBindTexture(GL_TEXTURE_2D, texturaID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);

    int largura, altura, canais;
    unsigned char* dados = stbi_load(caminho, &largura, &altura, &canais, 4); 
    if (dados) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, largura, altura, 0, GL_RGBA, GL_UNSIGNED_BYTE, dados);
        stbi_image_free(dados);
    } else {
        std::cout << "Falha ao carregar imagem do HUD: " << caminho << std::endl;
    }
    return texturaID;
}

inline void inicializaBandeirasHUD() {
    texLogoBrick        = carregarTexturaHUD("assets/imagens/brick.png");
    texBandeiraBrasil   = carregarTexturaHUD("assets/imagens/brasil.png");
    texBandeiraAlemanha = carregarTexturaHUD("assets/imagens/alemanha.png");
    texBandeiraItalia   = carregarTexturaHUD("assets/imagens/italia.png");
    texBandeiraJapao    = carregarTexturaHUD("assets/imagens/japao.png");
}

// Função para desenhar texto com suporte a quebra de linha manual (\n)
inline void desenhaTextoHUDMultilinhas(float x, float y, const std::string& texto) {
    float yAtual = y;
    size_t inicio = 0;
    size_t fim = texto.find('\n');

    while (fim != std::string::npos) {
        std::string linha = texto.substr(inicio, fim - inicio);
        glRasterPos2f(x, yAtual);
        for (char c : linha) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
        }
        yAtual -= 14.0f; // Espaçamento vertical entre as linhas
        inicio = fim + 1;
        fim = texto.find('\n', inicio);
    }

    // Última linha ou texto sem quebra
    std::string ultimaLinha = texto.substr(inicio);
    glRasterPos2f(x, yAtual);
    for (char c : ultimaLinha) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }
}

inline void desenhaHUD(int windowWidth, int windowHeight) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, windowWidth, 0.0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // ==========================================
    // FUNDO DA BARRA (80px de altura)
    // ==========================================
    float alturaBarra = 80.0f; 
    float yBase = windowHeight - alturaBarra;

    glColor4f(0.1f, 0.1f, 0.12f, 0.90f); 
    glBegin(GL_QUADS);
        glVertex2f(0.0f, yBase);
        glVertex2f(windowWidth, yBase);
        glVertex2f(windowWidth, windowHeight);
        glVertex2f(0.0f, windowHeight);
    glEnd();

    glColor4f(0.4f, 0.4f, 0.45f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(0.0f, yBase);
        glVertex2f(windowWidth, yBase);
    glEnd();

    // ==========================================
    // LÓGICA DE CONTAGEM DE INIMIGOS
    // ==========================================
    int vivosAlemanha = (tigerII.vivo) ? 1 : 0; 
    int vivosItalia = 0;
    int vivosJapao = 0;

    for (const auto& inimigo : listaInimigos) {
        if (inimigo.vidaRestante > 0) {
            if (inimigo.tipo == ALEMAO_COMUM || inimigo.tipo == ALEMAO_ELITE) vivosAlemanha++;
            else if (inimigo.tipo == ITALIANO) vivosItalia++;
            else if (inimigo.tipo == JAPONES) vivosJapao++;
        }
    }

    // ==========================================
    // CÁLCULO DO TEMPO ATUAL DE JOGO
    // ==========================================
    float tempoAtualSegundos = tempoDeJogoSegundos;
    if (cronometroFase1Ativo) {
        auto agora = std::chrono::steady_clock::now();
        tempoAtualSegundos = std::chrono::duration<float>(agora - inicioFase1Time).count();
    }
    int minutos = static_cast<int>(tempoAtualSegundos) / 60;
    int segundos = static_cast<int>(tempoAtualSegundos) % 60;
    char bufferTempo[32];
    std::sprintf(bufferTempo, "%02d:%02d", minutos, segundos);

    // ==========================================
    // RENDERIZAÇÃO UNIFICADA COM \n APROVEITANDO O ESPAÇO
    // ==========================================
    auto desenhaBlocoHUD = [&](GLuint texturaID, float xBase, float wBandeira, float hBandeira, std::string texto) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturaID);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f); 
        
        float yCentro = windowHeight - 40.0f; 

        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f); glVertex2f(xBase - wBandeira, yCentro - hBandeira);
            glTexCoord2f(1.0f, 0.0f); glVertex2f(xBase + wBandeira, yCentro - hBandeira);
            glTexCoord2f(1.0f, 1.0f); glVertex2f(xBase + wBandeira, yCentro + hBandeira);
            glTexCoord2f(0.0f, 1.0f); glVertex2f(xBase - wBandeira, yCentro + hBandeira);
        glEnd();
        glDisable(GL_TEXTURE_2D);

        if (!texto.empty()) {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            // Posiciona o texto ligeiramente acima para que a quebra \n caiba perfeitamente na vertical da barra
            desenhaTextoHUDMultilinhas(xBase + wBandeira + 8.0f, yCentro + 5.0f, texto);
        }
    };

    // ==========================================
    // DISTRIBUIÇÃO EM 6 BLOCOS RESPONSIVOS
    // ==========================================
    int totalBlocos = 6;
    float bloco = windowWidth / (float)totalBlocos;
    float metadeBloco = bloco / 2.0f;

    float wBandeira = 38.0f;
    float hBandeira = 25.0f;

    desenhaBlocoHUD(texLogoBrick,        (bloco * 0) + metadeBloco, 50.0f, 33.0f, "");
    
    // Aplicando a quebra \n para usar o espaço vertical e evitar cortes nas laterais
    desenhaBlocoHUD(texBandeiraBrasil,   (bloco * 1) + metadeBloco, wBandeira, hBandeira, "Vidas:\n" + std::to_string(tanque.vidaRestante));
    desenhaBlocoHUD(texBandeiraAlemanha, (bloco * 2) + metadeBloco, wBandeira, hBandeira, "Vivos:\n" + std::to_string(vivosAlemanha));
    desenhaBlocoHUD(texBandeiraItalia,   (bloco * 3) + metadeBloco, wBandeira, hBandeira, "Vivos:\n" + std::to_string(vivosItalia));
    desenhaBlocoHUD(texBandeiraJapao,    (bloco * 4) + metadeBloco, wBandeira, hBandeira, "Vivos:\n" + std::to_string(vivosJapao));

    // Bloco 6: Tempo de Operação com quebra de linha estruturada
    float xTempo = (bloco * 5) + metadeBloco - 20.0f;
    float yCentroTempo = windowHeight - 40.0f;
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    desenhaTextoHUDMultilinhas(xTempo, yCentroTempo + 5.0f, "TEMPO:\n" + std::string(bufferTempo));

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}

#endif // DESENHA_HUD_H