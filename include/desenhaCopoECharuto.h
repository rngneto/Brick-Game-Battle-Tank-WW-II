#ifndef DESENHA_COPO_E_CHARUTO_H
#define DESENHA_COPO_E_CHARUTO_H

#include "dependencias.h"
#include "desenhaCubo.h"

// ---------------------------------------------------------------------
// Referência de escala: a bússola (ferramentaBussola.h) não aplica
// nenhum glScalef extra (fator 1.0) e tem raio 1.85. Usamos esse valor
// como "unidade real" da cena para calibrar copo e charuto por baixo.
// ---------------------------------------------------------------------

// Desenha o copo de whisky sólido, cilíndrico e bem estruturado em 3D de todos os ângulos
inline void desenhaCopoWhisky(float x, float y, float z)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    // Escala aumentada de 0.45f -> 2.0f (~4.4x maior).
    // Resultado: raio da base 2.0, borda 2.3, altura 4.6 -- ligeiramente
    // mais largo que a bússola (raio 1.85) e bem mais alto, como um
    // copo "rocks" de whisky de verdade ao lado dela.
    glScalef(2.0f, 2.0f, 2.0f);

    // A bússola liga a iluminação explicitamente antes de desenhar; o
    // copo não fazia isso e por isso saía "achatado" (sem sombreamento
    // de superfície), como na captura enviada. Salvamos o estado antes
    // de mexer nele para não afetar o resto da cena.
    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    // --- Passo 1: partes OPACAS primeiro (ordem importa p/ blending) ---

    // 1. Base externa sólida do copo (fundo fechado)
    glPushMatrix();
    glColor3f(0.80f, 0.85f, 0.90f);
    gluDisk(quad, 0.0, 1.0f, 32, 1);
    glPopMatrix();

    // 2. Líquido de Whisky -- tom âmbar-dourado saturado (referência:
    //    garrafa de Jack Daniel's). A luz especular padrão (branca,
    //    brilhante) estava "lavando" a cor em primeira pessoa, deixando-a
    //    bege/pálida -- por isso zeramos o especular do líquido abaixo.
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.2f);
    glColor3f(0.46f, 0.22f, 0.04f);
    {
        GLfloat semBrilho[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, semBrilho);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
    }
    gluCylinder(quad, 0.95f, 1.08f, 1.15f, 32, 16);
    // Tampa superior do líquido (nível abaixo do topo do copo, deixando
    // espaço para os cubos de gelo boiarem e furarem a superfície)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 1.15f);
    gluDisk(quad, 0.0, 1.08f, 32, 1);
    glPopMatrix();
    glPopMatrix();

    // Restaura o especular padrão (branco, com brilho) para o gelo e o
    // vidro logo abaixo, que devem continuar com aparência molhada/brilhosa.
    {
        GLfloat brilhoPadrao[4] = { 0.9f, 0.9f, 0.9f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, brilhoPadrao);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 40.0f);
    }

    // 3. Cubos de gelo -- agora boiando na superfície do líquido (nível
    //    do topo do whisky = z 1.15), parcialmente submersos, com leve
    //    rotação individual para não parecerem cubos alinhados/artificiais.
    glPushMatrix();
    glTranslatef(-0.40f, 0.30f, 1.05f);
    glRotatef(18.0f, 0.3f, 0.7f, 0.1f);
    desenhaCubo(0.0f, 0.0f, 0.0f, 0.55f, 0.88f, 0.94f, 0.98f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.35f, -0.15f, 1.18f);
    glRotatef(-25.0f, 0.1f, 0.4f, 0.9f);
    desenhaCubo(0.0f, 0.0f, 0.0f, 0.50f, 0.85f, 0.92f, 0.97f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.05f, -0.35f, 1.30f);
    glRotatef(40.0f, 0.6f, 0.2f, 0.5f);
    desenhaCubo(0.0f, 0.0f, 0.0f, 0.45f, 0.90f, 0.95f, 0.99f);
    glPopMatrix();

    // --- Passo 2: partes TRANSPARENTES por último, com depth write off ---
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // 4. Paredes externas do copo de vidro
    glPushMatrix();
    glColor4f(0.85f, 0.88f, 0.92f, 0.5f);
    gluCylinder(quad, 1.0f, 1.15f, 2.3f, 32, 16);
    glPopMatrix();

    // 5. Borda superior sólida do copo (fechando a espessura do vidro)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 2.3f);
    glColor4f(0.90f, 0.93f, 0.96f, 0.6f);
    gluDisk(quad, 1.0f, 1.15f, 32, 1);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    gluDeleteQuadric(quad);
    glPopAttrib();
    glPopMatrix();
}

// Desenha o charuto deitado horizontalmente com as duas pontas perfeitamente fechadas em 3D
inline void desenhaCharuto(float x, float y, float z, float rotacaoZ)
{
    glPushMatrix();
    glTranslatef(x, y, z);

    // Deita o charuto horizontalmente na mesa
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(rotacaoZ, 0.0f, 0.0f, 1.0f);
    // Escala aumentada de 0.35f -> 1.6f (~4.6x maior).
    // Resultado: raio 0.56, comprimento 5.6 -- cerca de 1,5x o diâmetro
    // da bússola, proporção condizente com um charuto real ao lado dela.
    glScalef(1.6f, 1.6f, 1.6f);

    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    // 1. Corpo principal do charuto (marrom tabaco)
    glPushMatrix();
    glColor3f(0.26f, 0.13f, 0.04f);
    gluCylinder(quad, 0.35f, 0.35f, 3.5f, 24, 16);
    glPopMatrix();

    // 2. Ponta traseira fechada (onde se corta/fuma)
    //    OBS: por padrão o gluDisk() aponta a normal em +Z (para DENTRO
    //    do charuto nesta posição), então se a cena descarta faces
    //    traseiras (GL_CULL_FACE) essa tampa "some" e o charuto parece
    //    aberto/oco desse lado. Invertemos a orientação do quadric só
    //    para este disco, pra normal apontar corretamente pra fora (-Z).
    glPushMatrix();
    glColor3f(0.20f, 0.10f, 0.03f);
    gluQuadricOrientation(quad, GLU_INSIDE);
    gluDisk(quad, 0.0, 0.35f, 24, 1);
    gluQuadricOrientation(quad, GLU_OUTSIDE);
    glPopMatrix();

    // 3. Anilha/Rótulo dourado do charuto
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 2.2f);
    glColor3f(0.85f, 0.70f, 0.15f);
    gluCylinder(quad, 0.36f, 0.36f, 0.4f, 24, 16);
    glPopMatrix();

    // 4. Ponta dianteira -- fechada e arredondada, sem brasa (referência:
    //    charuto apagado, com as duas pontas fechadas no mesmo tom de
    //    tabaco). Antes havia um cone + esfera vermelhos que não fechavam
    //    perfeitamente o raio do corpo, deixando a ponta com aparência oca.
    //    Agora é uma única esfera com o raio exatamente igual ao do
    //    cilindro principal (0.35), centrada bem na borda -- fecha o tubo
    //    sem costura e sem buraco.
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 3.5f);
    glColor3f(0.26f, 0.13f, 0.04f);
    gluSphere(quad, 0.35f, 24, 16);
    glPopMatrix();

    gluDeleteQuadric(quad);
    glPopAttrib();
    glPopMatrix();
}

#endif // DESENHA_COPO_E_CHARUTO_H