#ifndef GERENCIA_MINAS_H
#define GERENCIA_MINAS_H

#include <cmath>
#include <vector>
#include <iostream>

#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include <GLUT/glut.h>
#else
    #include <GL/glut.h>
#endif

#include "gerenciaAudio.h"
#include "tanqueJogador.h"
#include "esferaEnvolvente.h"
#include "dependencias.h"

extern AudioManager audioManager;
extern bool youDied;

struct Mina
{
    EsferaEnvolvente esfera;
    bool ativa; // Controla se a mina ainda existe no mapa
};

void inicializaMinas(std::vector<Mina>& listaMinas)
{
    listaMinas.clear();
        
    // Posições alinhadas com a defesa dos tanques inimigos (Ordenadas por X, depois por Y)
    std::pair<float, float> posicoes[] = {
        {-5.0f,   8.5f},  //  1: X = -5.0, Y = 8.5
        { 0.0f,  20.0f},  //  2: X =  0.0, Y = 20.0
        { 5.0f,  17.0f},  //  3: X =  5.0, Y = 17.0
        {10.0f,   6.0f},  //  4: X = 10.0, Y = 6.0
        {11.0f,  14.5f},  //  5: X = 11.0, Y = 14.5
        {18.0f,  15.0f},  //  6: X = 18.0, Y = 15.0        
        {22.0f,  -2.5f},  //  7: X = 22.0, Y = -2.5 
        {29.5f,   4.0f},  //  8: X = 29.5, Y = 4.0
        {30.0f,   0.0f},  //  9: X = 30.0, Y = 0.0
        {30.0f,  20.0f}   // 10: X = 30.0, Y = 20.0
    };

    for (const auto& pos : posicoes)
    {
        Mina m;
        m.esfera.x = pos.first;
        m.esfera.y = pos.second;
        m.esfera.z = 0.0f;
        m.esfera.raio = 1.5f;
        m.ativa = true;
        listaMinas.push_back(m);
    }
}

// Auxiliar para desenhar círculos preenchidos
void desenhaCirculoPreenchido(float raio, float R, float G, float B)
{
    glColor3f(R, G, B);
    int numSegmentos = 40;
    glBegin(GL_POLYGON);
    for (int i = 0; i < numSegmentos; i++)
    {
        float angulo = 2.0f * M_PI * i / numSegmentos;
        glVertex3f(raio * std::cos(angulo), raio * std::sin(angulo), 0.0f);
    }
    glEnd();
}

// Auxiliar para desenhar apenas o contorno de um círculo
void desenhaContornoCirculo(float raio, float R, float G, float B, float espessura = 2.0f)
{
    glLineWidth(espessura);
    glColor3f(R, G, B);
    int numSegmentos = 40;
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < numSegmentos; i++)
    {
        float angulo = 2.0f * M_PI * i / numSegmentos;
        glVertex3f(raio * std::cos(angulo), raio * std::sin(angulo), 0.002f);
    }
    glEnd();
    glLineWidth(1.0f); // Reseta a espessura da linha padrão
}

// Desenha a mina com formas básicas usando cores RGB exatas e camadas de Z ajustadas
void desenhaGeometriaMina(float x, float y, float z, float raio)
{
    glDisable(GL_LIGHTING);
    glPushMatrix();
    
    // Base da mina centralizada no ponto geométrico puro do mapa, sem offsets manuais
    glTranslatef(x, y, z); 

    // 1. CÍRCULO GRANDE EXTERNO (RGB: 51, 51, 0)
    // Z = 0.01f para se posicionar imediatamente acima da textura do solo
    glColor3f(51.0f / 255.0f, 51.0f / 255.0f, 0.0f / 255.0f);
    int numSegmentos = 60;
    glBegin(GL_POLYGON);
    for (int i = 0; i < numSegmentos; i++)
    {
        float angulo = 2.0f * M_PI * i / numSegmentos;
        glVertex3f(raio * std::cos(angulo), raio * std::sin(angulo), 0.01f);
    }
    glEnd();

    // 2. CÍRCULO INTERNO MENOR (RGB: 64, 54, 32)
    // Z = 0.02f para ficar ligeiramente acima da base grande
    float raioInterno = raio * 0.55f;
    glColor3f(64.0f / 255.0f, 54.0f / 255.0f, 32.0f / 255.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < numSegmentos; i++)
    {
        float angulo = 2.0f * M_PI * i / numSegmentos;
        glVertex3f(raioInterno * std::cos(angulo), raioInterno * std::sin(angulo), 0.02f);
    }
    glEnd();

    // 3. CRUZ PRETA CENTRALIZADA (Preto absoluto)
    // Z = 0.03f para coroar o detonador no ponto mais alto sem sobreposições falhas
    glColor3f(0.0f, 0.0f, 0.0f);
    
    // Espessura dos braços da cruz calibrada em relação ao tamanho do núcleo
    float espessuraBraco = raioInterno * 0.2f; 

    // Braço Horizontal da Cruz
    glBegin(GL_POLYGON);
        glVertex3f(-raioInterno, -espessuraBraco, 0.03f);
        glVertex3f(raioInterno, -espessuraBraco, 0.03f);
        glVertex3f(raioInterno, espessuraBraco, 0.03f);
        glVertex3f(-raioInterno, espessuraBraco, 0.03f);
    glEnd();

    // Braço Vertical da Cruz
    glBegin(GL_POLYGON);
        glVertex3f(-espessuraBraco, -raioInterno, 0.035f); 
        glVertex3f(espessuraBraco, -raioInterno, 0.035f);
        glVertex3f(espessuraBraco, raioInterno, 0.035f);
        glVertex3f(-espessuraBraco, raioInterno, 0.035f);
    glEnd();

    glPopMatrix();
    glEnable(GL_LIGHTING);
}

