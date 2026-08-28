#ifndef DESENHA_CALHAS_PREDIO_H
#define DESENHA_CALHAS_PREDIO_H

#include "dependencias.h"
#include "desenhaPrimitivasPredios.h"

// ========================================================================
// CALHAS (BIQUEIRAS) E TUBULAÇÃO CILÍNDRICA DE ÁGUAS PLUVIAIS
// ========================================================================
inline void desenhaCalhasPredio(float x, float y, float l, float p, float h, float beiral) {
    float raioCalha = 0.055f;
    float raioTubo = 0.065f;
    float zCalha = h - 0.02f;

    float xCalhaEsquerda = x - beiral;
    float xCalhaDireita = x + l + beiral;
    float yFrente = y + beiral;
    float yFundo = y - p - beiral;
    float comprimentoLateral = yFrente - yFundo;
    float comprimentoFrontal = xCalhaDireita - xCalhaEsquerda;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
    glDisable(GL_TEXTURE_2D);

    // CORREÇÃO: Força a cor do metal/zinco escuro para a calha
    glColor3f(0.15f, 0.15f, 0.15f);

    // Garante que o cano vai limpar qualquer emissão de luz herdada da janela
    GLfloat semEmissao[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, semEmissao);

    // Calha lateral esquerda, paralela ao eixo Y.
    glPushMatrix();
        glTranslatef(xCalhaEsquerda, yFundo, zCalha);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        desenhaCilindroPredio(raioCalha, comprimentoLateral);
    glPopMatrix();

    // Calha lateral direita, paralela ao eixo Y.
    glPushMatrix();
        glTranslatef(xCalhaDireita, yFundo, zCalha);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        desenhaCilindroPredio(raioCalha, comprimentoLateral);
    glPopMatrix();

    // Coletor traseiro: une as duas calhas atrás do prédio.
    glPushMatrix();
        glTranslatef(xCalhaEsquerda, yFundo, zCalha);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        desenhaCilindroPredio(raioCalha, comprimentoFrontal);
    glPopMatrix();

    // Cano vertical no canto traseiro direito.
    glPushMatrix();
        glTranslatef(xCalhaDireita, yFundo, 0.0f);
        desenhaCilindroPredio(raioTubo, zCalha);
    glPopMatrix();

    // Saída horizontal direcionada para trás do prédio.
    glPushMatrix();
        glTranslatef(xCalhaDireita, yFundo, raioTubo);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        desenhaCilindroPredio(raioTubo, 0.28f);
    glPopMatrix();

    glPopAttrib();
}

#endif // DESENHA_CALHAS_PREDIO_H
