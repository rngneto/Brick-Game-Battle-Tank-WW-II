#ifndef AMBIENTE_CEU_H
#define AMBIENTE_CEU_H

#include <cmath>
#include "dependencias.h"
#include "ambienteConstantes.h"
#include "todasTexturas.h"

inline float pseudoAleatorio(int semente) {
    float x = std::sin((float)semente * 12.9898f) * 43758.5453f;
    return x - std::floor(x);
}

inline float suavizar(float t) {
    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    return t * t * (3.0f - 2.0f * t);
}

inline void desenhaCeuGradienteCarmesim() {
    glPushAttrib(GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_TEXTURE_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glDepthMask(GL_FALSE);
    glDisable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);

    // Ativa mistura para garantir transições extremamente suaves e orgânicas
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Muito mais divisões de latitude = gradiente contínuo, sem degraus visíveis
    int latDivs = 96;
    int lonDivs = 48;
    float raioDomo = RAIO_CEU;

    // Cores do topo (zênite) e da base (horizonte) do domo
    const float corTopoR = 0.16f, corTopoG = 0.01f, corTopoB = 0.01f;
    const float corBaseR = 0.24f, corBaseG = 0.02f, corBaseB = 0.02f;

    for (int i = 0; i < latDivs; ++i) {
        float t0 = (float)i / latDivs;
        float t1 = (float)(i + 1) / latDivs;

        float lat0 = t0 * (M_PI * 0.48f); // Quase até o topo, evitando distorção no zênite
        float lat1 = t1 * (M_PI * 0.48f);

        float sinLat0 = std::sin(lat0), cosLat0 = std::cos(lat0);
        float sinLat1 = std::sin(lat1), cosLat1 = std::cos(lat1);

        // Interpolação suave entre a cor da base e a cor do topo
        float s0 = suavizar(t0);
        float s1 = suavizar(t1);

        float alpha0 = suavizar(1.0f - t0);
        float alpha1 = suavizar(1.0f - t1);

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= lonDivs; ++j) {
            float lon = (float)j / lonDivs * (2.0f * M_PI);
            float sinLon = std::sin(lon), cosLon = std::cos(lon);

            // Vértice inferior
            float z0 = raioDomo * sinLat0;
            float r0 = raioDomo * cosLat0;
            glColor4f(corBaseR + (corTopoR - corBaseR) * s0,
                      corBaseG + (corTopoG - corBaseG) * s0,
                      corBaseB + (corTopoB - corBaseB) * s0,
                      alpha0);
            glVertex3f(r0 * cosLon, r0 * sinLon, z0);

            // Vértice superior
            float z1 = raioDomo * sinLat1;
            float r1 = raioDomo * cosLat1;
            glColor4f(corBaseR + (corTopoR - corBaseR) * s1,
                      corBaseG + (corTopoG - corBaseG) * s1,
                      corBaseB + (corTopoB - corBaseB) * s1,
                      alpha1);
            glVertex3f(r1 * cosLon, r1 * sinLon, z1);
        }
        glEnd();
    }

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glPopAttrib();
}

inline void desenhaNuvens(float deslocamentoVento = 0.0f) {
    glPushAttrib(GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_TEXTURE_BIT);

    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id_texturas[36]);

    glDepthMask(GL_FALSE);
    glDisable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    int latDivs = 64;
    int lonDivs = 64;
    // Levemente dentro do domo de fundo para não haver z-fighting entre as duas camadas
    float raioNuvens = RAIO_CEU * 0.985f;

    // Faixa de altitude onde as nuvens existem — evita cortar feio no
    // horizonte e no zênite (o fade abaixo cuida das bordas dessa faixa)
    float fracMin = 0.05f;
    float fracMax = 0.46f;

    // Repetição da textura: controla o "tamanho" aparente das nuvens
    float repetU = 4.0f;
    float repetV = 2.0f;

    // Tingimento das nuvens para combinar com o céu carmesim
    const float tintR = 0.55f, tintG = 0.20f, tintB = 0.16f;
    const float opacidadeMax = 0.4f;

    for (int i = 0; i < latDivs; ++i) {
        float t0 = (float)i / latDivs;
        float t1 = (float)(i + 1) / latDivs;

        float frac0 = fracMin + t0 * (fracMax - fracMin);
        float frac1 = fracMin + t1 * (fracMax - fracMin);

        float lat0 = frac0 * M_PI;
        float lat1 = frac1 * M_PI;

        float sinLat0 = std::sin(lat0), cosLat0 = std::cos(lat0);
        float sinLat1 = std::sin(lat1), cosLat1 = std::cos(lat1);

        // Fade suave nas duas bordas da faixa (perto do horizonte e perto do
        // topo), pra sumir sem corte brusco
        float fade0 = suavizar(std::min(t0, 1.0f - t0) * 3.0f);
        float fade1 = suavizar(std::min(t1, 1.0f - t1) * 3.0f);
        
        float v0 = sinLat0 * repetV;
        float v1 = sinLat1 * repetV;

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= lonDivs; ++j) {
            float lon = (float)j / lonDivs * (2.0f * M_PI);
            float sinLon = std::sin(lon), cosLon = std::cos(lon);
            float u = ((float)j / lonDivs + deslocamentoVento) * repetU;

            float z0 = raioNuvens * sinLat0;
            float r0 = raioNuvens * cosLat0;
            glColor4f(tintR, tintG, tintB, opacidadeMax * fade0);
            glTexCoord2f(u, v0);
            glVertex3f(r0 * cosLon, r0 * sinLon, z0);

            float z1 = raioNuvens * sinLat1;
            float r1 = raioNuvens * cosLat1;
            glColor4f(tintR, tintG, tintB, opacidadeMax * fade1);
            glTexCoord2f(u, v1);
            glVertex3f(r1 * cosLon, r1 * sinLon, z1);
        }
        glEnd();
    }

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glPopAttrib();
}

#endif // AMBIENTE_CEU_H