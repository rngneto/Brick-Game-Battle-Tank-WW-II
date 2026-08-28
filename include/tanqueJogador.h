#ifndef TANQUE_JOGADOR_H
#define TANQUE_JOGADOR_H

#include "desenhaCubo.h"
#include "gerenciaBomba.h"
#include "esferaEnvolvente.h"
#include "insigniaBrasil.h"
#include "todasTexturas.h" 
#include "faseJogo.h"

// Tanque do Brasil
typedef struct
{
    float x;
    float y;
    float xInicial;
    float yInicial;
    float velocidade;
    float direcaoCanhao;
    float corpoR;
    float corpoG;
    float corpoB;
    float esteiraR;
    float esteiraG;
    float esteiraB;
    float canhaoR;
    float canhaoG;
    float canhaoB;
    int vidaRestante;
    bool vivo;
    Bomba bomba;
    EsferaEnvolvente esfera;
    float tempoInvencivel;// Para quando o jogador sair do Gulag
} Tanque;

// Função auxiliar para desenhar um cubo com textura APENAS na face superior.
inline void desenhaCuboTopoTexturizado(float cx, float cy, float cz, float tamanho, float r, float g, float b)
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

    // Ativa a textura apenas para a face superior (Topo)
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

    // Desativa a textura para as demais faces (Laterais e Fundo)
    glBegin(GL_QUADS);
    // Face Z inferior (Fundo)
    glVertex3f(cx - d, cy - d, cz - d);
    glVertex3f(cx - d, cy + d, cz - d);
    glVertex3f(cx + d, cy + d, cz - d);
    glVertex3f(cx + d, cy - d, cz - d);
    
    // Face Y superior (Frente)
    glVertex3f(cx - d, cy + d, cz - d);
    glVertex3f(cx - d, cy + d, cz + d);
    glVertex3f(cx + d, cy + d, cz + d);
    glVertex3f(cx + d, cy + d, cz - d);
    
    // Face Y inferior (Trás)
    glVertex3f(cx - d, cy - d, cz - d);
    glVertex3f(cx + d, cy - d, cz - d);
    glVertex3f(cx + d, cy - d, cz + d);
    glVertex3f(cx - d, cy - d, cz + d);
    
    // Face X direita
    glVertex3f(cx + d, cy - d, cz - d);
    glVertex3f(cx + d, cy + d, cz - d);
    glVertex3f(cx + d, cy + d, cz + d);
    glVertex3f(cx + d, cy - d, cz + d);
    
    // Face X esquerda
    glVertex3f(cx - d, cy - d, cz - d);
    glVertex3f(cx - d, cy - d, cz + d);
    glVertex3f(cx - d, cy + d, cz + d);
    glVertex3f(cx - d, cy + d, cz - d);
    glEnd();
}

// Função para desenhar o tanque CG-24.01
inline void desenhaTanque(float i, float j, int direcao)
{
    float tamanho = 1.0f;  

    float verdeR = 0.0f,    verdeG = 0.57f,   verdeB = 0.0f;      
    float amareloR = 0.9725f, amareloG = 0.7647f, amareloB = 0.0039f; 

    glPushMatrix();

    glTranslatef(i, j, 0.0f); 
    glRotatef(direcao, 0.0f, 0.0f, 1.0f);

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);

    // Canhão (Amarelo, sem textura)
    desenhaCubo(0.0f, 1.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);

    // Corpo central (Verde, textura apenas no topo)
    desenhaCuboTopoTexturizado(0.0f, 0.0f, 0.5f, tamanho, verdeR, verdeG, verdeB);

    // Esteira esquerda (Amarelo, sem textura)
    desenhaCubo(-tamanho, -1.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);
    desenhaCubo(-tamanho,  0.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);

    // Esteira direita (Amarelo, sem textura)
    desenhaCubo(tamanho, -1.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);
    desenhaCubo(tamanho,  0.0f, 0.5f, tamanho, amareloR, amareloG, amareloB);

    glColor3f(verdeR, verdeG, verdeB);

    // Tampas superiores das esteiras (Verdes, com textura)
    if (faseAtual == 2) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[13]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }

    glBegin(GL_QUADS);
        // Tampa esquerda
        if (faseAtual == 2) {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, -1.5f, 1.001f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(-0.5f, -1.5f, 1.001f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(-0.5f,  0.5f, 1.001f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f,  0.5f, 1.001f);
        } else {
            glVertex3f(-1.5f, -1.5f, 1.001f);
            glVertex3f(-0.5f, -1.5f, 1.001f);
            glVertex3f(-0.5f,  0.5f, 1.001f);
            glVertex3f(-1.5f,  0.5f, 1.001f);
        }
        
        // Tampa direita
        if (faseAtual == 2) {
            glTexCoord2f(0.0f, 0.0f); glVertex3f(0.5f, -1.5f, 1.001f);
            glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, -1.5f, 1.001f);
            glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f,  0.5f, 1.001f);
            glTexCoord2f(0.0f, 1.0f); glVertex3f(0.5f,  0.5f, 1.001f);
        } else {
            glVertex3f(0.5f, -1.5f, 1.001f);
            glVertex3f(1.5f, -1.5f, 1.001f);
            glVertex3f(1.5f,  0.5f, 1.001f);
            glVertex3f(0.5f,  0.5f, 1.001f);
        }
    glEnd();

    if (faseAtual == 2) {
        glDisable(GL_TEXTURE_2D);
    }

    // Insígnia (sem textura)
    glPushMatrix();
        glTranslatef(0.0f, -0.5f, 1.01f); 
        desenhaInsigniaTanqueBrasil();
    glPopMatrix();

    glPopAttrib();
    glPopMatrix();
    
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

// Função para desenhar uma esfera envolvente
inline void desenharEsferaEnvolvente(const EsferaEnvolvente &esfera)
{
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(esfera.x, esfera.y, esfera.z);
    glColor3f(1.0f, 1.0f, 1.0f); 
    glutWireSphere(esfera.raio, 20, 20); 
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

#endif // TANQUE_JOGADOR_H