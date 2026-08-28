#ifndef RENDERIZA_ESFERAS_H
#define RENDERIZA_ESFERAS_H

#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include "tanqueChefaoAlemanha.h"
#include "gerenciaMinas.h"

inline void renderEsferas(
    const Tanque& tanque,
    const Chefao& tigerII,
    const BigChico& bigChico,
    const std::vector<Mina>& minas,
    bool exibeEsferasDepuracao)
{
    if (!exibeEsferasDepuracao) return;

    if (tanque.vidaRestante > 0) desenharEsferaEnvolvente(tanque.esfera);
    if (tigerII.vidaRestante > 0) desenharEsferaEnvolventeChefao(tigerII.esferaChefao);
    if (bigChico.vidaRestante > 0) desenharEsferaEnvolventeBigChico(bigChico.esferaBigChico);

    for (const auto& inimigo : listaInimigos) {
        if (inimigo.vidaRestante > 0) {
            glDisable(GL_LIGHTING);
            glPushMatrix();
                glTranslatef(inimigo.esfera.x, inimigo.esfera.y, inimigo.esfera.z);
                glColor3f(1.0f, 1.0f, 1.0f);
                glutWireSphere(inimigo.esfera.raio, 20, 20);
            glPopMatrix();
            glEnable(GL_LIGHTING);
        }
    }

    for (const auto& mina : minas) {
        glDisable(GL_LIGHTING);
        glPushMatrix();
            glTranslatef(mina.esfera.x, mina.esfera.y, mina.esfera.z);
            glColor3f(1.0f, 0.0f, 0.0f);
            glutWireSphere(mina.esfera.raio, 20, 20);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }
}
#endif // RENDERIZA_ESFERAS_H