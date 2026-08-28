#ifndef RENDERIZA_CENA_GLOBALS_H
#define RENDERIZA_CENA_GLOBALS_H

#include <iostream>
#include <vector>
#include "dependencias.h"
#include "gameState.h"
#include "MenuUI.h"
#include "faseJogo.h"
#include "desenhaHolofotes.h"
#include "desenhaMira.h"
#include "iaGeral.h"
#include <chrono>
#include <algorithm>
#include "desenhaHUD.h"
#include "caixaEnvolvente.h"
#include "cilindroEnvolvente.h"
#include "esferaEnvolvente.h"
#include "tanqueBigChico.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"

#include "atualizaEsferas.h"
#include "fisicaDeteccao.h"
#include "gerenciaBordasMesa.h"
#include "gerenciaColisao.h"
#include "gerenciaColisaoGrade.h"
#include "processaColisoesCena.h"
#include "renderizaConstantes.h"

#include "gerenciaAudio.h"
#include "gerenciaBomba.h"
#include "gerenciaCaixasEnvolventes.h"
#include "gerenciaCamera.h"
#include "gerenciaCilindrosEnvolventes.h"
#include "gerenciaMinas.h"
#include "gulagMinigame.h"
#include "renderizaTelaVitoria.h"
#include "desenhaCampo.h"
#include "desenhaDetalhesMapa.h"
#include "desenhaDetalhesMesa.h"
#include "desenhaMapa.h"
#include "desenhaMesaSinuca.h"
#include "desenhaTerrenoExterior.h"
#include "prediosBunker.h"
#include "materiaisFase2.h"

#include "iaAlemanha.h"
#include "iaChefao.h"
#include "iaItalia.h"
#include "iaJapao.h"

#include "renderizaAvioes.h"
#include "renderizaEsferas.h"
#include "renderizaMunicao.h"
#include "renderizaTanques.h"

extern bool use_texture;
extern bool use_light;
extern bool use_gouraud;

extern bool youDied;
extern bool exibeEsferasDepuracao;
extern bool exibeWireframeColisao;

extern float R;
extern float G;
extern float B;

extern float posx;
extern float posy;
extern float posz;

extern float rotx;
extern float roty;
extern float rotz;

extern int animation_id;

extern Tanque tanque;
extern Chefao tigerII;
extern BigChico bigChico;

extern std::vector<Mina> minas;
extern std::vector<Bomba> balas;
extern std::vector<BombaInimiga> balasInimigas;
extern std::vector<CaixaEnvolvente> caixasEnvolventesMesa;
extern std::vector<CilindroEnvolvente> cilindrosEnvolventesMesa;

extern GLuint bgDebriefingTexture;
extern GLuint medalhaFebTexture;
extern GLuint bgFase2LockTexture;
extern int inimigosAbatidosTotal;
extern float tempoDeJogoSegundos;
extern int medalhasConquistadas;

// Variáveis globais para o cronômetro preciso da Fase 1
inline std::chrono::steady_clock::time_point inicioFase1Time;
inline bool cronometroFase1Ativo = false;

extern AudioManager audioManager;
void drawAnimation(int id, GLuint mode);

// Conectores Globais do Menu
extern GameState currentState;
extern MenuUI menuUI;
extern bool fase2Desbloqueada;

// Variáveis globais de estatísticas da Fase 1
extern int inimigosAbatidosTotal;
extern float tempoDeJogoSegundos;
extern int medalhasConquistadas;
extern GLuint bgDebriefingTexture;
extern GLuint medalhaFebTexture;

#endif // RENDERIZA_CENA_GLOBALS_H
