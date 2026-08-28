#ifndef DEPURACAO_TANQUE_INIMIGO_H
#define DEPURACAO_TANQUE_INIMIGO_H

#include "esferaEnvolvente.h"
#include "dependencias.h"

inline void desenharEsferaEnvolventeInimigo(
    const EsferaEnvolvente& esfera
)
{
    const GLboolean iluminacaoEstavaAtiva =
        glIsEnabled(GL_LIGHTING);

    glDisable(GL_LIGHTING);

    glPushMatrix();

    glTranslatef(
        esfera.x,
        esfera.y,
        esfera.z
    );

    glColor3f(
        1.0f,
        1.0f,
        1.0f
    );

    glutWireSphere(
        esfera.raio,
        20,
        20
    );

    glPopMatrix();

    if (iluminacaoEstavaAtiva)
    {
        glEnable(GL_LIGHTING);
    }
}

#endif // DEPURACAO_TANQUE_INIMIGO_H