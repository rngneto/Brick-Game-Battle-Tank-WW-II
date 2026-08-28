#ifndef INSIGNIA_ALEMANHA_H
#define INSIGNIA_ALEMANHA_H

#include <cmath>
#include "dependencias.h"

// ============================================================================
// CÍRCULO BASE DA INSÍGNIA
// ============================================================================
inline void desenhaCirculoInsigniaAlemanha(float raio)
{
    constexpr int quantidadeSegmentos = 32;

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, 0.0f, 0.0f);

    for (int i = 0; i <= quantidadeSegmentos; ++i)
    {
        const float angulo =
            static_cast<float>(i) *
            (2.0f * static_cast<float>(M_PI) / static_cast<float>(quantidadeSegmentos));

        glVertex3f(
            raio * std::cos(angulo),
            raio * std::sin(angulo),
            0.0f
        );
    }

    glEnd();
}

// ============================================================================
// SÍMBOLO CENTRAL DA INSÍGNIA
// ============================================================================
inline void desenhaSimboloInsigniaAlemanha(float tamanho)
{
    const float espessura = tamanho * 0.03f;
    const float braco = tamanho * 0.12f;
    constexpr float planoZ = 0.001f;

    glColor3f(0.0f, 0.0f, 0.0f);

    glBegin(GL_QUADS);

    // Parte vertical central
    glVertex3f(-espessura, -braco, planoZ);
    glVertex3f( espessura, -braco, planoZ);
    glVertex3f( espessura,  braco, planoZ);
    glVertex3f(-espessura,  braco, planoZ);

    // Parte horizontal central
    glVertex3f(-braco, -espessura, planoZ);
    glVertex3f( braco, -espessura, planoZ);
    glVertex3f( braco,  espessura, planoZ);
    glVertex3f(-braco,  espessura, planoZ);

    // Braço superior
    glVertex3f(0.0f, braco - espessura, planoZ);
    glVertex3f(braco, braco - espessura, planoZ);
    glVertex3f(braco, braco + espessura, planoZ);
    glVertex3f(0.0f, braco + espessura, planoZ);

    // Braço direito
    glVertex3f(braco - espessura, -braco, planoZ);
    glVertex3f(braco + espessura, -braco, planoZ);
    glVertex3f(braco + espessura, 0.0f, planoZ);
    glVertex3f(braco - espessura, 0.0f, planoZ);

    // Braço inferior
    glVertex3f(-braco, -braco - espessura, planoZ);
    glVertex3f(0.0f, -braco - espessura, planoZ);
    glVertex3f(0.0f, -braco + espessura, planoZ);
    glVertex3f(-braco, -braco + espessura, planoZ);

    // Braço esquerdo
    glVertex3f(-braco - espessura, 0.0f, planoZ);
    glVertex3f(-braco + espessura, 0.0f, planoZ);
    glVertex3f(-braco + espessura, braco, planoZ);
    glVertex3f(-braco - espessura, braco, planoZ);

    glEnd();
}

// ============================================================================
// RENDERIZAÇÃO COMPLETA DA INSÍGNIA ALEMÃ
// ============================================================================
inline void desenhaInsigniaAlemanha(float tamanho)
{
    const GLboolean iluminacaoEstavaAtiva =
        glIsEnabled(GL_LIGHTING);

    glDisable(GL_LIGHTING);

    // Fundo branco
    glColor3f(1.0f, 1.0f, 1.0f);
    desenhaCirculoInsigniaAlemanha(tamanho * 0.42f);

    // Símbolo central rotacionado em 45 graus (padrão histórico)
    glPushMatrix();
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
    desenhaSimboloInsigniaAlemanha(tamanho * 1.6f);
    glPopMatrix();

    if (iluminacaoEstavaAtiva)
    {
        glEnable(GL_LIGHTING);
    }
}

#endif // INSIGNIA_ALEMANHA_H