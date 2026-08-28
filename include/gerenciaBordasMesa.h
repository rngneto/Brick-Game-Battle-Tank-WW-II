#ifndef GERENCIA_BORDAS_MESA_H
#define GERENCIA_BORDAS_MESA_H

#include <vector>
#include <algorithm>
#include "dependencias.h"
#include "tanqueJogador.h"
#include "desenhaMesaSinuca.h" // Usa os parâmetros e trapézios originais da mesa

inline std::vector<Trapezio> trapeziosBordasMesa;
inline bool exibeWireframeBordas = false;

// Inicializa os 6 trapézios de colisão exatamente nas mesmas coordenadas das tabelas visuais
inline void inicializaBordasMesa() {
    trapeziosBordasMesa.clear();

    using namespace MesaSinuca;

    // 1. Tabelas Horizontais (Superior e Inferior)
    Trapezio tBaixoEsq = criaTabelaHorizontal(-limitX() + recuoCanto(), -recuoMeio(), insetCanto(), insetMeio(), false);
    Trapezio tBaixoDir = criaTabelaHorizontal( recuoMeio(), limitX() - recuoCanto(), insetMeio(), insetCanto(), false);
    Trapezio tCimaEsq  = criaTabelaHorizontal(-limitX() + recuoCanto(), -recuoMeio(), insetCanto(), insetMeio(), true);
    Trapezio tCimaDir  = criaTabelaHorizontal( recuoMeio(), limitX() - recuoCanto(), insetMeio(), insetCanto(), true);

    // 2. Tabelas Verticais (Esquerda e Direita)
    Trapezio tEsq = criaTabelaVertical(-limitY() + reduzirTabelaLateral(), limitY() - reduzirTabelaLateral(), true);
    Trapezio tDir = criaTabelaVertical(-limitY() + reduzirTabelaLateral(), limitY() - reduzirTabelaLateral(), false);

    // Adiciona todos ao vetor de colisão
    trapeziosBordasMesa.push_back(tBaixoEsq);
    trapeziosBordasMesa.push_back(tBaixoDir);
    trapeziosBordasMesa.push_back(tCimaEsq);
    trapeziosBordasMesa.push_back(tCimaDir);
    trapeziosBordasMesa.push_back(tEsq);
    trapeziosBordasMesa.push_back(tDir);
}

// Função auxiliar para testar colisão de ponto (x,y) dentro de um polígono convexo (Trapézio)
inline bool pontoNoTrapezio(float px, float py, const Trapezio& t) {
    // Algoritmo de teste de inclusão por produto vetorial (Winding Number / Semic plano)
    bool dentro = true;
    for (int i = 0; i < 4; ++i) {
        int j = (i + 1) % 4;
        float ax = t.x[i], ay = t.y[i];
        float bx = t.x[j], by = t.y[j];
        
        float cp = (bx - ax) * (py - ay) - (by - ay) * (px - ax);
        if (cp < 0.0f) {
            dentro = false;
            break;
        }
    }
    return dentro;
}

// Verifica colisão do tanque contra os trapézios das tabelas
inline bool verificaColisaoTanqueComBordas(const Tanque& tanque) {
    for (const auto& t : trapeziosBordasMesa) {
        // Testa se o centro do tanque ou o raio estendido colide com o trapézio
        // Para maior precisão com a esfera do tanque:
        if (pontoNoTrapezio(tanque.x, tanque.y, t)) {
            return true;
        }
        // Teste auxiliar nas bordas do trapézio considerando o raio da esfera
        for (int i = 0; i < 4; ++i) {
            float dx = tanque.x - t.x[i];
            float dy = tanque.y - t.y[i];
            if ((dx * dx + dy * dy) <= (tanque.esfera.raio * tanque.esfera.raio)) {
                return true;
            }
        }
    }
    return false;
}

// Resolve a colisão aplicando o recuo dinâmico em X e Y
inline bool resolveColisaoTanqueComBordas(Tanque& tanque, float xAnterior, float yAnterior) {
    float xPretendido = tanque.x;
    float yPretendido = tanque.y;

    bool bloqueouX = false;
    bool bloqueouY = false;

    // Teste no eixo X
    tanque.x = xPretendido;
    tanque.y = yAnterior;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComBordas(tanque)) {
        tanque.x = xAnterior - 0.5f;
        tanque.y = yAnterior - 0.5f;
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
        bloqueouX = true;
    }

    // Teste no eixo Y
    tanque.y = yPretendido;
    tanque.esfera.x = tanque.x;
    tanque.esfera.y = tanque.y;

    if (verificaColisaoTanqueComBordas(tanque)) {
        tanque.x = xAnterior - 0.5f;
        tanque.y = yAnterior - 0.5f;
        tanque.esfera.x = tanque.x;
        tanque.esfera.y = tanque.y;
        bloqueouY = true;
    }

    return bloqueouX || bloqueouY;
}

// Renderiza o wireframe dos trapézios em azul claro perfeito nas 6 tabelas
inline void renderWireframeBordas(bool exibe = true) {
    if (!exibe || !exibeWireframeBordas) return;

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.0f, 0.8f, 1.0f); // Azul claro idêntico à referência
    glLineWidth(2.0f);

    float zDebug = 0.5f;

    for (const auto& t : trapeziosBordasMesa) {
        glBegin(GL_LINE_LOOP);
            for (int i = 0; i < 4; ++i) {
                glVertex3f(t.x[i], t.y[i], zDebug);
            }
        glEnd();
    }

    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

#endif // GERENCIA_BORDAS_MESA_H