#ifndef DESENHA_MESA_SINUCA_H
#define DESENHA_MESA_SINUCA_H

#include "dependencias.h"

// ============================================================
// 1. PARÂMETROS GERAIS DA MESA E GEOMETRIA
// ============================================================
namespace MesaSinuca {
    inline float limitX()      { return 86.6f; } 
    inline float limitY()      { return 48.6f; }
    inline float zFeltro()     { return -0.05f; }
    inline float zBordaTopo()  { return 2.5f; }   
    inline float espessura()   { return 4.0f; }   
    inline float profTabela()  { return 3.0f; }   

    inline float raioCacapa()      { return 4.0f; }
    inline float raioCacapaMeio()  { return 3.6f; }
    inline float aroMult()         { return 1.18f; } 

    // O Chanfro Universal (Garante 45º perfeitos em todas as peças)
    inline float chanfro()         { return 4.5f; }
    inline float insetCanto()      { return chanfro(); }
    inline float insetMeio()       { return chanfro(); }

    // Recuos para não encavalar nos buracos
    inline float recuoCanto()      { return 4.2f; }
    inline float recuoMeio()       { return 4.5f; } 

    // O quanto a tabela lateral encolhe em relação ao limite Y
    inline float reduzirTabelaLateral() { return 4.5f; }
}

// ============================================================
// 2. ESTRUTURAS DE DADOS (Matemática pura, sem OpenGL)
// ============================================================
struct Trapezio {
    float x[4];
    float y[4];
};

inline Trapezio criaTabelaHorizontal(float inicio, float fim, float chanfroEsq, float chanfroDir, bool isSuperior) {
    using namespace MesaSinuca;
    const float ly = limitY();
    const float prof = profTabela();
    Trapezio t;

    if (!isSuperior) {
        // Tabela Inferior (Sentido Anti-Horário)
        t.x[0] = inicio;                t.y[0] = -ly;
        t.x[1] = fim;                   t.y[1] = -ly;
        t.x[2] = fim - chanfroDir;      t.y[2] = -ly + prof;
        t.x[3] = inicio + chanfroEsq;   t.y[3] = -ly + prof;
    } else {
        // Tabela Superior (Sentido Anti-Horário)
        t.x[0] = fim;                   t.y[0] = ly;
        t.x[1] = inicio;                t.y[1] = ly;
        t.x[2] = inicio + chanfroEsq;   t.y[2] = ly - prof;
        t.x[3] = fim - chanfroDir;      t.y[3] = ly - prof;
    }
    return t;
}

inline Trapezio criaTabelaVertical(float inicio, float fim, bool isEsquerda) {
    using namespace MesaSinuca;
    const float lx = limitX();
    const float prof = profTabela();
    const float ch = chanfro();
    Trapezio t;

    if (isEsquerda) {
        // Tabela Esquerda (Sentido Anti-Horário)
        t.x[0] = -lx;           t.y[0] = fim;
        t.x[1] = -lx;           t.y[1] = inicio;
        t.x[2] = -lx + prof;    t.y[2] = inicio + ch;
        t.x[3] = -lx + prof;    t.y[3] = fim - ch;
    } else {
        // Tabela Direita (Sentido Anti-Horário)
        t.x[0] = lx;            t.y[0] = inicio;
        t.x[1] = lx;            t.y[1] = fim;
        t.x[2] = lx - prof;     t.y[2] = fim - ch;
        t.x[3] = lx - prof;     t.y[3] = inicio + ch;
    }
    return t;
}

