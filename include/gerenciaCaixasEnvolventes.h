#ifndef GERENCIA_CAIXAS_ENVOLVENTES_H
#define GERENCIA_CAIXAS_ENVOLVENTES_H

#include "dependencias.h"
#include "caixaEnvolvente.h"
#include "tanqueJogador.h"
#include "gerenciaColisao.h"

inline void inicializaCaixasEnvolventesMesa(
    std::vector<CaixaEnvolvente>& caixas)
{
    caixas.clear();

    // Torre branca
    caixas.push_back({
        -23.5f, -20.5f,
         13.5f,  16.5f,
          0.0f,   4.2f
    });

    // Dama branca
    caixas.push_back({
        -23.5f, -20.5f,
         17.5f,  20.5f,
          0.0f,   4.8f
    });

    // Peão branco
    caixas.push_back({
        -19.5f, -16.5f,
         19.5f,  22.5f,
          0.0f,   3.5f
    });

    // Torre preta
    caixas.push_back({
         23.5f, 26.5f,
        -12.5f, -9.5f,
          0.0f,  4.2f
    });

    // Dama preta
    caixas.push_back({
         17.5f, 20.5f,
        -12.5f, -9.5f,
          0.0f,  4.8f
    });

    // Peão preto
    caixas.push_back({
         20.5f, 23.5f,
        -16.5f, -13.5f,
          0.0f,  3.5f
    });
}

inline bool verificaColisaoTanqueComCaixasMesa(
    const Tanque& tanque,
    const std::vector<CaixaEnvolvente>& caixas)
{
    for (size_t i = 0; i < caixas.size(); ++i)
    {
        if (verificaColisaoTanqueCaixa(tanque, caixas[i]))
        {
            return true;
        }
    }

    return false;
}

inline bool resolveColisaoTanqueComCaixasMesa(
    Tanque& tanque,
    const std::vector<CaixaEnvolvente>& caixas,
    float xAnterior,
    float yAnterior)
{
    float xPretendido = tanque.x;
    float yPretendido = tanque.y;

    bool bloqueouX = false;
    bool bloqueouY = false;

    // Testa somente o movimento no eixo X
    tanque.x = xPretendido;
    tanque.y = yAnterior;

    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComCaixasMesa(tanque, caixas))
    {
        tanque.x = xAnterior;
        tanque.esfera.x = tanque.x;
        bloqueouX = true;
    }

    // Testa somente o movimento no eixo Y.
    // Mantém o resultado obtido no eixo X para permitir o deslizamento.
    tanque.y = yPretendido;

    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComCaixasMesa(tanque, caixas))
    {
        tanque.y = yAnterior;
        tanque.esfera.y = tanque.y;
        bloqueouY = true;
    }

    return bloqueouX || bloqueouY;
}

inline void desenhaCaixaEnvolvente(
    const CaixaEnvolvente& caixa)
{
    glBegin(GL_LINE_LOOP);
        glVertex3f(caixa.minX, caixa.minY, caixa.minZ);
        glVertex3f(caixa.maxX, caixa.minY, caixa.minZ);
        glVertex3f(caixa.maxX, caixa.maxY, caixa.minZ);
        glVertex3f(caixa.minX, caixa.maxY, caixa.minZ);
    glEnd();

    glBegin(GL_LINE_LOOP);
        glVertex3f(caixa.minX, caixa.minY, caixa.maxZ);
        glVertex3f(caixa.maxX, caixa.minY, caixa.maxZ);
        glVertex3f(caixa.maxX, caixa.maxY, caixa.maxZ);
        glVertex3f(caixa.minX, caixa.maxY, caixa.maxZ);
    glEnd();

    glBegin(GL_LINES);
        glVertex3f(caixa.minX, caixa.minY, caixa.minZ);
        glVertex3f(caixa.minX, caixa.minY, caixa.maxZ);

        glVertex3f(caixa.maxX, caixa.minY, caixa.minZ);
        glVertex3f(caixa.maxX, caixa.minY, caixa.maxZ);

        glVertex3f(caixa.maxX, caixa.maxY, caixa.minZ);
        glVertex3f(caixa.maxX, caixa.maxY, caixa.maxZ);

        glVertex3f(caixa.minX, caixa.maxY, caixa.minZ);
        glVertex3f(caixa.minX, caixa.maxY, caixa.maxZ);
    glEnd();
}

inline void renderizaCaixasEnvolventesMesa(
    const std::vector<CaixaEnvolvente>& caixas,
    bool exibir)
{
    if (!exibir)
    {
        return;
    }

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_LINE_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);

    for (const CaixaEnvolvente& caixa : caixas)
    {
        desenhaCaixaEnvolvente(caixa);
    }

    glPopAttrib();
}

#endif // GERENCIA_CAIXAS_ENVOLVENTES_H