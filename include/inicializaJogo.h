#ifndef INICIALIZA_JOGO_H
#define INICIALIZA_JOGO_H

#include "dependencias.h"
#include <cstdio>

// ============================================================================
// DECLARAÇÕES EXTERNAS DE VARIÁVEIS GLOBAIS E MATERIAIS
// ============================================================================
extern int fps_desejado;
extern GLfloat light_pos[];
extern GLfloat light_Ka[];
extern GLfloat light_Kd[];
extern GLfloat light_Ks[];
extern GLfloat material_Ka[];
extern GLfloat material_Kd[];
extern GLfloat material_Ks[];
extern GLfloat material_Ke[];
extern GLfloat material_Se;
extern GLint apply_texture;
extern MenuUI menuUI;

// Variáveis globais para as novas texturas de interface e estatísticas de debriefing
inline GLuint bgDebriefingTexture = 0;
inline GLuint medalhaFebTexture = 0;
inline GLuint bgFase2LockTexture = 0;
inline GLuint bgVitoriaTexture = 0;

inline int inimigosAbatidosTotal = 0;
inline float tempoDeJogoSegundos = 0.0f;
inline int medalhasConquistadas = 1;

// Protótipo da função timer do jogo principal
void timer(int value);

// ============================================================================
// INICIALIZAÇÃO DE PARÂMETROS DO GLUT E DO AMBIENTE GRÁFICO
// ============================================================================
void init(void)
{
    // Inicializa o display com suporte a RGB, double-buffering e Z-buffering
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    // Registra o temporizador vinculado à taxa de quadros (framerate)
    glutTimerFunc(1000 / fps_desejado, timer, 0); 

    // ========================================================================
    // CONFIGURAÇÃO DA ILUMINAÇÃO (LUZ 0)
    // ========================================================================
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_Ka);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_Kd);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_Ks);

    // ========================================================================
    // CONFIGURAÇÃO DOS MATERIAIS
    // ========================================================================
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, material_Ka);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material_Kd);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, material_Ks);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, material_Ke);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, material_Se);

    glEnable(GL_LIGHTING); // Ativa o modelo de iluminação global
    glEnable(GL_LIGHT0);   // Ativa a Luz 0

    // ========================================================================
    // CONFIGURAÇÕES DE TEXTURA E RENDERIZAÇÃO
    // ========================================================================
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, apply_texture);
    glEnable(GL_TEXTURE_2D);

    // Ativa o sombreamento de Gouraud (Smooth)
    glShadeModel(GL_SMOOTH);

    // Ativa o Back-face Culling para otimização de faces ocultas
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    // Ativa o teste de profundidade (Z-buffer)
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // Define a cor de fundo padrão (carmesim soturno)
    glClearColor(0.15f, 0.02f, 0.03f, 1.0f);
    
    // ========================================================================
    // CARREGAMENTO DE MODELOS 3D, TEXTURAS E ANIMAÇÕES
    // ========================================================================
    printf("Loading 3D Models, Textures and Animations: ");
    
    animation = glmLoadAnimation("assets/models/Board/board.obj", Board, 1);
    animation->name = "Board";
    animations[Board] = animation;
    printf("- BOARD ");
    
    animation = glmLoadAnimation("assets/models/Board2/Board2.obj", Board2, 1);
    animation->name = "Board2";
    animations[Board2] = animation;
    printf("- BOARD2 ");    
    
    animation = glmLoadAnimation("assets/models/Board3/Board3.obj", Board3, 1);
    animation->name = "Board3";
    animations[Board3] = animation;
    printf("- BOARD3 \n");
    
    // ========================================================================
    // CARREGAMENTO DAS TEXTURAS DA TELA DE DEBRIEFING E BLOQUEIO DE FASES
    // ========================================================================
    bgDebriefingTexture = menuUI.LoadMenuTexture("assets/imagens/bg_debriefing.png");
    medalhaFebTexture    = menuUI.LoadMenuTexture("assets/imagens/feb.png");
    bgFase2LockTexture   = menuUI.LoadMenuTexture("assets/imagens/bg_fase2lock.png");
    bgVitoriaTexture     = menuUI.LoadMenuTexture("assets/imagens/bg_vitoria.png");       

    printf("- TEXTURAS DE INTERFACE E DEBRIEFING CARREGADAS\n");    
}

#endif // INICIALIZA_JOGO_H