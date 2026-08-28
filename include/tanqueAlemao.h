#ifndef TANQUE_ALEMAO_H
#define TANQUE_ALEMAO_H

#include "desenhaTanqueInimigoBase.h"

inline void desenhaTanqueAlemao(
    float x,
    float y,
    float direcao
)
{
    constexpr CorRGB vermelhoAlemanha {
        0.9412f,
        0.1725f,
        0.1804f
    };

    constexpr CorRGB preto {
        0.10f,
        0.10f,
        0.10f
    };

    constexpr CorRGB amarelo {
        1.0f,
        1.0f,
        0.0824f
    };

    desenhaTanqueInimigoBase(
        x,
        y,
        direcao,
        vermelhoAlemanha,
        vermelhoAlemanha,
        preto,
        amarelo
    );
}

#endif // TANQUE_ALEMAO_H