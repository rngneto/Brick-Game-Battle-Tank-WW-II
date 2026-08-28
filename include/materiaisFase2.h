#ifndef MATERIAIS_FASE2_H
#define MATERIAIS_FASE2_H
#include <cmath>
#include "dependencias.h"
#include "desenhaHolofotes.h"

extern int cameraMode;

inline void configuraIluminacaoFase2()
{
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Apenas visões 100% superiores (Top-down e Zoom) usam iluminação neutra
    bool cameraNeutra = (cameraMode == 1 || cameraMode == 2);

    GLfloat globalAmbient[4];
    GLfloat luz0Ambiente[4];
    GLfloat luz0Difusa[4];

    if (cameraNeutra)
    {
        // Visão tática superior: Iluminação clara e uniforme
        globalAmbient[0] = 0.22f; globalAmbient[1] = 0.22f; globalAmbient[2] = 0.22f; globalAmbient[3] = 1.0f;
        luz0Ambiente[0]  = 0.04f; luz0Ambiente[1]  = 0.04f; luz0Ambiente[2]  = 0.04f; luz0Ambiente[3]  = 1.0f;
        luz0Difusa[0]    = 0.28f; luz0Difusa[1]    = 0.28f; luz0Difusa[2]    = 0.28f; luz0Difusa[3]    = 1.0f;
    }
    else
    {
        // Visão imersiva e isométricas (Modos 3, 4, 5, 6, 7): Noturno escuro e contrastado
        globalAmbient[0] = 0.15f; globalAmbient[1] = 0.10f; globalAmbient[2] = 0.10f; globalAmbient[3] = 1.0f;
        luz0Ambiente[0]  = 0.03f; luz0Ambiente[1]  = 0.015f; luz0Ambiente[2] = 0.015f; luz0Ambiente[3] = 1.0f;
        
        // Difusa equilibrada para evitar o estouro de luz frontal no Modo 4
        luz0Difusa[0]    = 0.16f; luz0Difusa[1]    = 0.12f; luz0Difusa[2]    = 0.12f; luz0Difusa[3]    = 1.0f;
    }
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    // LUA: Luz direcional (w = 0.0f) vindo da diagonal superior Nordeste
    GLfloat posLua[] = { 1.0f, 1.0f, 1.0f, 0.0f }; 
    
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz0Ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz0Difusa);
    glLightfv(GL_LIGHT0, GL_POSITION, posLua);

    // LUZ 1 (Poste Central)
    GLfloat luzPosteAmbiente[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat luzPosteDifusa[]   = { 0.95f, 0.65f, 0.20f, 1.0f };
    
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_AMBIENT, luzPosteAmbiente);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luzPosteDifusa);
    
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.015f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.004f);

    // LUZ 2 (Aura do Tanque do Jogador)
    GLfloat luzPlayerDifusa[] = { 0.5f, 0.6f, 0.8f, 1.0f }; 
    glEnable(GL_LIGHT2);
    glLightfv(GL_LIGHT2, GL_AMBIENT, luzPosteAmbiente);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, luzPlayerDifusa);
    
    glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.015f);
    glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.003f);
}

inline void atualizaPosicaoLuzesFase2(float playerX, float playerY)
{
    // Reancora a luz direcional da Lua no espaço do mundo
    GLfloat posLua[] = { 1.0f, 1.0f, 1.0f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, posLua);

    // Efeito procedural de oscilação harmônica (flicker)
    float t = (float)glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float flicker = 0.80f + 0.20f * sinf(t * 9.0f) * sinf(t * 2.7f);

    GLfloat luzPosteDifusaFlicker[] = { 0.95f * flicker, 0.65f * flicker, 0.20f * flicker, 1.0f };
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luzPosteDifusaFlicker);

    // Posição física do poste
    GLfloat posPoste1[] = { 0.0f, 25.0f, 8.0f, 1.0f }; 
    glLightfv(GL_LIGHT1, GL_POSITION, posPoste1);
    
    // Posição física da luz do jogador
    GLfloat posPlayer[] = { playerX, playerY, 6.0f, 1.0f };
    glLightfv(GL_LIGHT2, GL_POSITION, posPlayer);
}

inline void desfazIluminacaoFase2()
{
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    
    // Restaura o ambiente global padrão e neutro
    GLfloat globalAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
    
    // Restaura LIGHT0 com luz branca limpa
    GLfloat luz0PadraoAmbiente[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat luz0PadraoDifusa[]   = { 0.8f, 0.8f, 0.8f, 1.0f };
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, luz0PadraoAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luz0PadraoDifusa);
    
    // Desliga todas as luzes pontuais e holofotes secundários
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHT2);
    glDisable(GL_LIGHT3);
    glDisable(GL_LIGHT4);
    glDisable(GL_LIGHT5);
    glDisable(GL_LIGHT6);
}

inline void materialTanquesMetalicos()
{
    GLfloat matSpecular[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 60.0f);
}

#endif // MATERIAIS_FASE2_H