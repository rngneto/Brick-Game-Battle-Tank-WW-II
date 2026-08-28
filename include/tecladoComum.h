#ifndef TECLADO_COMUM_H
#define TECLADO_COMUM_H

#include <cmath>
#include <cstdlib>
#include <vector>
#include <iostream>
#include "gerenciaCaixasEnvolventes.h"
#include "gerenciaCilindrosEnvolventes.h"
#include "gerenciaBordasMesa.h"
#include "gulagMinigame.h"
#include "dependencias.h"
#include "MenuUI.h"
#include "gameState.h"

// ============================================================================
// DECLARAÇÕES EXTERNAS
// ============================================================================
extern Tanque tanque;
extern bool youWon;
extern bool youDied;
extern AudioManager audioManager;
extern std::vector<Bomba> balas;
extern std::vector<CaixaEnvolvente> caixasEnvolventesMesa;
extern std::vector<CilindroEnvolvente> cilindrosEnvolventesMesa;

extern int medalhasConquistadas;
extern int animation_id;
extern int keyframe;
extern int isFullscreen;
extern int windowWidth;
extern int windowHeight;
extern int windowPosX;
extern int windowPosY;
extern bool exibeEsferasDepuracao;
extern bool exibeWireframeColisao;
extern int cameraMode;
extern bool exibeWireframeBordas;
extern int faseAtual;
extern GameState currentState;

// Flags de controle de entrada — definidas em gerenciaTeclado.h,
// compartilhadas entre keyboard(), keyboardUp() e os módulos de teclado
extern bool espacoPressionadoGulag;
extern bool espacoPressionadoTanque;

// Protótipo do reshape para atualizar a câmera na hora que apertar a tecla
void reshape(int w, int h);

#endif // TECLADO_COMUM_H
