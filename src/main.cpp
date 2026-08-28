/*
 * Computacao Grafica
 * Codigo: Trabalho Final: Game 3D em OpenGL
 * Nome do Jogo: Brick Game - Battle Tank WW II
 * Autor: Raimundo Nonato Gomes Neto
 */

#include "dependencias.h"
#include "MenuUI.h"
#include "renderizaCena.h"
#include "gerenciaAudio.h"
#include "winampJanela.h"
#include "iniciaSegundaJanela.h"
#include "textura.h"

using std::string;
using std::stringstream;

// ============================================================================
// VARIÁVEIS GLOBAIS DA MÁQUINA DE ESTADOS E MENU
// ============================================================================
GameState currentState = STATE_MENU;
MenuUI menuUI;

bool fase2Desbloqueada = true;
int dificuldadeAtual = 2; // Padrão: Normal
bool youWon = false;
bool youDied = false;

int cameraMode = 1;
bool exibeEsferasDepuracao = false;

extern BigChico bigChico;

AudioManager audioManager;

int windowWidth = 800;
int windowHeight = 800;
int windowPosX = 50;
int windowPosY = 0;

std::vector<Mina> minas;
std::vector<CaixaEnvolvente> caixasEnvolventesMesa;
std::vector<CilindroEnvolvente> cilindrosEnvolventesMesa;

void ResetGame()
{
    // Padronizado: Chama as funções oficiais de reset
    resetarJogador();
    resetarChefaoTigerII();
    resetarBigChico();

    balas.clear();
    balasInimigas.clear();

    youWon = false;
    youDied = false;

    if (faseAtual == 1)
    {
        glDisable(GL_FOG);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    }
    else
    {
        glEnable(GL_FOG);
        glClearColor(0.01f, 0.01f, 0.01f, 1.0f);
    }

    inicializaListaInimigos(); 
}

// ============================================================================
// INTERCEPTADORES DO MOUSE
// ============================================================================
void mouseCallback(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);
        int ladoQuadrado = (w < h) ? w : h;
        int margemX = (w - ladoQuadrado) / 2;
        int margemY = (h - ladoQuadrado) / 2;

        float mouseX_Perfeito = (float)(x - margemX) * (800.0f / ladoQuadrado);
        float mouseY_Perfeito = 800.0f - ((float)(y - margemY) * (800.0f / ladoQuadrado));

        if (currentState != STATE_PLAYING)
        {
            menuUI.HandleClick(mouseX_Perfeito, mouseY_Perfeito, currentState);
        }
        else
        {
            std::cout << "[GAME] Tiro na coordenada X: " << x << " Y: " << y << std::endl;
        }
    }
}

void mousePassiveMotionCallback(int x, int y)
{
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    int ladoQuadrado = (w < h) ? w : h;
    int margemX = (w - ladoQuadrado) / 2;
    int margemY = (h - ladoQuadrado) / 2;

    float mouseX_Perfeito = (float)(x - margemX) * (800.0f / ladoQuadrado);
    float mouseY_Perfeito = 800.0f - ((float)(y - margemY) * (800.0f / ladoQuadrado));

    if (currentState != STATE_PLAYING)
    {
        menuUI.HandleHover(mouseX_Perfeito, mouseY_Perfeito);
    }
}

// ============================================================================
// INTERCEPTADOR DE ENTRADA DO MOUSE (AUTO-FOCO)
// ============================================================================
void mouseEntraJanelaCallback(int state)
{
    // Quando o ponteiro do mouse entra na área da janela principal...
    if (state == GLUT_ENTERED)
    {
        // Força o Windows a dar o foco do teclado para o jogo automaticamente!
        HWND hwnd = FindWindow(NULL, "Brick Game - Battle Tank WW II");
        if (hwnd)
        {
            SetForegroundWindow(hwnd);
            SetFocus(hwnd);
        }
    }
}

// ============================================================================
// FUNÇÃO PRINCIPAL (INICIALIZAÇÃO E LOOP DO GLUT)
// ============================================================================
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    // Inicialização do gerenciador de áudio
    audioManager.initialize();
    HINSTANCE hInstance = GetModuleHandle(NULL);

    // 1. JANELA DE INFORMAÇÕES DO JOGO (Em cima, na coluna da direita)
    glutInitWindowSize(512, window2Height);
    glutInitWindowPosition(window2PosX, 0); // Começa no topo da coluna (Y = 0)
    glutCreateWindow("Informacoes do Jogo [Use Setas <- / ->]");
    glClearColor(0, 0, 0, 1);

    initSecondWindow();
    glutDisplayFunc(displaySecondWindow);
    glutReshapeFunc(reshapeSecondWindow);
    glutKeyboardFunc(keyboardSecondWindow);
    glutSpecialFunc(specialKeysSecondWindow);

    // 2. JANELA DO WINAMP (Embaixo da janela de informações)
    HWND hwndWinamp = criarJanelaWinamp(hInstance, &audioManager);
    if (hwndWinamp)
    {
        SetWindowPos(hwndWinamp, HWND_TOP, window2PosX, 545, 530, 290, SWP_SHOWWINDOW);
    }

    // 3. Criação da janela principal do jogo (Esquerda)
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(windowPosX, windowPosY);
    int mainWindowId = glutCreateWindow("Brick Game - Battle Tank WW II");

    // Inicialização de texturas, recursos e estados do jogo
    initTextures();
    init();
    menuUI.Init();

    inicializaBandeirasHUD();
    inicializarFaseDoSave();

    inicializaColisoesTetris();
    inicializaBordasMesa();

    inicializaListaInimigos();
    inicializaPontosPatrulhaAlema();
    inicializaPontosPatrulhaJaponesa();
    inicializaPatrulhaItaliana();

    // Registro de callbacks da janela principal
    glutMouseFunc(mouseCallback);
    glutPassiveMotionFunc(mousePassiveMotionCallback);
    glutEntryFunc(mouseEntraJanelaCallback);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKeys);
    glutDisplayFunc(display);

    // Configuração de iluminação e materiais
    GLfloat light_position[] = {1.0, 1.0, 1.0, 0.0};
    GLfloat light_color[] = {0.0, 0.0, 1.0, 0.0};
    glLightfv(GL_LIGHT0, GL_AMBIENT_AND_DIFFUSE, light_color);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat mat_ambient_diffuse[] = {0.0, 0.0, 0.0, 0.0};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_ambient_diffuse);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_COLOR_MATERIAL);

    // Timers e foco inicial
    glutTimerFunc(0, tiroDeCanhao, 0);

    glutSetWindow(mainWindowId);
    glutShowWindow();
    glutEstablishOverlay();

    isFullscreen3 = 0;

    glutPostRedisplay();
    glutMainLoop();

    return EXIT_SUCCESS;
}