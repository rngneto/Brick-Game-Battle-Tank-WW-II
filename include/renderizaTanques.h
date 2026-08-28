#ifndef RENDERIZA_TANQUES_H
#define RENDERIZA_TANQUES_H

#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueBigChico.h"
#include "desenhaTanqueInimigo.h"

// ============================================================================
// FUNÇÃO AUXILIAR: BARRA DE VIDA 3D FLUTUANTE (COM BILLBOARDING)
// ============================================================================
inline void desenhaBarraDeVida3D(float x, float y, float zAltura, int vidaAtual, int vidaMaxima) {
    if (vidaAtual <= 0) return; // Se estiver destruído, não desenha a barra

    glPushMatrix();
    
    // Posiciona a barra flutuando logo acima do tanque
    glTranslatef(x, y, zAltura + 2.0f); 

    // ========================================================================
    // BILLBOARDING: Faz a barra sempre girar e olhar direto para a câmera!
    // ========================================================================
    float modelview[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, modelview);
    
    // Zera a rotação e a escala, mantendo apenas a posição (translação)
    modelview[0] = 1.0f; modelview[1] = 0.0f; modelview[2] = 0.0f;
    modelview[4] = 0.0f; modelview[5] = 1.0f; modelview[6] = 0.0f;
    modelview[8] = 0.0f; modelview[9] = 0.0f; modelview[10] = 1.0f;
    
    // Aplica a matriz modificada de volta
    glLoadMatrixf(modelview);
    // ========================================================================

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    float larguraBarra = 3.0f;
    float alturaBarra = 0.4f;
    float porcentagem = (float)vidaAtual / (float)vidaMaxima;
    if (porcentagem < 0.0f) porcentagem = 0.0f;
    if (porcentagem > 1.0f) porcentagem = 1.0f;

    float margem = 0.08f;   // espessura da moldura branca
    float margemMag = 0.14f; // espessura do brilho magenta por trás da moldura

    // 0. Glow externo em magenta (destaque neon por trás de tudo)
    glColor3f(1.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
        glVertex3f(-larguraBarra / 2.0f - margemMag, -margemMag, -0.02f);
        glVertex3f( larguraBarra / 2.0f + margemMag, -margemMag, -0.02f);
        glVertex3f( larguraBarra / 2.0f + margemMag, alturaBarra + margemMag, -0.02f);
        glVertex3f(-larguraBarra / 2.0f - margemMag, alturaBarra + margemMag, -0.02f);
    glEnd();

    // 1. Moldura branca fina (contraste entre o glow magenta e o fundo preto)
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glVertex3f(-larguraBarra / 2.0f - margem, -margem, -0.01f);
        glVertex3f( larguraBarra / 2.0f + margem, -margem, -0.01f);
        glVertex3f( larguraBarra / 2.0f + margem, alturaBarra + margem, -0.01f);
        glVertex3f(-larguraBarra / 2.0f - margem, alturaBarra + margem, -0.01f);
    glEnd();

    // 2. Fundo da barra em preto (vida perdida)
    glColor3f(0.05f, 0.05f, 0.05f);
    glBegin(GL_QUADS);
        glVertex3f(-larguraBarra / 2.0f, 0.0f, 0.0f);
        glVertex3f( larguraBarra / 2.0f, 0.0f, 0.0f);
        glVertex3f( larguraBarra / 2.0f, alturaBarra, 0.0f);
        glVertex3f(-larguraBarra / 2.0f, alturaBarra, 0.0f);
    glEnd();

    // 3. Frente da barra em magenta, com gradiente (base mais escura, topo com brilho esbranquiçado)
    float larguraAtual = larguraBarra * porcentagem;
    GLint shadeModelAnterior;
    glGetIntegerv(GL_SHADE_MODEL, &shadeModelAnterior); // guarda o estado atual pra não vazar pro resto do frame
    glShadeModel(GL_SMOOTH);
    glBegin(GL_QUADS);
        glColor3f(0.55f, 0.0f, 0.55f); // magenta escuro na base
        glVertex3f(-larguraBarra / 2.0f, 0.0f, 0.01f);
        glVertex3f((-larguraBarra / 2.0f) + larguraAtual, 0.0f, 0.01f);
        glColor3f(1.0f, 0.6f, 1.0f); // magenta claro/esbranquiçado no topo (brilho)
        glVertex3f((-larguraBarra / 2.0f) + larguraAtual, alturaBarra, 0.01f);
        glVertex3f(-larguraBarra / 2.0f, alturaBarra, 0.01f);
    glEnd();
    glShadeModel(shadeModelAnterior); // restaura o que estava antes, em vez de forçar GL_FLAT

    // 4. Marcadores em branco dividindo a barra em 3 níveis (33% e 66%)
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        for (int i = 1; i <= 2; ++i) {
            float xm = -larguraBarra / 2.0f + larguraBarra * (i / 3.0f);
            glVertex3f(xm, 0.0f, 0.02f);
            glVertex3f(xm, alturaBarra, 0.02f);
        }
    glEnd();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

// ============================================================================
// RENDERIZAÇÃO PRINCIPAL DE TANQUES E SUAS BARRAS DE VIDA
// ============================================================================
inline void renderizaTanques(
    const Tanque& tanque,
    Chefao& tigerII,
    BigChico& bigChico)
{
    // Desenha jogador e sua barra de vida
    if (tanque.vidaRestante > 0) {
        // Se estiver invencível, faz o tanque "piscar" a cada fração de segundo
        bool piscando = (tanque.tempoInvencivel > 0.0f) && ((int)(tanque.tempoInvencivel * 10) % 2 == 0);
        
        if (!piscando) {
            desenhaTanque(tanque.x, tanque.y, tanque.direcaoCanhao);
        }
        
        desenhaBarraDeVida3D(tanque.x, tanque.y, 1.0f, tanque.vidaRestante, VIDA_PADRAO_JOGADOR);
    }

    // Desenha Chefões e suas barras de vida
    if (tigerII.vidaRestante > 0) {
        panzer(tigerII.x, tigerII.y, tigerII.direcaoCanhao);
        desenhaBarraDeVida3D(tigerII.x, tigerII.y, 1.0f, tigerII.vidaRestante, VIDA_PADRAO_TIGER);
    }
    
    if (bigChico.vidaRestante > 0) {
        desenhaBigChico(bigChico.x, bigChico.y, bigChico.direcaoCanhao);
        desenhaBarraDeVida3D(bigChico.x, bigChico.y, 1.0f, bigChico.vidaRestante, VIDA_PADRAO_BIGCHICO);
    }

    // Desenha exército dinâmico e as barras de vida de cada inimigo comum
    for (const auto& inimigo : listaInimigos) {
        if (inimigo.vidaRestante > 0) {
            desenhaQualquerTanqueInimigo(inimigo);
            // Assumindo 3 como a vida padrão universal configurada para os inimigos comuns
            //desenhaBarraDeVida3D(inimigo.x, inimigo.y, 1.0f, inimigo.vidaRestante, 3);
        }
    }
}

#endif // RENDERIZA_TANQUES_H