#ifndef RENDERIZA_CENA_MUNDO_H
#define RENDERIZA_CENA_MUNDO_H

#include "renderizaCenaGlobals.h"
#include "renderizaAvioes.h"

inline GLuint desenhaCenarioDeFundo()
{
    // Reseta a cor logo no início, pra nenhum overlay/vinheta do frame
    // anterior vazar tingimento pro chão/cenário deste frame.
    glColor3f(1.0f, 1.0f, 1.0f);

    if (faseAtual == 1)
    {
        glDisable(GL_FOG); 
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        desenhaMesaMilitarVerde();
        renderAviao();
    }
    else
    {
        // Fundo carmesim unificado para todos os modos de câmera na Fase 2
        glClearColor(0.12f, 0.01f, 0.01f, 1.0f);
        desenhaLama();
    }

    if (faseAtual == 1)
    {
        glDisable(GL_FOG);
        desenhaBordasSinuca();
    }
    else
    {
        glDisable(GL_LIGHTING);

        // O céu carmesim agora é renderizado em TODOS os modos de câmera na Fase 2
        desenhaCeuGradienteCarmesim();

        // Sempre restaura o estado de profundidade aqui, independente da
        // câmera — sem isso, no modo 1 o depth test ficava no que o overlay
        // do frame anterior tivesse deixado, e o chão saía "manchado".
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);

        // Configuração da névoa carmesim para todo o ambiente
        glEnable(GL_FOG);
        GLfloat corNevoa[4] = { 0.12f, 0.01f, 0.01f, 1.0f };
        
        glFogfv(GL_FOG_COLOR, corNevoa);
        glFogi(GL_FOG_MODE, GL_EXP2);

        // Configura densidade por câmera para a névoa engolir o horizonte das casas corretamente
        float densidadeFog = 0.010f;
        switch (cameraMode)
        {
            case 7: densidadeFog = 0.035f; break;
            case 3: densidadeFog = 0.025f; break;
            case 2: densidadeFog = 0.020f; break;
            case 6: densidadeFog = 0.014f; break;
            case 1: densidadeFog = 0.030f; break;
            default: densidadeFog = 0.010f; break;
        }
        glFogf(GL_FOG_DENSITY, densidadeFog);
        glHint(GL_FOG_HINT, GL_NICEST);

        if (use_texture) glEnable(GL_TEXTURE_2D);
        else glDisable(GL_TEXTURE_2D);

        if (use_light) glEnable(GL_LIGHTING);
        else glDisable(GL_LIGHTING);

        configuraIluminacaoFase2();
        atualizaPosicaoLuzesFase2(tanque.x, tanque.y);
        desenhaAnelTerrenoExterior();
        desenhaAcampamentoConcentracao();
    }

    if (use_texture) glEnable(GL_TEXTURE_2D);
    else glDisable(GL_TEXTURE_2D);

    if (use_light) glEnable(GL_LIGHTING);
    else glDisable(GL_LIGHTING);

    GLuint mode;
    if (faseAtual == 1)
    {
        mode = use_gouraud ? (GLM_SMOOTH | GLM_TEXTURE) : (GLM_FLAT | GLM_TEXTURE);
        desfazIluminacaoFase2();
        glDisable(GL_FOG);
    }
    else
    {
        mode = (GLM_SMOOTH | GLM_TEXTURE);

        configura4Holofotes();
        atualiza4Holofotes();
    }

    glColor3f(1.0f, 1.0f, 1.0f);

    return mode;
}

#endif // RENDERIZA_CENA_MUNDO_H