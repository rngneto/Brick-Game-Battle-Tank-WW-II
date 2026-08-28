#ifndef ATUALIZA_ESFERAS_H
#define ATUALIZA_ESFERAS_H

#include "renderizaConstantes.h"
#include "tanqueBigChico.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"

inline void atualizaEsferasEnvolventes()
{
    tigerII.esferaChefao.x = tigerII.x;
    tigerII.esferaChefao.y = tigerII.y + OFFSET_Y_TIGER;
    tigerII.esferaChefao.z = OFFSET_Z_PADRAO;
    tigerII.esferaChefao.raio = RAIO_ESFERA_CHEFÃO;

    bigChico.esferaBigChico.x = bigChico.x;
    bigChico.esferaBigChico.y = bigChico.y - OFFSET_Y_TIGER;
    bigChico.esferaBigChico.z = OFFSET_Z_PADRAO;
    bigChico.esferaBigChico.raio = RAIO_ESFERA_CHEFÃO;

    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;
    tanque.esfera.z = OFFSET_Z_PADRAO;
    tanque.esfera.raio = RAIO_ESFERA_COMUM;

    for (auto& inimigo : listaInimigos) {
        inimigo.esfera.x = inimigo.x;
        inimigo.esfera.y = inimigo.y;
        inimigo.esfera.z = OFFSET_Z_PADRAO;
    }
}
#endif // ATUALIZA_ESFERAS_H