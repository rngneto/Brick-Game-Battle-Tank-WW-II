#ifndef TANQUE_BIG_CHICO_H
#define TANQUE_BIG_CHICO_H

#include "desenhaCubo.h"
#include "gerenciaBomba.h"
#include "esferaEnvolvente.h"
#include "insigniaBrasil.h"
#include "todasTexturas.h"
#include "faseJogo.h"

// ============================================================================
// ESTRUTURA DO CHEFÃO / JOGADOR ESPECIAL: BIG CHICO
// ============================================================================
typedef struct
{
    float x;                 
    float y;                 
    float xInicial;          
    float yInicial;          
    float velocidade;        
    float direcaoCanhao;     
    float direcaoCorpo;      

    float corpoR, corpoG, corpoB;
    float esteiraR, esteiraG, esteiraB;
    float canhaoR, canhaoG, canhaoB;

    int vidaRestante;        
    int vidaMaxima;          
    bool vivo;               
    bool controladoPeloJogador; 
    
    Bomba bomba;             
    EsferaEnvolvente esferaBigChico; 
} BigChico;

// Função auxiliar para cubos do Big Chico com textura apenas no topo condicional à Fase 2
inline void desenhaCuboTopoTexturizadoBigChico(float cx, float cy, float cz, float tamanho, float r, float g, float b)
{
    float d = tamanho / 2.0f;
    glColor3f(r, g, b);
    
    bool usarTextura = (faseAtual == 2);

    if (usarTextura) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[13]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }

    // Face superior (Topo)
    glBegin(GL_QUADS);
    if (usarTextura) {
        glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - d, cy - d, cz + d);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + d, cy - d, cz + d);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + d, cy + d, cz + d);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - d, cy + d, cz + d);
    } else {
        glVertex3f(cx - d, cy - d, cz + d);
        glVertex3f(cx + d, cy - d, cz + d);
        glVertex3f(cx + d, cy + d, cz + d);
        glVertex3f(cx - d, cy + d, cz + d);
    }
    glEnd();

    if (usarTextura) {
        glDisable(GL_TEXTURE_2D);
    }

    // Demais faces (Laterais e Fundo)
    glBegin(GL_QUADS);
    // Fundo
    glVertex3f(cx - d, cy - d, cz - d);
    glVertex3f(cx - d, cy + d, cz - d);
    glVertex3f(cx + d, cy + d, cz - d);
    glVertex3f(cx + d, cy - d, cz - d);
    // Frente
    glVertex3f(cx - d, cy + d, cz - d);
    glVertex3f(cx - d, cy + d, cz + d);
    glVertex3f(cx + d, cy + d, cz + d);
    glVertex3f(cx + d, cy + d, cz - d);
    // Trás
    glVertex3f(cx - d, cy - d, cz - d);
    glVertex3f(cx + d, cy - d, cz - d);
    glVertex3f(cx + d, cy - d, cz + d);
    glVertex3f(cx - d, cy - d, cz + d);
    // Direita
    glVertex3f(cx + d, cy - d, cz - d);
    glVertex3f(cx + d, cy + d, cz - d);
    glVertex3f(cx + d, cy + d, cz + d);
    glVertex3f(cx + d, cy - d, cz + d);
    // Esquerda
    glVertex3f(cx - d, cy - d, cz - d);
    glVertex3f(cx - d, cy - d, cz + d);
    glVertex3f(cx - d, cy + d, cz + d);
    glVertex3f(cx - d, cy + d, cz - d);
    glEnd();
}

