#ifndef GERENCIA_BLOCOS_TETRIS_H
#define GERENCIA_BLOCOS_TETRIS_H

#include <vector>
#include "desenhaCubo.h"
#include "gerenciaColisaoGrade.h"

// Estrutura de colisão AABB para cada cubo individual dos blocos (1.0 x 1.0)
struct CuboAABB {
    float xMin, xMax;
    float yMin, yMax;
    float x, y, z;      // Posição para renderização individual
    float r, g, b;      // Cores de camuflagem do cubo
    int vida;          // Vida do cubo (2 = intacto, 1 = danificado, 0 = destruído)
    bool ativo;        // Controla renderização e colisão
};

// Lista global de colisores dos blocos no cenário
inline std::vector<CuboAABB> colisoresCenario;

// Cadastra o cubo individual APENAS na lista oficial do Tetris
inline void registraCubo(float x, float y, float z, float r, float g, float b) {
    colisoresCenario.push_back({
        x - 0.5f, x + 0.5f, 
        y - 0.5f, y + 0.5f, 
        x, y, z, 
        r, g, b, 
        2, true
    });
}

// Mapeia a posição e cor de cada cubo do cenário
inline void inicializaColisoesTetris() {
    colisoresCenario.clear();
    gradeColisao.clear(); // Limpa a grade de wireframe adicional ao reiniciar
    float planoZ = 1.0f;

    // Orange Ricky (-15.0, 19.0)
    registraCubo(-15.0f, 19.0f, planoZ, 0.282f, 0.353f, 0.208f);
    registraCubo(-14.0f, 19.0f, planoZ, 0.216f, 0.271f, 0.157f);
    registraCubo(-13.0f, 19.0f, planoZ, 0.282f, 0.353f, 0.208f);
    registraCubo(-13.0f, 20.0f, planoZ, 0.353f, 0.424f, 0.271f);

    // Blue Ricky (30.0, 10.0)
    registraCubo(30.0f, 11.0f, planoZ, 0.25f, 0.27f, 0.29f);
    registraCubo(30.0f, 10.0f, planoZ, 0.18f, 0.20f, 0.22f);
    registraCubo(31.0f, 10.0f, planoZ, 0.32f, 0.34f, 0.36f);
    registraCubo(32.0f, 10.0f, planoZ, 0.25f, 0.27f, 0.29f);

    // Cleveland (15.0, -5.0)
    registraCubo(15.0f, -5.0f, planoZ, 0.588f, 0.471f, 0.325f);
    registraCubo(16.0f, -5.0f, planoZ, 0.482f, 0.373f, 0.235f);
    registraCubo(16.0f, -4.0f, planoZ, 0.588f, 0.471f, 0.325f);
    registraCubo(17.0f, -4.0f, planoZ, 0.659f, 0.541f, 0.392f);

    // Rhode Island (-10.0, -7.0)
    registraCubo(-10.0f, 2.0f, planoZ, 0.341f, 0.255f, 0.188f);
    registraCubo(-9.0f,  2.0f, planoZ, 0.275f, 0.196f, 0.133f);
    registraCubo(-9.0f,  3.0f, planoZ, 0.341f, 0.255f, 0.188f);
    registraCubo(-8.0f,  3.0f, planoZ, 0.408f, 0.318f, 0.247f);

    // Teewee (-13.0, 15.0)
    registraCubo(-13.0f, 15.0f, planoZ, 0.220f, 0.290f, 0.180f);
    registraCubo(-12.0f, 15.0f, planoZ, 0.160f, 0.220f, 0.130f);
    registraCubo(-11.0f, 15.0f, planoZ, 0.220f, 0.290f, 0.180f);
    registraCubo(-12.0f, 16.0f, planoZ, 0.270f, 0.340f, 0.220f);

    // Smashboy (30.0, 2.0)
    registraCubo(30.0f, 2.0f, planoZ, 0.765f, 0.694f, 0.549f);
    registraCubo(31.0f, 2.0f, planoZ, 0.686f, 0.612f, 0.463f);
    registraCubo(30.0f, 3.0f, planoZ, 0.686f, 0.612f, 0.463f);
    registraCubo(31.0f, 3.0f, planoZ, 0.765f, 0.694f, 0.549f);

    // SmashboyII (8.0, 21.0)
    registraCubo(8.0f,  21.0f, planoZ, 0.20f, 0.22f, 0.24f);
    registraCubo(9.0f,  21.0f, planoZ, 0.14f, 0.16f, 0.18f);
    registraCubo(8.0f,  22.0f, planoZ, 0.25f, 0.27f, 0.29f);
    registraCubo(9.0f,  22.0f, planoZ, 0.10f, 0.12f, 0.14f);
    registraCubo(10.0f, 21.0f, planoZ, 0.20f, 0.22f, 0.24f);
    registraCubo(10.0f, 22.0f, planoZ, 0.14f, 0.16f, 0.18f);

    // Hero (30.0, -4.0)
    registraCubo(30.0f, -4.0f, planoZ, 0.62f, 0.55f, 0.43f);
    registraCubo(31.0f, -4.0f, planoZ, 0.53f, 0.46f, 0.35f);
    registraCubo(32.0f, -4.0f, planoZ, 0.62f, 0.55f, 0.43f);
    registraCubo(33.0f, -4.0f, planoZ, 0.70f, 0.63f, 0.50f);

    // HeroII (-9.0, 6.0)
    registraCubo(-9.0f, 6.0f, planoZ, 0.25f, 0.32f, 0.23f);
    registraCubo(-8.0f, 6.0f, planoZ, 0.18f, 0.24f, 0.16f);
    registraCubo(-7.0f, 6.0f, planoZ, 0.25f, 0.32f, 0.23f);
    registraCubo(-6.0f, 6.0f, planoZ, 0.30f, 0.38f, 0.28f);
    registraCubo(-5.0f, 6.0f, planoZ, 0.18f, 0.24f, 0.16f);
    registraCubo(-4.0f, 6.0f, planoZ, 0.25f, 0.32f, 0.23f);

    // HeroIII (31.0, 22.0)
    registraCubo(31.0f, 22.0f, planoZ, 0.45f, 0.35f, 0.25f);
    registraCubo(32.0f, 22.0f, planoZ, 0.38f, 0.28f, 0.18f);
    registraCubo(33.0f, 22.0f, planoZ, 0.45f, 0.35f, 0.25f);
    registraCubo(34.0f, 22.0f, planoZ, 0.52f, 0.42f, 0.32f);
    registraCubo(35.0f, 22.0f, planoZ, 0.38f, 0.28f, 0.18f);
    registraCubo(31.0f, 23.0f, planoZ, 0.45f, 0.35f, 0.25f);
    registraCubo(33.0f, 23.0f, planoZ, 0.52f, 0.42f, 0.32f);
}