// ============================================================
// 3. MOTORES DE RENDERIZAÇÃO (OpenGL puro, sem matemática complexa)
// ============================================================
inline void desenhaTrapezio(const Trapezio& t) {
    using namespace MesaSinuca;
    float zBase = zFeltro();
    float zTopo = zBordaTopo(); 

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    // Topo verde
    glColor3f(0.05f, 0.45f, 0.15f); 
    glBegin(GL_QUADS);
        glVertex3f(t.x[0], t.y[0], zTopo); glVertex3f(t.x[1], t.y[1], zTopo);
        glVertex3f(t.x[2], t.y[2], zTopo); glVertex3f(t.x[3], t.y[3], zTopo);
    glEnd();

    // Paredes verdes escuras (Volume 3D)
    glColor3f(0.03f, 0.22f, 0.09f); 
    auto parede = [zBase, zTopo](float ax, float ay, float bx, float by) {
        glBegin(GL_QUADS);
            glVertex3f(ax, ay, zBase); glVertex3f(bx, by, zBase);
            glVertex3f(bx, by, zTopo); glVertex3f(ax, ay, zTopo);
        glEnd();
    };
    
    parede(t.x[0], t.y[0], t.x[1], t.y[1]);
    parede(t.x[1], t.y[1], t.x[2], t.y[2]);
    parede(t.x[2], t.y[2], t.x[3], t.y[3]);
    parede(t.x[3], t.y[3], t.x[0], t.y[0]);

    glEnable(GL_LIGHTING);
}

inline void desenhaCacapaComAro(float x, float y, float raio) {
    using namespace MesaSinuca;
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    float z = zFeltro() + 0.03f;
    float raioAro = raio * aroMult();

    glColor3f(0.70f, 0.70f, 0.68f); // Aro claro
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, y, z);
        for (int i = 0; i <= 24; ++i) {
            float ang = (float)i / 24.0f * 2.0f * (float)M_PI;
            glVertex3f(x + std::cos(ang) * raioAro, y + std::sin(ang) * raioAro, z);
        }
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Buraco
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, y, z + 0.01f);
        for (int i = 0; i <= 24; ++i) {
            float ang = (float)i / 24.0f * 2.0f * (float)M_PI;
            glVertex3f(x + std::cos(ang) * raio, y + std::sin(ang) * raio, z + 0.01f);
        }
    glEnd();
    glEnable(GL_LIGHTING);
}

// ============================================================
// 4. CONSTRUÇÃO DAS PEÇAS (Usando a Geometria + Render)
// ============================================================
inline void desenhaTabelas() {
    using namespace MesaSinuca;
    
    // Calcula a geometria matemática
    Trapezio tBaixoEsq = criaTabelaHorizontal(-limitX() + recuoCanto(), -recuoMeio(), insetCanto(), insetMeio(), false);
    Trapezio tBaixoDir = criaTabelaHorizontal( recuoMeio(), limitX() - recuoCanto(), insetMeio(), insetCanto(), false);
    Trapezio tCimaEsq  = criaTabelaHorizontal(-limitX() + recuoCanto(), -recuoMeio(), insetCanto(), insetMeio(), true);
    Trapezio tCimaDir  = criaTabelaHorizontal( recuoMeio(), limitX() - recuoCanto(), insetMeio(), insetCanto(), true);
    
    Trapezio tEsq = criaTabelaVertical(-limitY() + reduzirTabelaLateral(), limitY() - reduzirTabelaLateral(), true);
    Trapezio tDir = criaTabelaVertical(-limitY() + reduzirTabelaLateral(), limitY() - reduzirTabelaLateral(), false);

    // Renderiza no OpenGL
    desenhaTrapezio(tBaixoEsq);
    desenhaTrapezio(tBaixoDir);
    desenhaTrapezio(tCimaEsq);
    desenhaTrapezio(tCimaDir);
    desenhaTrapezio(tEsq);
    desenhaTrapezio(tDir);
}

