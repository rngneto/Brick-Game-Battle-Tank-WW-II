#ifndef TECLADO_MOVIMENTO_H
#define TECLADO_MOVIMENTO_H

#include "tecladoComum.h"

inline float anguloAncorado(float ang)
{
    return std::round(ang / 90.0f) * 90.0f;
}

// Reaplica a esfera de colisão do tanque na posição atual e, na fase 1,
// resolve colisão contra bordas/caixas/cilindros da mesa. Usado tanto pelo
// movimento via teclado normal quanto pelas setas (special keys).
inline void resolveColisaoTanqueAtual(float xAnteriorTanque, float yAnteriorTanque)
{
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;
    tanque.esfera.z = 1.0f;
    tanque.esfera.raio = 2.0f;

    if (faseAtual == 1)
    {
        resolveColisaoTanqueComBordas(tanque, xAnteriorTanque, yAnteriorTanque);
        resolveColisaoTanqueComCaixasMesa(tanque, caixasEnvolventesMesa, xAnteriorTanque, yAnteriorTanque);
        resolveColisaoTanqueComCilindrosMesa(tanque, cilindrosEnvolventesMesa, xAnteriorTanque, yAnteriorTanque);
    }
}

// ============================================================================
// CONTROLES DE MOVIMENTAÇÃO (WASD / Q/E / R)
// ============================================================================
inline void processaMovimentoTanque(unsigned char key)
{
    float xAnteriorTanque = tanque.x;
    float yAnteriorTanque = tanque.y;
    bool tanqueMovido = false;

    bool vaiMover = false;
    int direcaoMovimento = 1;

    static float anguloFino = -1.0f;
    if (anguloFino < 0.0f)
        anguloFino = tanque.direcaoCanhao;

    static bool lockDirecao = false;
    if (key == 'l' || key == 'L')
    {
        lockDirecao = !lockDirecao;
        std::cout << "[SISTEMA] Trava de W (Lock): "
                  << (lockDirecao ? "LIGADA" : "DESLIGADA") << std::endl;
    }

    bool cameraNasCostas = (cameraMode == 3 || cameraMode == 6);
    bool modoAcelerador = cameraNasCostas || lockDirecao;

    switch (key)
    {
    case 'q':
    case 'Q':
        anguloFino += 7.5f;
        break;
    case 'e':
    case 'E':
        anguloFino -= 7.5f;
        break;
    case 'w':
    case 'W':
        if (!modoAcelerador)
        {
            anguloFino = 0.0f;
        }
        vaiMover = true;
        direcaoMovimento = 1;
        break;
    case 'a':
    case 'A':
        lockDirecao = false;
        if (!cameraNasCostas)
            anguloFino = 90.0f;
        else
            anguloFino = anguloAncorado(anguloFino) + 90.0f;

        vaiMover = true;
        break;
    case 's':
    case 'S':
        lockDirecao = false;
        if (!cameraNasCostas)
            anguloFino = 180.0f;
        else
            anguloFino = anguloAncorado(anguloFino) + 180.0f;

        vaiMover = true;
        break;
    case 'd':
    case 'D':
        lockDirecao = false;
        if (!cameraNasCostas)
            anguloFino = 270.0f;
        else
            anguloFino = anguloAncorado(anguloFino) - 90.0f;

        vaiMover = true;
        break;
    case 'r':
    case 'R':
        vaiMover = true;
        direcaoMovimento = -1;
        break;
    default:
        break;
    }

    while (anguloFino >= 360.0f)
        anguloFino -= 360.0f;
    while (anguloFino < 0.0f)
        anguloFino += 360.0f;

    tanque.direcaoCanhao = (int)anguloFino;

    if (vaiMover)
    {
        float rad = (90.0f + anguloFino) * (float)M_PI / 180.0f;
        tanque.x += std::cos(rad) * (tanque.velocidade * direcaoMovimento);
        tanque.y += std::sin(rad) * (tanque.velocidade * direcaoMovimento);
        tanqueMovido = true;
    }

    if (tanqueMovido)
    {
        resolveColisaoTanqueAtual(xAnteriorTanque, yAnteriorTanque);
        glutPostRedisplay();
    }
}

// ============================================================================
// CONTROLES GERAIS DE TANQUE (F1-F3 E MOVIMENTAÇÃO POR SETAS)
// ============================================================================
inline void processaControleTanqueSetas(int key)
{
    float xAnteriorTanque = tanque.x;
    float yAnteriorTanque = tanque.y;

    switch (key)
    {
    case GLUT_KEY_F1:
        animation_id = Board;
        keyframe = 1;
        break;
    case GLUT_KEY_F2:
        animation_id = Board2;
        keyframe = 1;
        break;
    case GLUT_KEY_F3:
        animation_id = Board3;
        keyframe = 1;
        break;
    case GLUT_KEY_UP:
        tanque.y += tanque.velocidade;
        tanque.direcaoCanhao = 0;
        break;
    case GLUT_KEY_DOWN:
        tanque.y -= tanque.velocidade;
        tanque.direcaoCanhao = 180;
        break;
    case GLUT_KEY_RIGHT:
        tanque.x += tanque.velocidade;
        tanque.direcaoCanhao = 270;
        break;
    case GLUT_KEY_LEFT:
        tanque.x -= tanque.velocidade;
        tanque.direcaoCanhao = 90;
        break;
    default:
        break;
    }

    resolveColisaoTanqueAtual(xAnteriorTanque, yAnteriorTanque);
    glutPostRedisplay();
}

#endif // TECLADO_MOVIMENTO_H