// ============================================================================
// FUNÇÃO DE RENDERIZAÇÃO DO BIG CHICO
// ============================================================================
// Convenção visual: 0° aponta para +Y, igual à física dos projéteis.
inline void desenhaBigChico(float i, float j, int direcao)
{
    float tamanho = 1.0f;

    float verdeR   = 0.0f,  verdeG   = 0.58f, verdeB   = 0.23f;
    float amareloR = 0.97f, amareloG = 0.82f, amareloB = 0.0f;
    float azulR    = 0.08f, azulG    = 0.15f, azulB    = 0.50f;
    float brancoR  = 0.95f, brancoG  = 0.95f, brancoB  = 0.95f;

    glPushMatrix();
        glTranslatef(i, j, 1.0f);
        glRotatef(direcao, 0.0f, 0.0f, 1.0f);

        glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
        glDisable(GL_LIGHTING);

        // 1. CHASSI CENTRAL
        desenhaCubo(0.0f,  2.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);
        desenhaCuboTopoTexturizadoBigChico(0.0f,  1.6f, 0.5f, tamanho, verdeR, verdeG, verdeB);
        desenhaCubo(0.0f,  1.5f, 0.5f, tamanho, amareloR, amareloG, amareloB); 
        desenhaCubo(-1.0f,  1.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);
        desenhaCubo( 1.0f,  1.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);

        // Insígnia
        glPushMatrix();
            glTranslatef(0.0f,  1.5f, 1.01f);
            glScalef(1.1f, 1.1f, 1.0f); 
            desenhaInsigniaTanqueBrasil();
        glPopMatrix();

        // 2. BLINDAGEM E ESTEIRAS
        desenhaCubo(-tamanho, -1.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);
        desenhaCubo(-tamanho, -2.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);
        desenhaCubo( tamanho, -1.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);
        desenhaCubo( tamanho, -2.5f, 0.5f, tamanho, amareloR, amareloG, amareloB);

        desenhaCuboTopoTexturizadoBigChico(-3.1f, -3.5f, 0.5f, 1.0f, verdeR, verdeG, verdeB);
        desenhaCuboTopoTexturizadoBigChico( 3.0f, -3.5f, 0.5f, 1.0f, verdeR, verdeG, verdeB);

        desenhaCubo(-2.0f, -3.5f, 0.5f, 1.0f, azulR, azulG, azulB);
        desenhaCubo( 2.1f, -3.5f, 0.5f, 1.0f, azulR, azulG, azulB);

        desenhaCuboTopoTexturizadoBigChico(0.0f, -2.5f, 0.5f, tamanho, verdeR, verdeG, verdeB);

        desenhaCuboTopoTexturizadoBigChico(-3.0f, -1.6f, 0.5f, 1.0f, verdeR, verdeG, verdeB);
        desenhaCubo(-2.0f, -1.5f, 0.5f, 1.0f, azulR, azulG, azulB);
        desenhaCuboTopoTexturizadoBigChico( 3.0f, -1.65f, 0.5f, 1.0f, verdeR, verdeG, verdeB);
        desenhaCubo( 2.3f, -1.5f,  0.7f, 1.0f, azulR, azulG, azulB);

        desenhaCubo(-1.0f, -0.4f, 0.5f, 0.9f, brancoR, brancoG, brancoB);
        desenhaCubo( 1.1f, -0.5f, 0.6f, 1.0f, brancoR, brancoG, brancoB);

        desenhaCubo(-2.0f,  0.5f, 0.6f, 1.0f, amareloR, amareloG, amareloB);
        desenhaCubo( 2.0f,  0.5f, 0.5f, 1.0f, amareloR, amareloG, amareloB);
        desenhaCuboTopoTexturizadoBigChico(-3.0f,  1.5f, 0.5f, 1.0f, verdeR, verdeG, verdeB);
        desenhaCuboTopoTexturizadoBigChico( 3.0f,  1.5f, 0.5f, 1.0f, verdeR, verdeG, verdeB);
        desenhaCubo( 0.0f,  0.6f, 0.5f, 1.0f, azulR, azulG, azulB);

        glPopAttrib();
    glPopMatrix();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

// ============================================================================
// RENDERIZAÇÃO DA ESFERA DE COLISÃO
// ============================================================================
inline void desenharEsferaEnvolventeBigChico(const EsferaEnvolvente& esferaBigChico)
{
    glDisable(GL_LIGHTING);
    glPushMatrix();
        glTranslatef(esferaBigChico.x, esferaBigChico.y, esferaBigChico.z);
        glColor3f(1.0f, 1.0f, 1.0f);
        glutWireSphere(esferaBigChico.raio, 20, 20);
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

#endif // TANQUE_BIG_CHICO_H