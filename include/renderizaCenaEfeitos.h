#ifndef RENDERIZA_CENA_EFEITOS_H
#define RENDERIZA_CENA_EFEITOS_H

#include "renderizaCenaGlobals.h"

inline void desenhaFiltroNoturno(int windowWidth, int windowHeight, float intensidade)
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, windowWidth, 0, windowHeight, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glBegin(GL_QUADS);
    glColor4f(0.0f, 0.0f, 0.0f, intensidade);
    glVertex2f(0.0f, 0.0f);
    glVertex2f((float)windowWidth, 0.0f);
    glVertex2f((float)windowWidth, (float)windowHeight);
    glVertex2f(0.0f, (float)windowHeight);
    glEnd();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}

inline void desenhaTelaYouDied(int windowWidth, int windowHeight)
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_LINE_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, windowWidth, 0, windowHeight, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    static std::chrono::steady_clock::time_point inicioTela;
    static bool telaIniciada = false;
    if (!telaIniciada)
    {
        inicioTela = std::chrono::steady_clock::now();
        telaIniciada = true;
    }
    float tempoTela = std::chrono::duration<float>(std::chrono::steady_clock::now() - inicioTela).count();
    float fade = std::min(tempoTela / 1.8f, 1.0f);

    float alphaBorda = 0.92f * fade;
    float alphaCentro = 0.55f * fade;
    glBegin(GL_QUADS);
    glColor4f(0.04f, 0.0f, 0.0f, alphaBorda);
    glVertex2f(0.0f, 0.0f);
    glVertex2f((float)windowWidth, 0.0f);
    glColor4f(0.05f, 0.0f, 0.0f, alphaCentro);
    glVertex2f((float)windowWidth, windowHeight * 0.5f);
    glVertex2f(0.0f, windowHeight * 0.5f);
    glEnd();
    glBegin(GL_QUADS);
    glColor4f(0.05f, 0.0f, 0.0f, alphaCentro);
    glVertex2f(0.0f, windowHeight * 0.5f);
    glVertex2f((float)windowWidth, windowHeight * 0.5f);
    glColor4f(0.04f, 0.0f, 0.0f, alphaBorda);
    glVertex2f((float)windowWidth, (float)windowHeight);
    glVertex2f(0.0f, (float)windowHeight);
    glEnd();

    std::string texto = "YOU DIED";
    float scale = windowWidth / 1500.0f;
    float espacamentoExtra = 24.0f;

    float textWidth = 0;
    for (size_t i = 0; i < texto.size(); i++)
    {
        textWidth += glutStrokeWidth(GLUT_STROKE_ROMAN, texto[i]);
        if (i + 1 < texto.size())
            textWidth += espacamentoExtra;
    }
    textWidth *= scale;

    float baseX = (windowWidth / 2.0f) - (textWidth / 2.0f);
    float baseY = (windowHeight / 2.0f) - (30.0f * scale);

    // ==========================================
    // LINHAS ORNAMENTAIS CORRIGIDAS (MAIS ALTAS)
    // ==========================================
    glColor4f(0.55f, 0.08f, 0.05f, fade * 0.8f);
    glLineWidth(1.5f);
    float linhaMetade = textWidth * 0.42f;
    float linhaGap = textWidth * 0.10f;
    auto desenhaLinhaOrnamental = [&](float y)
    {
        glBegin(GL_LINES);
        glVertex2f(windowWidth / 2.0f - linhaMetade, y);
        glVertex2f(windowWidth / 2.0f - linhaGap, y);
        glVertex2f(windowWidth / 2.0f + linhaGap, y);
        glVertex2f(windowWidth / 2.0f + linhaMetade, y);
        glEnd();
    };

    desenhaLinhaOrnamental(baseY + 125.0f * scale); // Subida de 95 pra 125 (limpa o topo do texto)
    desenhaLinhaOrnamental(baseY - 20.0f * scale);  // Subida de -30 pra -20 (abraça a base)

    glColor4f(0.25f, 0.0f, 0.0f, fade * 0.5f);
    glLineWidth(6.0f);
    glPushMatrix();
    glTranslatef(baseX, baseY, 0.0f);
    glScalef(scale, scale, 1.0f);
    for (char c : texto)
    {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
        glTranslatef(espacamentoExtra, 0.0f, 0.0f);
    }
    glPopMatrix();

    glColor4f(0.62f, 0.06f, 0.04f, fade);
    glLineWidth(2.4f);
    glPushMatrix();
    glTranslatef(baseX, baseY, 0.0f);
    glScalef(scale, scale, 1.0f);
    for (char c : texto)
    {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
        glTranslatef(espacamentoExtra, 0.0f, 0.0f);
    }
    glPopMatrix();

    // ==========================================
    // AVISO PARA VOLTAR AO MENU (PISCA SUAVE)
    // ==========================================
    if (tempoTela > 2.0f)
    { // Só aparece o menu depois de 2 segundos de morte
        glColor4f(0.7f, 0.7f, 0.7f, (0.4f + 0.6f * sin((tempoTela - 2.0f) * 3.0f)));
        std::string txtMenu = "Pressione m/M para Menu Inicial";
        float scaleMenu = windowWidth / 4500.0f;
        float menuWidth = 0;
        for (char c : txtMenu)
            menuWidth += glutStrokeWidth(GLUT_STROKE_ROMAN, c);

        glPushMatrix();
        glTranslatef((windowWidth / 2.0f) - ((menuWidth * scaleMenu) / 2.0f), windowHeight * 0.20f, 0.0f);
        glScalef(scaleMenu, scaleMenu, 1.0f);
        glLineWidth(1.5f);
        for (char c : txtMenu)
            glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
        glPopMatrix();
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}

#endif // RENDERIZA_CENA_EFEITOS_H