// Desenha um cubo wireframe estilo grade reforçada (envolvente)
inline void desenhaCuboWireframeGrade(float x, float y, float z, float tam = 1.05f) {
    float meio = tam * 0.5f;

    glPushMatrix();
        glTranslatef(x, y, z);
        glLineWidth(2.0f); // Linhas mais grossas e bem visíveis

        // 1. Cubo Externo (Envolvente)
        glutWireCube(tam);

        // 2. Linhas de Subdivisão (Grade Interna)
        glBegin(GL_LINES);
            // Cruz no topo e base
            glVertex3f(-meio, 0.0f,  meio); glVertex3f( meio, 0.0f,  meio);
            glVertex3f(0.0f, -meio,  meio); glVertex3f(0.0f,  meio,  meio);
            
            glVertex3f(-meio, 0.0f, -meio); glVertex3f( meio, 0.0f, -meio);
            glVertex3f(0.0f, -meio, -meio); glVertex3f(0.0f,  meio, -meio);

            // Anel central horizontal
            glVertex3f(-meio, -meio, 0.0f); glVertex3f( meio, -meio, 0.0f);
            glVertex3f( meio, -meio, 0.0f); glVertex3f( meio,  meio, 0.0f);
            glVertex3f( meio,  meio, 0.0f); glVertex3f(-meio,  meio, 0.0f);
            glVertex3f(-meio,  meio, 0.0f); glVertex3f(-meio, -meio, 0.0f);
        glEnd();

        glLineWidth(1.0f); // Restaura espessura padrão
    glPopMatrix();
}

/*
 * Desenha dinamicamente apenas os cubos ativos no mapa + Wireframe ao pressionar '*'
 */
inline void desenhaBlocoCenario()
{
    float tamanho = 1.0f;

    glPushMatrix();
    glDisable(GL_LIGHTING);

    // 1. Renderiza os blocos 3D sólidos
    for (size_t i = 0; i < colisoresCenario.size(); ++i) {
        const auto& c = colisoresCenario[i];
        
        if (!c.ativo) continue; // Pula cubos destruídos

        float fatorDano = (c.vida == 1) ? 0.6f : 1.0f;
        desenhaCubo(c.x, c.y, c.z, tamanho, c.r * fatorDano, c.g * fatorDano, c.b * fatorDano);
    }

    // 2. Renderiza os WIREFRAMES DE GRADE ENVOLVENTE se o modo '*' estiver ativo
    if (exibeWireframeColisao) {
        glColor3f(0.0f, 1.0f, 0.0f); // Verde neon chamativo
        
        for (const auto& c : colisoresCenario) {
            if (!c.ativo) continue; // Some se for destruído!

            // Usa tamanho 1.05f para envolver o bloco por fora
            desenhaCuboWireframeGrade(c.x, c.y, c.z, 1.05f);
        }
    }

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

#endif // GERENCIA_BLOCOS_TETRIS_H