// Renderiza o aramado (wireframe) tridimensional da área de dano perfeitamente alinhado
void desenhaEsferaEnvolventeMina(float x, float y, float z, float raio)
{
    glDisable(GL_LIGHTING);
    glPushMatrix();
    
    // Translada exatamente para o mesmo centro, com Z ligeiramente maior para não falhar
    glTranslatef(x, y, z + 0.05f); 
    
    glColor3f(1.0f, 0.0f, 0.0f); // Vermelho puro para depuração visual
    glutWireSphere(raio, 8, 16); 
    
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

// Verifica a colisão de forma pura usando a posição central direta (X, Y)
bool verificaColisaoTanqueMina(const Tanque& tanque, const Mina& mina)
{
    if (!mina.ativa) return false;

    // Distância euclidiana direta e limpa entre as variáveis de controle
    float deltaX = tanque.x - mina.esfera.x;
    float deltaY = tanque.y - mina.esfera.y;
    float distanciaCentro = std::sqrt(deltaX * deltaX + deltaY * deltaY);

    // Raio combinado baseado nas dimensões puras dos objetos
    float raioColisaoCombinado = 4.7f; 

    return (distanciaCentro < raioColisaoCombinado);
}

void processaEMonitoraMinas(Tanque& tanque, std::vector<Mina>& listaMinas)
{
    if (listaMinas.empty())
    {
        inicializaMinas(listaMinas);
        return;
    }

    for (size_t i = 0; i < listaMinas.size(); ++i)
    {
        Mina& mina = listaMinas[i];
        
        if (mina.ativa)
        {
            // Aciona o desenho modular isolado da mina
            desenhaGeometriaMina(mina.esfera.x, mina.esfera.y, mina.esfera.z, mina.esfera.raio);

            // Desenha o aramado vermelho de depuração perfeitamente alinhado
            // desenhaEsferaEnvolventeMina(mina.esfera.x, mina.esfera.y, mina.esfera.z, mina.esfera.raio);
            
            if (tanque.vivo && verificaColisaoTanqueMina(tanque, mina))
            {
                // 1. DESATIVA A MINA IMEDIATAMENTE (Sume e impede múltiplos hits)
                listaMinas[i].ativa = false; 
                mina.ativa = false; 

                // 2. APLICA O DANO ÚNICO RIGOROSO (Reduz apenas 1 ponto)
                if (tanque.vidaRestante > 0)
                {
                    tanque.vidaRestante -= 1;
                }

                std::cout << "💥 EXPLOSÃO! Mina[" << i << "] explodiu. Vida restante: " << tanque.vidaRestante << std::endl;

                // 3. VERIFICA CONDIÇÃO CRÍTICA DE MORTE
                if (tanque.vidaRestante <= 0)
                {
                    tanque.x = -9999.0f;  
                    tanque.y = -9999.0f;
                    tanque.vivo = false;
                    youDied = true; 

                    std::cout << "💀 GAME OVER: Tanque Brasileiro destruído!" << std::endl;
                    
                    // Dispara a música de derrota de forma única e definitiva
                    audioManager.playAudio(TRACK8); 
                }
                
                // Força a saída do frame de varredura para reestabilizar o vetor
                break; 
            }
        }
    }
}

#endif // GERENCIA_MINAS_H