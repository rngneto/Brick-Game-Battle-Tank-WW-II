#ifndef TANQUE_ALEMAO_ELITE_H
#define TANQUE_ALEMAO_ELITE_H

#include "tanqueAlemao.h"
#include "insigniaAlemanha.h"

inline void desenhaTanqueAlemaoElite(
    float x,
    float y,
    float direcao
)
{
    constexpr float escalaElite = 1.3f;
    constexpr float tamanhoInsignia = 1.0f;

    glPushMatrix();

    // Posiciona o tanque no cenário.[cite: 1]
    glTranslatef(x, y, 0.0f);

    // Aumenta todo o tanque em 30%.[cite: 1]
    glScalef(
        escalaElite,
        escalaElite,
        escalaElite
    );

    // Desenha o tanque na origem local.[cite: 1]
    desenhaTanqueAlemao(
        0.0f,
        0.0f,
        direcao
    );

    // Desenha a insígnia na parte superior.[cite: 1]
    glPushMatrix();

    glRotatef(
        direcao,
        0.0f,
        0.0f,
        1.0f
    );

    glTranslatef(
        0.0f,
        0.0f,
        1.01f
    );

    desenhaInsigniaAlemanha(tamanhoInsignia);

    glPopMatrix();
    glPopMatrix();
}

#endif // TANQUE_ALEMAO_ELITE_H