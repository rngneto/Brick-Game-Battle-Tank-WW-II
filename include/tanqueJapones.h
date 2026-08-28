#ifndef TANQUE_JAPONES_H
#define TANQUE_JAPONES_H

#include "desenhaTanqueInimigoBase.h"

inline void desenhaTanqueJapones(
    float x,
    float y,
    float direcao
)
{
    constexpr CorRGB vermelhoJapao {
        0.7412f,
        0.1216f,
        0.1882f
    };

    constexpr CorRGB branco {
        1.0f,
        1.0f,
        1.0f
    };

    desenhaTanqueInimigoBase(
        x,
        y,
        direcao,
        vermelhoJapao,
        branco,
        branco,
        branco
    );
}

#endif // TANQUE_JAPONES_H