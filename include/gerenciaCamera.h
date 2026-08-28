#ifndef GERENCIA_CAMERA_H
#define GERENCIA_CAMERA_H

#include <cmath>
#include "dependencias.h"
#include "inicializaTanques.h"
#include "winampJanela.h"
extern int cameraMode;

inline void aplicarCamera(int w, int h)
{
    if (h == 0) h = 1;
    float ratio = (float)w / (float)h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);

    float fov = 42.0f;
    if (cameraMode == 2) fov = 28.0f; 
    if (cameraMode == 5) fov = 50.0f; // Câmera de Vigia / Segurança

    gluPerspective(fov, ratio, 1.0, 400.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    switch (cameraMode)
    {
        case 1:
            // 1. CÂMERA TÁTICA TOP-DOWN
            gluLookAt(0.0, 0.0, 155.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
            break;

        case 2:
            // 2. ZOOM TÁTICO
            gluLookAt(tanque.x, tanque.y - 12.0f, 80.0f, tanque.x, tanque.y, 0.0f, 0.0, 1.0, 0.0);
            break;

        case 3:
        {
            // 3. TERCEIRA PESSOA DINÂMICA
            float anguloRad = (90.0f + tanque.direcaoCanhao) * (float)M_PI / 180.0f;
            
            float distAtras = 18.0f;  
            float alturaCamera = 16.0f; 
            float avancoAlvo = 4.0f;  

            float eyeX = tanque.x - std::cos(anguloRad) * distAtras;
            float eyeY = tanque.y - std::sin(anguloRad) * distAtras;
            float eyeZ = alturaCamera;

            float targetX = tanque.x + std::cos(anguloRad) * avancoAlvo;
            float targetY = tanque.y + std::sin(anguloRad) * avancoAlvo;
            float targetZ = 1.0f;

            gluLookAt(eyeX, eyeY, eyeZ, targetX, targetY, targetZ, 0.0, 0.0, 1.0);
            break;
        }

        case 4:
        {
            // 4. ISOMÉTRICA SUDESTE (Antigo Modo 5 - Estável e Contrastado)
            float offsetIsoX = 55.0f;
            float offsetIsoY = -45.0f;
            float offsetIsoZ = 50.0f;
            gluLookAt(tanque.x + offsetIsoX, tanque.y + offsetIsoY, offsetIsoZ, 
                      tanque.x, tanque.y, 0.0f, 
                      0.0, 0.0, 1.0);
            break;
        }

        case 5:
            // 5. CÂMERA DE SEGURANÇA / VIGIA
            gluLookAt(0.0, -80.0, 35.0, 
                      tanque.x, tanque.y, 2.0, 
                      0.0, 0.0, 1.0);
            break;

        case 6:
        {
            // 6. PRIMEIRA PESSOA
            float anguloRad = (90.0f + tanque.direcaoCanhao) * (float)M_PI / 180.0f;
            float eyeX = tanque.x, eyeY = tanque.y, eyeZ = 1.8f;
            float targetX = eyeX + std::cos(anguloRad) * 10.0f;
            float targetY = eyeY + std::sin(anguloRad) * 10.0f;
            float targetZ = 1.5f;

            gluLookAt(eyeX, eyeY, eyeZ, targetX, targetY, targetZ, 0.0, 0.0, 1.0);
            break;
        }

        default:
            gluLookAt(0.0, 0.0, 89.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
            break;
    }
}

inline void reshape(int w, int h)
{
    if (h == 0) h = 1;

    int ladoQuadrado = (w < h) ? w : h;
    int margemX = (w - ladoQuadrado) / 2;
    int margemY = (h - ladoQuadrado) / 2;

    glViewport(margemX, margemY, ladoQuadrado, ladoQuadrado);
    aplicarCamera(ladoQuadrado, ladoQuadrado);

    if (hWinampDlg && isFullscreen3)
    {
        int larguraTela = GetSystemMetrics(SM_CXSCREEN);
        int posXDireita = larguraTela - 522; 
        SetWindowPos(hWinampDlg, HWND_TOPMOST, posXDireita, 10, 512, 290, SWP_SHOWWINDOW);
    }
}

#endif // GERENCIA_CAMERA_H