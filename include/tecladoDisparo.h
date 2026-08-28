#ifndef TECLADO_DISPARO_H
#define TECLADO_DISPARO_H

#include "tecladoComum.h"

// ============================================================================
// DISPARO DE PROJÉTEIS
// ============================================================================
inline void processaDisparoTanque()
{
    if (tanque.vivo && !espacoPressionadoTanque)
    {
        espacoPressionadoTanque = true;

        audioManager.playAudio(TRACK9);
        Bomba novaBala;
        novaBala.tiroAtivo = true;
        novaBala.xInicial = tanque.x;
        novaBala.yInicial = tanque.y;
        novaBala.zInicial = 1;
        novaBala.velocidadeTiro = 0.2f;
        novaBala.alcanceTiro = 65;
        novaBala.direcaoTiro = tanque.direcaoCanhao;
        novaBala.corMunicao = 1;

        float anguloRad = (90.0f + tanque.direcaoCanhao) * (float)M_PI / 180.0f;
        float distanciaPontaCanhao = 2.0f;

        novaBala.xInicial += distanciaPontaCanhao * std::cos(anguloRad);
        novaBala.yInicial += distanciaPontaCanhao * std::sin(anguloRad);

        balas.push_back(novaBala);
        glutPostRedisplay();
    }
}

#endif // TECLADO_DISPARO_H
