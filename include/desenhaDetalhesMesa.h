#ifndef DETALHES_MESA_H
#define DETALHES_MESA_H

#include <vector>

// Inclusão das Peças de Xadrez
#include "desenhaPecasXadrez.h"

// Inclusão dos submódulos extraídos
#include "desenhaDetalhesDocumentos.h"
#include "desenhaDetalhesFerramentas.h"
#include "desenhaDetalhesMilitares.h"
#include "desenhaCopoECharuto.h"

// =============================================================================
// RENDERIZAÇÃO MESTRA DE TODOS OS DETALHES DA MESA
// =============================================================================
inline void renderizaTodosDetalhesMesa(std::vector<CilindroEnvolvente>& cilindros, std::vector<CaixaEnvolvente>& caixas) {
    cilindros.clear();
    if (cilindros.size() < 8) cilindros.resize(8); // 6 peças de xadrez + 1 lupa + 1 bússola = 8

    caixas.clear();
    if (caixas.size() < 7) caixas.resize(7); // 2 lápis + 4 munições + 1 dogtag = 7 caixas

    int idxCil = 0;
    int idxCax = 0;

    // Documentos visuais sem colisão
    desenhaDocumentoBrasil(-28.0f,  26.0f,  12.0f, 7.5f, 9.5f);
    desenhaDocumentoJapao(  28.0f,  26.0f, -10.0f, 7.5f, 9.5f);
    desenhaDocumentoItalia(-28.0f, -20.0f,   8.0f, 7.5f, 9.5f);
    desenhaDocumentoAlemanha(28.0f, -20.0f, -14.0f, 7.5f, 9.5f);
    
    // Copo posicionado estrategicamente na borda superior
    desenhaCopoWhisky(-18.0f, -50.5f, 2.5f);

    // Charuto repousando na lateral da tabela
    desenhaCharuto(7.0f, -47.8f, 2.7f, 25.0f);


    // DogTags com caixa envolvente integrada
    desenhaDogTags(-25.0f, -18.0f, 35.0f, &caixas[idxCax++]);

    // ITENS DEITADOS (Usam Caixas Envolventes)
    desenhaLapisTatico(-34.0f, 15.0f, 40.0f, true,  &caixas[idxCax++]);
    desenhaLapisTatico(-32.0f, 13.0f, 35.0f, false, &caixas[idxCax++]);

    desenhaCapsulaMunicao(-20.0f, 18.0f, 35.0f, &caixas[idxCax++]);
    desenhaCapsulaMunicao(-18.0f, 16.0f, 60.0f, &caixas[idxCax++]);
    desenhaCapsulaMunicao( 21.0f,-12.0f,-25.0f, &caixas[idxCax++]);
    desenhaCapsulaMunicao( 26.0f,-10.0f,-10.0f, &caixas[idxCax++]);

    // LUPA MILITAR (Usa Cilindro Envolvente)
    desenhaLupaMilitar(-6.8f, 24.2f, 45.0f, &cilindros[idxCil++]);
    // BÚSSOLA MILITAR (Usa Cilindro Envolvente)
    desenhaBussolaMilitar(20.0f, 22.0f, 15.0f, &cilindros[idxCil++]);

    // PEÇAS DE XADREZ (Usam Cilindros Envolventes)
    const float ESCALA_PECAS = 2.5f;

    glPushMatrix();
        glScalef(ESCALA_PECAS, ESCALA_PECAS, ESCALA_PECAS);
        desenhaTorreXadrez(-22.0f / ESCALA_PECAS, 15.0f / ESCALA_PECAS, 0.0f, true, &cilindros[idxCil++]);
    glPopMatrix();

    glPushMatrix();
        glScalef(ESCALA_PECAS, ESCALA_PECAS, ESCALA_PECAS);
        desenhaDamaXadrez(-22.0f / ESCALA_PECAS, 19.0f / ESCALA_PECAS, 15.0f, true, &cilindros[idxCil++]);
    glPopMatrix();

    glPushMatrix();
        glScalef(ESCALA_PECAS, ESCALA_PECAS, ESCALA_PECAS);
        desenhaPeaoXadrez(-18.0f / ESCALA_PECAS, 21.0f / ESCALA_PECAS, 0.0f, true, &cilindros[idxCil++]);
    glPopMatrix();

    glPushMatrix();
        glScalef(ESCALA_PECAS, ESCALA_PECAS, ESCALA_PECAS);
        desenhaTorreXadrez(25.0f / ESCALA_PECAS, -11.0f / ESCALA_PECAS, 45.0f, false, &cilindros[idxCil++]);
    glPopMatrix();

    glPushMatrix();
        glScalef(ESCALA_PECAS, ESCALA_PECAS, ESCALA_PECAS);
        desenhaDamaXadrez(19.0f / ESCALA_PECAS, -11.0f / ESCALA_PECAS, -45.0f, false, &cilindros[idxCil++]);
    glPopMatrix();

    glPushMatrix();
        glScalef(ESCALA_PECAS, ESCALA_PECAS, ESCALA_PECAS);
        desenhaPeaoXadrez(22.0f / ESCALA_PECAS, -15.0f / ESCALA_PECAS, 0.0f, false, &cilindros[idxCil++]);
    glPopMatrix();
}

#endif // DETALHES_MESA_H