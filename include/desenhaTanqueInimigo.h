#ifndef DESENHA_TANQUE_INIMIGO_H
#define DESENHA_TANQUE_INIMIGO_H

#include "desenhaTanqueInimigoBase.h"
#include "insigniaAlemanha.h"
#include "tanqueInimigo.h"

inline void desenhaQualquerTanqueInimigo(const TanqueInimigo& t)
{
    if (!t.vivo) return;

    // Inicializadas com magenta (cor de "erro" bem visível): se algum tipo
    // novo de inimigo for adicionado no futuro e esquecerem de tratá-lo
    // aqui embaixo, ele aparece na tela em vez de virar UB silencioso.
    CorRGB c1{1.00f, 0.00f, 1.00f};
    CorRGB c2{1.00f, 0.00f, 1.00f};
    CorRGB c3{1.00f, 0.00f, 1.00f};
    CorRGB c4{1.00f, 0.00f, 1.00f};

    // Paletas de Cor Baseadas no Tipo
    if (t.tipo == ALEMAO_COMUM || t.tipo == ALEMAO_ELITE) {
        c1 = {0.94f, 0.17f, 0.18f}; // Vermelho Alemanha
        c2 = {0.94f, 0.17f, 0.18f}; // Esteiras
        c3 = {0.10f, 0.10f, 0.10f}; // Canhão Preto
        c4 = {1.00f, 1.00f, 0.08f}; // Detalhe Amarelo
    } else if (t.tipo == ITALIANO) {
        c1 = {1.00f, 1.00f, 1.00f}; // Branco
        c2 = {1.00f, 1.00f, 1.00f};
        c3 = {0.00f, 0.57f, 0.21f}; // Verde Itália
        c4 = {0.80f, 0.16f, 0.21f}; // Vermelho Itália
    } else if (t.tipo == JAPONES) {
        c1 = {0.74f, 0.12f, 0.18f}; // Vermelho Japão
        c2 = {1.00f, 1.00f, 1.00f}; // Branco
        c3 = {1.00f, 1.00f, 1.00f};
        c4 = {1.00f, 1.00f, 1.00f};
    }
    // else: mantém o magenta de fallback definido acima

    // Tratamento de Escala para o Elite
    if (t.tipo == ALEMAO_ELITE) {
        glPushMatrix();
            glTranslatef(t.x, t.y, 0.0f);
            glScalef(1.3f, 1.3f, 1.3f);
            desenhaTanqueInimigoBase(0.0f, 0.0f, t.direcaoCanhao, c1, c2, c3, c4);
            glPushMatrix();
                glRotatef(t.direcaoCanhao, 0.0f, 0.0f, 1.0f);
                glTranslatef(0.0f, 0.0f, 1.01f);
                desenhaInsigniaAlemanha(1.0f);
            glPopMatrix();
        glPopMatrix();
    } 
    // Tanques Comuns
    else {
        desenhaTanqueInimigoBase(t.x, t.y, t.direcaoCanhao, c1, c2, c3, c4);
    }
}

#endif // DESENHA_TANQUE_INIMIGO_H