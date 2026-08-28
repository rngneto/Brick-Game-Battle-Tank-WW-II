#ifndef TANQUE_ITALIANO_H
#define TANQUE_ITALIANO_H

#include "desenhaTanqueInimigoBase.h"

inline void desenhaTanqueItaliano(
    float x,
    float y,
    float direcao
)
{
    constexpr CorRGB branco {
        1.0f,
        1.0f,
        1.0f
    };

    constexpr CorRGB verdeItalia {
        0.0f,
        0.5725f,
        0.2157f
    };

    constexpr CorRGB vermelhoItalia {
        0.8078f,
        0.1686f,
        0.2157f
    };

    desenhaTanqueInimigoBase(
        x,
        y,
        direcao,
        branco,
        branco,
        verdeItalia,
        vermelhoItalia
    );
}

#endif // TANQUE_ITALIANO_H