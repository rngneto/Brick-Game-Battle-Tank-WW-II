#ifndef GERENCIA_BOMBA_H
#define GERENCIA_BOMBA_H

#include <vector>
#include <cmath>

#include "esferaEnvolvente.h"

// Definição da estrutura para armazenar informações sobre cada tiro do jogador
typedef struct
{
    float xInicial;
    float yInicial;
    float zInicial;
    double velocidadeTiro;
    double alcanceTiro;
    int direcaoTiro;
    bool tiroAtivo;
    bool colidiu;        // Variável para rastrear se a bomba colidiu
    int corMunicao;      // ID da cor da munição (1 a 5)
    float corBomba[3];   // Cor da bomba (RGB)
    EsferaEnvolvente esferaBomba;
} Bomba;

// Definição da estrutura para armazenar informações sobre cada tiro dos inimigos
struct BombaInimiga
{
    float xInicial;
    float yInicial;
    float zInicial;
    double velocidadeTiro;
    double alcanceTiro;
    int direcaoTiro;
    bool tiroAtivo;
    bool colidiu;
    int corMunicao;
    float corBomba[3];
    EsferaEnvolvente esferaBomba;

    bool disparoChefao = false;
};

// Vetor para armazenar todos os tiros ativos do tanque brasileiro
inline std::vector<Bomba> balas;

// Vetor para armazenar todos os tiros ativos dos tanques inimigos
inline std::vector<BombaInimiga> balasInimigas;

// Função para desenhar uma esfera envolvente da bomba
inline void desenharEsferaEnvolventeBomba(const EsferaEnvolvente &esferaBomba)
{
    glDisable(GL_LIGHTING); // Desativa para a linha de depuração não sofrer com a iluminação
    glPushMatrix();
    glTranslatef(esferaBomba.x, esferaBomba.y, esferaBomba.z);
    glColor3f(1.0f, 1.0f, 1.0f); // Mantém a cor estável (Branco para depuração)
    glutWireSphere(esferaBomba.raio, 20, 20); // 20x20 já é suficiente para performance
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

// 4 Tipos de munição possíveis. No momento duas estão ativas: cubos e esferas
inline void municao(float xOrigem, float yOrigem, int direcao, int tipoMunicao, int corMunicao)
{
    // Desativa a iluminação para desenhar com cores consistentes
    glDisable(GL_LIGHTING);

    // Salva a matriz de transformação atual
    glPushMatrix();

    // Define a cor da munição
    switch (corMunicao)
    {
    case 1: // Brasil (Amarelo idêntico ao cano do tanque)
        glColor3f(0.9725f, 0.7647f, 0.0039f);
        break;
    case 2: // Alemanha / Tiger II: Amarelo Néon/Alemão
        glColor3f(1.0f, 1.0f, 0.0824f);
        break;
    case 3: // Itália: Verde Italiano
        glColor3f(0.0f, 0.5725f, 0.2157f);
        break;
    case 4: // Japão: Branco
        glColor3f(1.0f, 1.0f, 1.0f);
        break;
    case 5: // Rosa
        glColor3f(1.0f, 0.0f, 1.0f);
        break;
    default: 
        glColor3f(0.9725f, 0.7647f, 0.0039f); // Padrão com a cor exata do Brasil
        break;
    }

    // Translação limpa usando apenas as coordenadas reais
    glTranslatef(xOrigem, yOrigem, 0.5f);

    // Aplica a rotação de acordo com a direção do tiro sobre o próprio eixo (0,0)
    glRotatef(direcao, 0.0, 0.0, 1.0);

    // Define o tamanho da munição
    float tamanhoMunicao = 0.7;

    // Escala a munição para que tenha o tamanho desejado
    glScalef(tamanhoMunicao, tamanhoMunicao, tamanhoMunicao);

    // 4 formatos de bala de canhão disponíveis (todos renderizam centrados em 0,0,0)
    switch (tipoMunicao)
    {
    case 1: // Cubo
        glutSolidCube(1.0);
        break;
    case 2: // Esfera
        glutSolidSphere(0.7, 20, 20);
        break;
    case 3: // Triângulo (Centralizado na origem)
        glBegin(GL_TRIANGLES);
        glVertex3f(-0.5, -0.33, 0.0);
        glVertex3f(0.5, -0.33, 0.0);
        glVertex3f(0.0, 0.66, 0.0);
        glEnd();
        break;
    case 4: // Retângulo (Centralizado na origem)
    {
        float largura = 1.0;
        float altura = 3.5;
        glBegin(GL_QUADS);
        glVertex3f(-largura / 2, -altura / 2, 0.0);
        glVertex3f(largura / 2, -altura / 2, 0.0);
        glVertex3f(largura / 2, altura / 2, 0.0);
        glVertex3f(-largura / 2, altura / 2, 0.0);
        glEnd();
    }
    break;

    default:
        glutSolidCube(1.0); // Cubo como padrão
        break;
    }

    // Restaura a matriz de transformação original
    glPopMatrix();

    // Reativa a iluminação
    glEnable(GL_LIGHTING);
}

#endif // GERENCIA_BOMBA_H