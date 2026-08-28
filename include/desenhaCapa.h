#ifndef DESENHA_CAPA_H
#define DESENHA_CAPA_H

#include <stdio.h>
#include <cstdio>
#include <sstream>
using std::stringstream;
#include <string>
using std::string;

#include "dependencias.h"

// Inclusão corrigida para apontar para a subpasta dentro de include/
#include "texturas/capa.h"

#define QUANT_TEX_CAPA 1
#define TEXTURE_SIZE 512.0f

// Nome alterado para evitar redefinição global com o array do textura.h
unsigned int id_texturas_capa[QUANT_TEX_CAPA];

// Variável para armazenar a escala
static float escala = 5.0f;

// Função para inicializar a textura da capa
void initCapa()
{
    glGenTextures(QUANT_TEX_CAPA, id_texturas_capa); // Gera nomes identificadores de texturas
    
    glBindTexture(GL_TEXTURE_2D, id_texturas_capa[0]); // Textura capa    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_capa, TEXTURE_capa, 0, GL_RGB, GL_UNSIGNED_BYTE, capa_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glEnable(GL_TEXTURE_2D);

    // Verifique se há erros após a configuração da textura
    GLenum erro = glGetError();
    if (erro != GL_NO_ERROR)
    {
        fprintf(stderr, "Erro OpenGL na configuração da textura: %d\n", erro);
    }
}

// Função para definir a escala da textura
void setEscala(float novaEscala)
{
    escala = novaEscala;
}

void desenhaCapa()
{
    // Desativa o teste de profundidade, para que a textura do plano de fundo não seja obscurecida por objetos 3D
    glDisable(GL_DEPTH_TEST);
    // Desativa a iluminação, para que a textura do plano de fundo seja renderizada sem sombreamento
    glDisable(GL_LIGHTING);
    // Desativa a escrita no buffer de profundidade, para que a textura do plano de fundo não afete outros objetos 3D
    glDepthMask(GL_FALSE);

    // Associa a textura com o ID id_texturas_capa ao plano de fundo
    glBindTexture(GL_TEXTURE_2D, id_texturas_capa[0]);

    // Inicia a definição de um polígono (quadrilátero) para renderizar a textura
    glBegin(GL_QUADS);

    // Define a cor do polígono como branco
    glColor3f(1.0, 1.0, 1.0);

    // Define as coordenadas de textura e vértices do quadrilátero
    // O tamanho do quadrilátero é ajustado para TEXTURE_SIZE unidades
    glTexCoord2i(0, 0); glVertex2f(-TEXTURE_SIZE / 2.0f, -TEXTURE_SIZE / 2.0f);
    glTexCoord2i(1, 0); glVertex2f(TEXTURE_SIZE / 2.0f, -TEXTURE_SIZE / 2.0f);
    glTexCoord2i(1, 1); glVertex2f(TEXTURE_SIZE / 2.0f, TEXTURE_SIZE / 2.0f);
    glTexCoord2i(0, 1); glVertex2f(-TEXTURE_SIZE / 2.0f, TEXTURE_SIZE / 2.0f);

    // Finaliza a definição do polígono
    glEnd();

    // Habilita novamente o teste de profundidade para objetos 3D futuros
    glEnable(GL_DEPTH_TEST);
    // Habilita novamente a iluminação para objetos 3D futuros
    glEnable(GL_LIGHTING);
    // Habilita novamente a escrita no buffer de profundidade para objetos 3D futuros
    glDepthMask(GL_TRUE);
}

#endif // DESENHA_CAPA_H