#ifndef TECLADO_CAMERA_H
#define TECLADO_CAMERA_H

#include "tecladoComum.h"

// ============================================================================
// SELEÇÃO DE CÂMERAS MILITARES ('1' A '6')
// ============================================================================
inline void processaSelecaoCamera(unsigned char key)
{
    if (key >= '1' && key <= '6')
    {
        cameraMode = key - '0';

        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);
        reshape(w, h);

        glutPostRedisplay();
    }

    if (cameraMode == 3 || cameraMode == 6)
    {
        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);
        reshape(w, h);
    }
}

#endif // TECLADO_CAMERA_H