// ============================================================
// 5. FUNÇÃO PRINCIPAL: BORDAS, MADEIRA E CAÇAPAS
// ============================================================
inline void desenhaBordasSinuca() {
    using namespace MesaSinuca;
    float lx = limitX(), ly = limitY();
    float zF = zFeltro(), zB = zBordaTopo(), esp = espessura();

    glDisable(GL_TEXTURE_2D);

    auto desenhaBlocoMadeira = [zF, zB](float x1, float y1, float x2, float y2) {
        glColor3f(0.16f, 0.09f, 0.045f); 
        glBegin(GL_QUADS);
            glVertex3f(x1, y1, zB); glVertex3f(x2, y1, zB);
            glVertex3f(x2, y2, zB); glVertex3f(x1, y2, zB);
        glEnd();

        glColor3f(0.09f, 0.05f, 0.025f); 
        glBegin(GL_QUADS);
            glVertex3f(x1, y1, zF); glVertex3f(x2, y1, zF);
            glVertex3f(x2, y1, zB); glVertex3f(x1, y1, zB);
        glEnd();
        glBegin(GL_QUADS);
            glVertex3f(x2, y2, zF); glVertex3f(x1, y2, zF);
            glVertex3f(x1, y2, zB); glVertex3f(x2, y2, zB);
        glEnd();
        glBegin(GL_QUADS);
            glVertex3f(x1, y2, zF); glVertex3f(x1, y1, zF);
            glVertex3f(x1, y1, zB); glVertex3f(x1, y2, zB);
        glEnd();
        glBegin(GL_QUADS);
            glVertex3f(x2, y1, zF); glVertex3f(x2, y2, zF);
            glVertex3f(x2, y2, zB); glVertex3f(x2, y1, zB);
        glEnd();
    };

    // Madeira maciça das bordas
    desenhaBlocoMadeira(-lx - esp, -ly - esp, lx + esp, -ly);
    desenhaBlocoMadeira(-lx - esp, ly, lx + esp, ly + esp);
    desenhaBlocoMadeira(-lx - esp, -ly, -lx, ly);
    desenhaBlocoMadeira(lx, -ly, lx + esp, ly);

    // As 6 Tabelas
    desenhaTabelas();

    // As 6 Caçapas
    float rC = raioCacapa(), rM = raioCacapaMeio();
    float offC = 2.2f; // Deslocamento para afastar a caçapa da madeira nos cantos
    float offM = 1.5f; // Deslocamento para afastar a caçapa da madeira no meio

    desenhaCacapaComAro(-lx + offC, -ly + offC, rC); 
    desenhaCacapaComAro( lx - offC, -ly + offC, rC); 
    desenhaCacapaComAro( lx - offC,  ly - offC, rC); 
    desenhaCacapaComAro(-lx + offC,  ly - offC, rC); 
    
    desenhaCacapaComAro(0.0f, -ly + offM, rM); 
    desenhaCacapaComAro(0.0f,  ly - offM, rM); 
}

// Desenha a caixa de colisão da mesa de sinuca com linhas (Wireframe) para depuração (*)
inline void desenharCaixaColisaoMesaSinucaDebug() {
    glPushAttrib(GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_ENABLE_BIT); // Salva o estado atual do OpenGL
    
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    
    glColor3f(1.0f, 1.0f, 0.0f); // Amarelo brilhante para o collider da borda
    glLineWidth(2.0f);

    constexpr float MIN_X = -83.6f;
    constexpr float MAX_X =  83.6f;
    constexpr float MIN_Y = -45.6f;
    constexpr float MAX_Y =  45.6f;
    constexpr float Z_DEBUG = 0.5f; 

    glBegin(GL_LINE_LOOP);
        glVertex3f(MIN_X, MIN_Y, Z_DEBUG);
        glVertex3f(MAX_X, MIN_Y, Z_DEBUG);
        glVertex3f(MAX_X, MAX_Y, Z_DEBUG);
        glVertex3f(MIN_X, MAX_Y, Z_DEBUG);
    glEnd();

    glPopAttrib(); // Restaura rigorosamente o estado anterior (luzes, texturas e cores)
}

#endif // DESENHA_MESA_SINUCA_H