#ifndef GERENCIA_CILINDROS_ENVOLVENTES_H
#define GERENCIA_CILINDROS_ENVOLVENTES_H

#include <vector>
#include "cilindroEnvolvente.h"
#include "tanqueJogador.h"
#include "gerenciaColisao.h"

inline bool verificaColisaoTanqueComCilindrosMesa(
    const Tanque& tanque,
    const std::vector<CilindroEnvolvente>& cilindros)
{
    for (size_t i = 0; i < cilindros.size(); ++i)
    {
        if (verificaColisaoTanqueCilindro(tanque, cilindros[i]))
        {
            return true;
        }
    }
    return false;
}

inline bool resolveColisaoTanqueComCilindrosMesa(
    Tanque& tanque,
    const std::vector<CilindroEnvolvente>& cilindros,
    float xAnterior,
    float yAnterior)
{
    float xPretendido = tanque.x;
    float yPretendido = tanque.y;

    bool bloqueouX = false;
    bool bloqueouY = false;

    // Teste de colisão no eixo X aplicando o recuo em x e y
    tanque.x = xPretendido;
    tanque.y = yAnterior;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComCilindrosMesa(tanque, cilindros))
    {
        tanque.x = xAnterior - 0.5f;
        tanque.y = yAnterior - 0.5f;
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
        bloqueouX = true;
    }

    // Teste de colisão no eixo Y aplicando o recuo em x e y
    tanque.y = yPretendido;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComCilindrosMesa(tanque, cilindros))
    {
        tanque.x = xAnterior - 0.5f;
        tanque.y = yAnterior - 0.5f;
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
        bloqueouY = true;
    }

    return bloqueouX || bloqueouY;
}

inline void desenhaCilindroEnvolvente(const CilindroEnvolvente& cilindro)
{
    GLUquadric* quad = gluNewQuadric();
    gluQuadricDrawStyle(quad, GLU_LINE);

    glPushMatrix();
        glTranslatef(cilindro.centroX, cilindro.centroY, cilindro.minZ);
        float altura = cilindro.maxZ - cilindro.minZ;
        
        gluCylinder(quad, cilindro.raio, cilindro.raio, altura, 16, 2);
        gluDisk(quad, 0.0, cilindro.raio, 16, 2);

        glTranslatef(0.0f, 0.0f, altura);
        gluDisk(quad, 0.0, cilindro.raio, 16, 2);
    glPopMatrix();

    gluDeleteQuadric(quad);
}

inline void renderizaCilindrosEnvolventesMesa(
    const std::vector<CilindroEnvolvente>& cilindros,
    bool exibir)
{
    if (!exibir) return;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);

    for (const CilindroEnvolvente& cilindro : cilindros)
    {
        desenhaCilindroEnvolvente(cilindro);
    }

    glPopAttrib();
}

#endif // GERENCIA_CILINDROS_ENVOLVENTES_H