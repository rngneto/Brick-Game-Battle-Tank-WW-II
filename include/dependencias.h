#ifndef DEPENDENCIES_H
#define DEPENDENCIES_H

// ============================================================================
// CONFIGURAÇÕES DE OPENGLUT E PLATAFORMA
// ============================================================================
#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include <GLUT/glut.h>
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/glut.h>
    #include <GL/gl.h>
    #include <GL/glu.h>
#endif

// Garante M_PI nativo em compiladores como MSVC/Windows
#ifndef _USE_MATH_DEFINES
    #define _USE_MATH_DEFINES
#endif

// Definições de teclas de controle (para gerenciaTeclado.h)
#ifndef ESC
#define ESC 27
#endif
#ifndef SPACE
#define SPACE 32
#endif

// Garantia do valor de M_PI
#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

// ============================================================================
// BIBLIOTECAS PADRÃO DA LINGUAGEM
// ============================================================================
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// BIBLIOTECAS E SUPORTES DO SISTEMA (WINDOWS)
// ============================================================================
#include <mmsystem.h>
#include <windows.h>

// ============================================================================
// ARQUIVOS DE CABEÇALHO LÓGICOS (ORDEM DE DEPENDÊNCIA AJUSTADA)
// ============================================================================
#include "gameState.h"         
#include "modelo3D.h"
#include "desenhaCubo.h"
#include "esferaEnvolvente.h"
#include "gerenciaAudio.h"
#include "gerenciaBlocosTetris.h"
#include "gerenciaBomba.h"
#include "gerenciaBordasMesa.h"
#include "gerenciaCamera.h"
#include "gerenciaColisao.h"
#include "gerenciaDisparo.h"
#include "gerenciaMinas.h"

// Janela auxiliar e imagens puras declaradas antes de sistemas dependentes
#include "iniciaSegundaJanela.h" 

#include "gerenciaTeclado.h"
#include "gulagMinigame.h"
#include "iaAlemanha.h"
#include "iaChefao.h"
#include "iaItalia.h"
#include "iaJapao.h"
#include "inicializaJogo.h"
#include "inicializaTanques.h"
#include "tanqueBigChico.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include "textura.h"
#include "MenuUI.h"  

#endif // DEPENDENCIES_H