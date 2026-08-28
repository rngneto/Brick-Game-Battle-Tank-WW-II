#ifndef RENDERIZA_CENA_ENTIDADES_H
#define RENDERIZA_CENA_ENTIDADES_H

#include "renderizaCenaGlobals.h"

// Desenha as entidades da cena (animação da mesa, tanques, esferas
// envolventes, munição) e processa as colisões do frame. Deve ser chamada
// logo após desenhaCenarioDeFundo(), usando o "mode" por ela retornado.
inline void desenhaEntidadesCena(GLuint mode)
{
    if (faseAtual == 1)
    {
        glPushMatrix();
        glScaled(10, 10, 0);
        glTranslated(posx, posy, posz);
        glRotated(rotx, 1.0f, 0.0f, 0.0f);
        glRotated(roty, 0.0f, 1.0f, 0.0f);
        glRotated(rotz, 0.0f, 0.0f, 1.0f);
        drawAnimation(animation_id, mode);
        glPopMatrix();

        renderizaTodosDetalhesMesa(cilindrosEnvolventesMesa, caixasEnvolventesMesa);
        aplicarMelhoriasESombrasMesa();
        desenhaBlocoCenario();
    }

    float velocidadeOriginalTanque = tanque.velocidade;

    if (faseAtual == 2)
    {
        materialTanquesMetalicos();
    }

    renderizaTanques(tanque, tigerII, bigChico);
    atualizaEsferasEnvolventes();

    if (faseAtual == 2)
    {
        verificaColisaoTanqueLimiteMundo(tanque);
    }

    renderEsferas(tanque, tigerII, bigChico, minas, exibeEsferasDepuracao);
    renderWireframeColisao(exibeWireframeColisao);

    if (faseAtual == 1)
    {
        renderizaCaixasEnvolventesMesa(caixasEnvolventesMesa, exibeWireframeColisao);
        renderizaCilindrosEnvolventesMesa(cilindrosEnvolventesMesa, exibeWireframeColisao);
        renderWireframeBordas(exibeWireframeColisao);
    }
    else if (faseAtual == 2 && exibeWireframeColisao)
    {
        auto desenhaCaixaDebug = [](float minX, float maxX, float minY, float maxY)
        {
            glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_POLYGON_BIT | GL_LINE_BIT);
            glDisable(GL_LIGHTING);
            glDisable(GL_TEXTURE_2D);
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            glColor3f(0.0f, 1.0f, 0.0f);
            glLineWidth(2.0f);

            glBegin(GL_QUADS);
            glVertex3f(minX, minY, 6.0f);
            glVertex3f(maxX, minY, 6.0f);
            glVertex3f(maxX, maxY, 6.0f);
            glVertex3f(minX, maxY, 6.0f);
            glVertex3f(minX, minY, 0.0f);
            glVertex3f(maxX, minY, 0.0f);
            glVertex3f(maxX, maxY, 0.0f);
            glVertex3f(minX, maxY, 0.0f);
            glEnd();
            glPopAttrib();
        };

        desenhaCaixaDebug(-102.0f, -100.0f, -62.0f, 62.0f);
        desenhaCaixaDebug(100.0f, 102.0f, -62.0f, 62.0f);
        desenhaCaixaDebug(-102.0f, 102.0f, -62.0f, -60.0f);
        desenhaCaixaDebug(-102.0f, -15.4f, 60.0f, 62.0f);
        desenhaCaixaDebug(-15.4f, -12.6f, 59.2f, 62.8f);
        desenhaCaixaDebug(-12.6f, 0.0f, 60.5f, 61.5f);
        desenhaCaixaDebug(12.6f, 15.4f, 59.2f, 62.8f);
        desenhaCaixaDebug(15.4f, 102.0f, 60.0f, 62.0f);
    }

    renderMunicaoPlayer(balas, youDied, exibeEsferasDepuracao);
    renderMunicaoInimiga(balasInimigas, exibeEsferasDepuracao);

    processaTodasColisoes(velocidadeOriginalTanque);

    if (faseAtual == 1)
    {
        atualizarE_RenderizarBolaPunicao(tanque);
    }
}

#endif // RENDERIZA_CENA_ENTIDADES_H
