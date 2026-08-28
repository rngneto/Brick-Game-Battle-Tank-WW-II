#ifndef RENDERIZA_CENA_OVERLAYS_H
#define RENDERIZA_CENA_OVERLAYS_H

#include "renderizaCenaGlobals.h"
#include "renderizaCenaEfeitos.h"

// Desenha os overlays finais do frame: filtro noturno da Fase 2, HUD e mira
// do tanque. Deve ser chamada por último, após desenhaEntidadesCena().
inline void desenhaOverlaysFinaisCena(int windowWidth, int windowHeight)
{
    if (faseAtual == 2)
    {
        desenhaFiltroNoturno(windowWidth, windowHeight, 0.38f);
    }

    if (!youDied && currentState == STATE_PLAYING && !jogoNoGulag)
    {
        desenhaHUD(windowWidth, windowHeight);
    }

    if (cameraMode == 6 && !youDied && tanque.vivo)
    {
        desenhaMiraTanque(windowWidth, windowHeight);
    }
}

#endif // RENDERIZA_CENA_OVERLAYS_H
