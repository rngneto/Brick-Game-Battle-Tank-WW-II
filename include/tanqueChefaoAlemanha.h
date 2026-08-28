#ifndef TANQUE_CHEFA_OALEMANHA_H
#define TANQUE_CHEFA_OALEMANHA_H

#include "desenhaTanqueInimigoBase.h"
#include "gerenciaBomba.h"
#include "esferaEnvolvente.h"
#include "tanquesInimigos.h"
#include "insigniaAlemanha.h"
#include "faseJogo.h"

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

    EsferaEnvolvente esferaChefao;
} Chefao;

// Função para desenhar o chefão alemão: Panzerkampfwagen VI Tiger II
inline void panzer(float i, float j, int direcao)
{
    float tamanho = 1.0f;  // Tamanho de cada cubo

    // --- CORES DA ALEMANHA ---
    float vermelhoR = 0.82f, vermelhoG = 0.08f, vermelhoB = 0.08f;
    float amareloR  = 0.97f, amareloG  = 0.82f, amareloB  = 0.00f;
    float pretoR    = 0.10f, pretoG    = 0.10f, pretoB    = 0.12f;
    float brancoR   = 0.95f, brancoG   = 0.95f, brancoB   = 0.95f;

    glPushMatrix();

    // Translação limpa na posição física
    glTranslatef(i, j, 1.0f);

    // Rotação dinâmica do tanque recebida por parâmetro
    glRotatef(direcao, 0.0f, 0.0f, 1.0f);

    // =================================================================
    // ROTAÇÃO FIXA DE 180° PARA INVERTER O DESENHO NATIVO (Sem bugar a cabeça)
    // =================================================================
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);

    glDisable(GL_LIGHTING);

    if (faseAtual == 2) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, id_texturas[35]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    } else {
        glDisable(GL_TEXTURE_2D);
    }

    // =================================================================
    // 1. CABEÇA / FRENTE / CANHÃO (+Y NATIVO): 100% PRETO
    // =================================================================
    desenhaCuboUniversal(0.0f,  3.5f, 0.5f, tamanho, pretoR, pretoG, pretoB); // CANHÃO
    desenhaCuboUniversal(0.0f,  2.5f, 0.5f, tamanho, pretoR, pretoG, pretoB); // Cabeça Central
    desenhaCuboUniversal(-1.0f, 2.5f, 0.5f, tamanho, pretoR, pretoG, pretoB);
    desenhaCuboUniversal( 1.0f, 2.5f, 0.5f, tamanho, pretoR, pretoG, pretoB);

    desenhaCuboUniversal(-3.1f, 3.5f, 0.5f, 1.0f, pretoR, pretoG, pretoB);
    desenhaCuboUniversal(-2.0f, 3.5f, 0.5f, 1.0f, pretoR, pretoG, pretoB);
    desenhaCuboUniversal( 2.1f, 3.5f, 0.5f, 1.0f, pretoR, pretoG, pretoB);
    desenhaCuboUniversal( 3.0f, 3.5f, 0.5f, 1.0f, pretoR, pretoG, pretoB);

    // =================================================================
    // 2. MEIO / CORPO CENTRAL (Y INTERMEDIÁRIO): 100% VERMELHO
    // =================================================================
    desenhaCuboUniversal(0.0f, 1.5f, 0.5f, tamanho, pretoR, pretoG, pretoB); // Eixo Central
    desenhaCuboUniversal(-1.0f, 1.5f, 0.5f, tamanho, pretoR, pretoG, pretoB);
    desenhaCuboUniversal( 1.0f, 1.5f, 0.5f, tamanho, pretoR, pretoG, pretoB);

    desenhaCuboUniversal(-3.0f, 1.6f,  0.5f, 1.0f, vermelhoR, vermelhoG, vermelhoB);
    desenhaCuboUniversal(-2.0f, 1.5f,  0.5f, 1.0f, vermelhoR, vermelhoG, vermelhoB);
    desenhaCuboUniversal( 2.3f, 1.5f,  0.7f, 1.0f, vermelhoR, vermelhoG, vermelhoB);
    desenhaCuboUniversal( 3.0f, 1.65f, 0.5f, 1.0f, vermelhoR, vermelhoG, vermelhoB);

    // =================================================================
    // 3. PÉS / TRASEIRA (-Y NATIVO): 100% AMARELO (Sem rabinho extra)
    // =================================================================
    desenhaCuboUniversal(0.0f, -0.6f, 0.5f, tamanho, pretoR, pretoG, pretoB);
    desenhaCuboUniversal(0.0f, -1.6f, 0.4f, tamanho, pretoR, pretoG, pretoB);

    desenhaCuboUniversal(-3.0f, -1.5f, 0.5f, 1.0f, amareloR, amareloG, amareloB);
    desenhaCuboUniversal(-2.0f, -0.5f, 0.6f, 1.0f, amareloR, amareloG, amareloB);
    desenhaCuboUniversal(-1.0f,  0.4f, 0.5f, 0.9f, amareloR, amareloG, amareloB);

    desenhaCuboUniversal( 1.1f,  0.5f, 0.6f, 1.0f, amareloR, amareloG, amareloB);
    desenhaCuboUniversal( 2.0f, -0.5f, 0.5f, 1.0f, amareloR, amareloG, amareloB);
    desenhaCuboUniversal( 3.0f, -1.5f, 0.5f, 1.0f, amareloR, amareloG, amareloB);

    // =================================================================
    // 4. INSÍGNIA MILITAR ALEMÃ NO TOPO DO CORPO
    // =================================================================
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
        glTranslatef(0.0f, 1.5f, 1.01f);

        // Círculo Branco
        glColor3f(brancoR, brancoG, brancoB);
        glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, 0.0f, 0.0f);
            for (int k = 0; k <= 30; ++k)
            {
                float ang = k * (2.0f * M_PI / 30.0f);
                glVertex3f(0.65f * std::cos(ang), 0.65f * std::sin(ang), 0.0f);
            }
        glEnd();

        // Insígnia alemã
        desenhaInsigniaAlemanha(2.2f);
    glPopMatrix();

    glPopAttrib();

    glEnable(GL_LIGHTING);
    glPopMatrix();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

// Função para desenhar a esfera envolvente do chefão
inline void desenharEsferaEnvolventeChefao(const EsferaEnvolvente& esferaChefao)
{
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(esferaChefao.x, esferaChefao.y, esferaChefao.z);
    glColor3f(1.0f, 1.0f, 1.0f);
    glutWireSphere(esferaChefao.raio, 20, 20);
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

#endif // TANQUE_CHEFA_OALEMANHA_H