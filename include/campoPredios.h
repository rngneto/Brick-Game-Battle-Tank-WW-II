#ifndef CAMPO_PREDIOS_H
#define CAMPO_PREDIOS_H

#include "dependencias.h"
#include "campoConstantes.h"
#include "ambienteCeu.h" // reaproveita pseudoAleatorio()

// Desenha um barracão com porta e janelas na fachada frontal (voltada para -Y)
inline void desenhaBarracaoCampo(float xCentro, float yCentro, int semente) {
    float variacaoTamanho = 0.85f + pseudoAleatorio(semente) * 0.3f;
    float largura      = CAMPO_PREDIO_LARGURA * variacaoTamanho;
    float profundidade  = CAMPO_PREDIO_PROFUNDIDADE;
    float altura        = CAMPO_PREDIO_ALTURA;

    float tomVariacao = pseudoAleatorio(semente + 1) * 0.08f - 0.04f;
    float corR = 0.72f + tomVariacao, corG = 0.47f + tomVariacao, corB = 0.20f + tomVariacao;

    float meiaLarg = largura * 0.5f, meiaProf = profundidade * 0.5f;

    glPushMatrix();
    glTranslatef(xCentro, yCentro, 0.0f);

    // Corpo do barracão
    glColor3f(corR, corG, corB);
    glBegin(GL_QUADS);
        // Frente (-Y)
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-meiaLarg, -meiaProf, 0.0f);
        glVertex3f( meiaLarg, -meiaProf, 0.0f);
        glVertex3f( meiaLarg, -meiaProf, altura);
        glVertex3f(-meiaLarg, -meiaProf, altura);
        // Trás (+Y)
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f( meiaLarg,  meiaProf, 0.0f);
        glVertex3f(-meiaLarg,  meiaProf, 0.0f);
        glVertex3f(-meiaLarg,  meiaProf, altura);
        glVertex3f( meiaLarg,  meiaProf, altura);
        // Esquerda (-X)
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-meiaLarg,  meiaProf, 0.0f);
        glVertex3f(-meiaLarg, -meiaProf, 0.0f);
        glVertex3f(-meiaLarg, -meiaProf, altura);
        glVertex3f(-meiaLarg,  meiaProf, altura);
        // Direita (+X)
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f( meiaLarg, -meiaProf, 0.0f);
        glVertex3f( meiaLarg,  meiaProf, 0.0f);
        glVertex3f( meiaLarg,  meiaProf, altura);
        glVertex3f( meiaLarg, -meiaProf, altura);
    glEnd();

    // Telhado (duas águas)
    float alturaCumeeira = altura + 1.1f;
    glColor3f(0.30f, 0.16f, 0.10f);
    glBegin(GL_QUADS);
        glNormal3f(0.0f, -0.6f, 0.8f);
        glVertex3f(-meiaLarg, -meiaProf, altura);
        glVertex3f( meiaLarg, -meiaProf, altura);
        glVertex3f( meiaLarg,  0.0f, alturaCumeeira);
        glVertex3f(-meiaLarg,  0.0f, alturaCumeeira);

        glNormal3f(0.0f, 0.6f, 0.8f);
        glVertex3f( meiaLarg,  meiaProf, altura);
        glVertex3f(-meiaLarg,  meiaProf, altura);
        glVertex3f(-meiaLarg,  0.0f, alturaCumeeira);
        glVertex3f( meiaLarg,  0.0f, alturaCumeeira);
    glEnd();

    // Porta (fachada frontal, centralizada)
    glDisable(GL_LIGHTING);
    glColor3f(0.12f, 0.08f, 0.05f);
    float largPorta = largura * 0.14f, altPorta = altura * 0.65f;
    glBegin(GL_QUADS);
        glVertex3f(-largPorta * 0.5f, -meiaProf - 0.02f, 0.0f);
        glVertex3f( largPorta * 0.5f, -meiaProf - 0.02f, 0.0f);
        glVertex3f( largPorta * 0.5f, -meiaProf - 0.02f, altPorta);
        glVertex3f(-largPorta * 0.5f, -meiaProf - 0.02f, altPorta);
    glEnd();

    // Janelas (dos dois lados da porta)
    glColor3f(0.55f, 0.65f, 0.60f);
    int numJanelasPorLado = 2;
    float largJanela = largura * 0.10f, altJanela = altura * 0.35f;
    float zJanela = altura * 0.45f;

    for (int lado = -1; lado <= 1; lado += 2) {
        for (int j = 0; j < numJanelasPorLado; ++j) {
            float t = (float)(j + 1) / (numJanelasPorLado + 1);
            float x = lado * (largPorta * 0.5f + t * (meiaLarg - largPorta * 0.5f - largJanela));

            glBegin(GL_QUADS);
                glVertex3f(x - largJanela * 0.5f, -meiaProf - 0.02f, zJanela - altJanela * 0.5f);
                glVertex3f(x + largJanela * 0.5f, -meiaProf - 0.02f, zJanela - altJanela * 0.5f);
                glVertex3f(x + largJanela * 0.5f, -meiaProf - 0.02f, zJanela + altJanela * 0.5f);
                glVertex3f(x - largJanela * 0.5f, -meiaProf - 0.02f, zJanela + altJanela * 0.5f);
            glEnd();
        }
    }
    glEnable(GL_LIGHTING);

    glPopMatrix();
}

#endif // CAMPO_PREDIOS_H
