#ifndef DESENHAGRAMA_H
#define DESENHAGRAMA_H

#include "todasTexturas.h"
#include <math.h> // Necessário para usar a função sin()

inline void desenhaGrama(float x, float y, float largura, float profundidade) {
    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[0]);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Grama seca/escurecida em vez de branco puro: tira o "verde de parque"
    // e dá um tom de campo abandonado, sob a mesma noite pesada do resto da cena.
    glColor3f(0.30f, 0.32f, 0.24f);

    float repX = largura / 6.0f;
    float repY = profundidade / 6.0f;
    
    float zBase = 0.05f; // Altura fixa nas bordas do canteiro
    
    // --- CONTROLES DE RELEVO ---
    // Ajuste este valor para deixar a curva do terreno mais alta ou mais plana
    float alturaMorro = 0.4f; 
    
    // Divide a área em uma grade 10x10. Se achar muito "pontudo", aumente para 15 ou 20.
    int subdivisoes = 10; 
    float PI_F = 3.1415926f;

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < subdivisoes; i++) {
        for (int j = 0; j < subdivisoes; j++) {
            
            // Calcula as proporções (de 0.0 a 1.0) na grade
            float u0 = (float)i / subdivisoes;
            float u1 = (float)(i + 1) / subdivisoes;
            float v0 = (float)j / subdivisoes;
            float v1 = (float)(j + 1) / subdivisoes;

            // Coordenadas X e Y reais no mundo
            float px0 = x + (u0 * largura);
            float px1 = x + (u1 * largura);
            float py0 = (y - profundidade) + (v0 * profundidade);
            float py1 = (y - profundidade) + (v1 * profundidade);

            // Coordenadas de textura 
            float tx0 = u0 * repX;
            float tx1 = u1 * repX;
            float ty0 = v0 * repY;
            float ty1 = v1 * repY;

            // Calcula o relevo (Z): o seno cria a curvatura suave no meio do terreno
            float z00 = zBase + alturaMorro * (sin(u0 * PI_F) * sin(v0 * PI_F));
            float z10 = zBase + alturaMorro * (sin(u1 * PI_F) * sin(v0 * PI_F));
            float z01 = zBase + alturaMorro * (sin(u0 * PI_F) * sin(v1 * PI_F));
            float z11 = zBase + alturaMorro * (sin(u1 * PI_F) * sin(v1 * PI_F));

            // Desenha os dois triângulos que formam esse pequeno pedaço da grade
            
            // Triângulo 1
            glTexCoord2f(tx0, ty0); glVertex3f(px0, py0, z00);
            glTexCoord2f(tx1, ty0); glVertex3f(px1, py0, z10);
            glTexCoord2f(tx0, ty1); glVertex3f(px0, py1, z01);

            // Triângulo 2
            glTexCoord2f(tx1, ty0); glVertex3f(px1, py0, z10);
            glTexCoord2f(tx1, ty1); glVertex3f(px1, py1, z11);
            glTexCoord2f(tx0, ty1); glVertex3f(px0, py1, z01);
        }
    }
    glEnd();

    glPopAttrib();
}

#endif //DESENHAGRAMA_H