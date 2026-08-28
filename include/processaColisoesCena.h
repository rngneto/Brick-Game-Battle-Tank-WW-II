#ifndef PROCESSA_COLISOES_CENA_H
#define PROCESSA_COLISOES_CENA_H

#include "caixaEnvolvente.h"
#include "cilindroEnvolvente.h"
#include "gerenciaBordasMesa.h"
#include "gerenciaCaixasEnvolventes.h"
#include "gerenciaCilindrosEnvolventes.h"
#include "gerenciaColisao.h"
#include "colisaoSinuca.h" 
#include "prediosBunker.h"
#include "tanqueBigChico.h"
#include "tanqueChefaoAlemanha.h"
#include "tanqueJogador.h"
#include "tanquesInimigos.h"
#include <cmath>
#include <iostream>
#include <vector>

extern int faseAtual;
extern bool exibeWireframeColisao;

extern std::vector<Bomba> balas;
extern std::vector<BombaInimiga> balasInimigas;
extern std::vector<CaixaEnvolvente> caixasEnvolventesMesa;
extern std::vector<CilindroEnvolvente> cilindrosEnvolventesMesa;

extern Tanque tanque;
extern Chefao tigerII;
extern BigChico bigChico;

inline void resolveBlocoSolidoGenerico(float& x, float& y, float raio, float minX, float maxX, float minY, float maxY) {
    if (x + raio > minX && x - raio < maxX && y + raio > minY && y - raio < maxY) {
        float distEsq = (x + raio) - minX;
        float distDir = maxX - (x - raio);
        float distBaixo = (y + raio) - minY;
        float distCima = maxY - (y - raio);

        float minOverlap = distEsq;
        int dir = 0; 
        
        if (distDir < minOverlap) { minOverlap = distDir; dir = 1; }
        if (distBaixo < minOverlap) { minOverlap = distBaixo; dir = 2; }
        if (distCima < minOverlap) { minOverlap = distCima; dir = 3; }

        if (dir == 0) x = minX - raio;
        else if (dir == 1) x = maxX + raio;
        else if (dir == 2) y = minY - raio;
        else if (dir == 3) y = maxY + raio;
    }
}

// Essa física agora será aplicada para TUDO! (Jogador, IAs e Chefões)
inline void verificarColisaoCenarioFase2(float& x, float& y, float r) {
    resolveBlocoSolidoGenerico(x, y, r, -102.0f, -100.0f, -62.0f, 62.0f); 
    resolveBlocoSolidoGenerico(x, y, r, 100.0f, 102.0f, -62.0f, 62.0f);   
    resolveBlocoSolidoGenerico(x, y, r, -102.0f, 102.0f, -62.0f, -60.0f); 
    resolveBlocoSolidoGenerico(x, y, r, -102.0f, -15.4f, 60.0f, 62.0f);   
    resolveBlocoSolidoGenerico(x, y, r, -15.4f, -12.6f, 59.2f, 62.8f);    
    resolveBlocoSolidoGenerico(x, y, r, -12.6f, 0.0f, 60.5f, 61.5f);      
    resolveBlocoSolidoGenerico(x, y, r, 12.6f, 15.4f, 59.2f, 62.8f);      
    resolveBlocoSolidoGenerico(x, y, r, 15.4f, 102.0f, 60.0f, 62.0f);     

    for (const auto& pr : listaPrediosFase2) {
        resolveBlocoSolidoGenerico(x, y, r, pr.x, pr.x + pr.largura, pr.y - pr.profundidade, pr.y);
    }

    float wWing = admCasaraoGlobal.largura * 0.32f;
    float pWing = admCasaraoGlobal.profundidade * 1.4f;
    float ayWing = admCasaraoGlobal.y - admCasaraoGlobal.profundidade + 0.1f;

    resolveBlocoSolidoGenerico(x, y, r, admCasaraoGlobal.x, admCasaraoGlobal.x + admCasaraoGlobal.largura, ayWing, admCasaraoGlobal.y);
    resolveBlocoSolidoGenerico(x, y, r, admCasaraoGlobal.x, admCasaraoGlobal.x + wWing, ayWing - pWing, ayWing);
    resolveBlocoSolidoGenerico(x, y, r, admCasaraoGlobal.x + admCasaraoGlobal.largura - wWing, admCasaraoGlobal.x + admCasaraoGlobal.largura, ayWing - pWing, ayWing);
}

inline bool esferaSobrepoeCaixaFase2(float x, float y, float raio, float minX, float maxX, float minY, float maxY) {
    return x + raio >= minX && x - raio <= maxX && y + raio >= minY && y - raio <= maxY;
}

template <typename T>
inline void desativarBalaFase2(T& bala) {
    bala.tiroAtivo = false; bala.colidiu = true; bala.alcanceTiro = 0.0;
}

template <typename T>
inline bool ricochetearBalaEmCaixaFase2(T& bala, float minX, float maxX, float minY, float maxY) {
    float raio = bala.esferaBomba.raio > 0.0f ? bala.esferaBomba.raio : 0.6f;
    if (!esferaSobrepoeCaixaFase2(bala.xInicial, bala.yInicial, raio, minX, maxX, minY, maxY)) return false;

    float distEsq = std::abs(bala.xInicial - minX);
    float distDir = std::abs(bala.xInicial - maxX);
    float distInf = std::abs(bala.yInicial - minY);
    float distSup = std::abs(bala.yInicial - maxY);

    float minDist = distEsq; int face = 0; 
    if (distDir < minDist) { minDist = distDir; face = 1; }
    if (distInf < minDist) { minDist = distInf; face = 2; }
    if (distSup < minDist) { face = 3; }

    if (face == 0 || face == 1) bala.direcaoTiro = 360 - bala.direcaoTiro;
    else bala.direcaoTiro = 180 - bala.direcaoTiro;

    while (bala.direcaoTiro < 0) bala.direcaoTiro += 360;
    bala.direcaoTiro %= 360;

    if (face == 0) bala.xInicial = minX - raio - 0.10f;
    else if (face == 1) bala.xInicial = maxX + raio + 0.10f;
    else if (face == 2) bala.yInicial = minY - raio - 0.10f;
    else bala.yInicial = maxY + raio + 0.10f;

    bala.esferaBomba.x = bala.xInicial;
    bala.esferaBomba.y = bala.yInicial;
    return true;
}

template <typename T>
inline bool balaAtingiuCaixaFase2(const T& bala, float minX, float maxX, float minY, float maxY) {
    float raio = bala.esferaBomba.raio > 0.0f ? bala.esferaBomba.raio : 0.6f;
    return esferaSobrepoeCaixaFase2(bala.xInicial, bala.yInicial, raio, minX, maxX, minY, maxY);
}

template <typename T, typename FuncaoColisao>
inline bool percorreCaixasCenarioFase2(T& bala, FuncaoColisao tratarCaixa) {
    if (tratarCaixa(bala, -102.0f, -100.0f, -62.0f,  62.0f)) return true;
    if (tratarCaixa(bala,  100.0f,  102.0f, -62.0f,  62.0f)) return true;
    if (tratarCaixa(bala, -102.0f,  102.0f, -62.0f, -60.0f)) return true;
    if (tratarCaixa(bala, -102.0f,  -15.4f,  60.0f,  62.0f)) return true;
    if (tratarCaixa(bala,  -15.4f,  -12.6f,  59.2f,  62.8f)) return true;
    if (tratarCaixa(bala,  -12.6f,    0.0f,  60.5f,  61.5f)) return true;
    if (tratarCaixa(bala,   12.6f,   15.4f,  59.2f,  62.8f)) return true;
    if (tratarCaixa(bala,   15.4f,  102.0f,  60.0f,  62.0f)) return true;

    for (const auto& predio : listaPrediosFase2) {
        if (tratarCaixa(bala, predio.x, predio.x + predio.largura, predio.y - predio.profundidade, predio.y)) return true;
    }

    float larguraAla = admCasaraoGlobal.largura * 0.32f;
    float profundidadeAla = admCasaraoGlobal.profundidade * 1.4f;
    float yBaseAla = admCasaraoGlobal.y - admCasaraoGlobal.profundidade + 0.1f;

    if (tratarCaixa(bala, admCasaraoGlobal.x, admCasaraoGlobal.x + admCasaraoGlobal.largura, yBaseAla, admCasaraoGlobal.y)) return true;
    if (tratarCaixa(bala, admCasaraoGlobal.x, admCasaraoGlobal.x + larguraAla, yBaseAla - profundidadeAla, yBaseAla)) return true;
    if (tratarCaixa(bala, admCasaraoGlobal.x + admCasaraoGlobal.largura - larguraAla, admCasaraoGlobal.x + admCasaraoGlobal.largura, yBaseAla - profundidadeAla, yBaseAla)) return true;
    return false;
}

inline void verificarRicocheteBalasJogadorFase2(std::vector<Bomba>& listaBalas) {
    for (auto& bala : listaBalas) {
        if (!bala.tiroAtivo || bala.colidiu) continue;
        percorreCaixasCenarioFase2(bala, [](Bomba& tiro, float minX, float maxX, float minY, float maxY) {
            return ricochetearBalaEmCaixaFase2(tiro, minX, maxX, minY, maxY);
        });
    }
}

inline void verificarBalasInimigasCenarioFase2(std::vector<BombaInimiga>& listaBalas) {
    for (auto& bala : listaBalas) {
        if (!bala.tiroAtivo || bala.colidiu) continue;

        if (bala.disparoChefao) {
            if (percorreCaixasCenarioFase2(bala, [](BombaInimiga& tiro, float minX, float maxX, float minY, float maxY) {
                return balaAtingiuCaixaFase2(tiro, minX, maxX, minY, maxY);
            })) { desativarBalaFase2(bala); }
        } else {
            percorreCaixasCenarioFase2(bala, [](BombaInimiga& tiro, float minX, float maxX, float minY, float maxY) {
                return ricochetearBalaEmCaixaFase2(tiro, minX, maxX, minY, maxY);
            });
        }
    }
}

inline void desenharDebugPrediosFase2() {
    if (!exibeWireframeColisao) return;

    auto desenhaCaixaGradeadaDebug = [](float minX, float maxX, float minY, float maxY, float alturaZ) {
        glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT | GL_POLYGON_BIT | GL_LINE_BIT);
        glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glColor3f(1.0f, 0.5f, 0.0f); glLineWidth(1.5f);

        float larguraX = maxX - minX, profundidadeY = maxY - minY;

        glBegin(GL_LINES);
            for (float z : {0.0f, alturaZ}) {
                glVertex3f(minX, minY, z); glVertex3f(maxX, minY, z);
                glVertex3f(minX, minY + profundidadeY * 0.5f, z); glVertex3f(maxX, minY + profundidadeY * 0.5f, z);
                glVertex3f(minX, maxY, z); glVertex3f(maxX, maxY, z);
            }
            for (float z : {0.0f, alturaZ}) {
                glVertex3f(minX, minY, z); glVertex3f(minX, maxY, z);
                glVertex3f(minX + larguraX * 0.5f, minY, z); glVertex3f(minX + larguraX * 0.5f, maxY, z);
                glVertex3f(maxX, minY, z); glVertex3f(maxX, maxY, z);
            }
        glEnd();
        glPopAttrib();
    };

    for (const auto& pr : listaPrediosFase2) {
        desenhaCaixaGradeadaDebug(pr.x, pr.x + pr.largura, pr.y - pr.profundidade, pr.y, pr.altura);
    }
}

inline void processaTodasColisoes(float velocidadeOriginalTanque)
{
    for (size_t i = 0; i < balas.size(); ++i) {
        if (balas[i].tiroAtivo) verificaColisoesBombaVsInimigos(balas[i], tigerII);
    }

    // Guarda o estado "estavam vivos" antes de processar as balas dessa rodada,
    // pra detectar o caso raro em que os dois chefões caem no mesmo instante.
    bool bigChicoVivoAntesDaRodada = bigChico.vivo;
    bool tigerVivoAntesDaRodada = tigerII.vivo;

    for (size_t i = 0; i < balasInimigas.size(); ++i) {
        if (balasInimigas[i].tiroAtivo) {
            verificaColisoesBombaInimigosVsTanqueBR(balasInimigas[i], tanque);
            verificaColisoesBombaInimigosVsInimigos(balasInimigas[i], tigerII);
            verificaColisoesChefesVsChefes(balasInimigas[i], tigerII, bigChico);
        }
    }

    if (bigChicoVivoAntesDaRodada && tigerVivoAntesDaRodada && !bigChico.vivo && !tigerII.vivo) {
        std::cout << "[DUELO] Big Chico e Tiger II caíram juntos, quase no mesmo instante!" << std::endl;
    }

    if (faseAtual == 1) 
    {
        verificarRicocheteBalasMesaSinuca(balas, true);
        verificarRicocheteBalasMesaSinuca(balasInimigas, false);
        
        verificarColisaoMesaSinuca<Tanque, true>(tanque, false); 
        verificarColisaoMesaSinuca<BigChico, false>(bigChico, true);

        float xAnterior = tanque.x, yAnterior = tanque.y;
        resolveColisaoTanqueComBordas(tanque, xAnterior, yAnterior);
        resolveColisaoTanqueComCaixasMesa(tanque, caixasEnvolventesMesa, xAnterior, yAnterior);
        resolveColisaoTanqueComCilindrosMesa(tanque, cilindrosEnvolventesMesa, xAnterior, yAnterior);

        verificaColisaoBalasVsBlocosTetris(balas);
        verificaColisaoBalasVsBlocosTetris(balasInimigas);
        verificarColisaoTanqueVsBlocosTetris(tanque);
        
        resolveColisaoTanqueComBordas(tanque, tanque.x, tanque.y);
        verificaColisoesBombaInimigosVsBombaInimigos(balasInimigas);
        verificaColisoesBombaPlayerVsBombaInimigos(balas, balasInimigas);
    }

    if (faseAtual == 2) 
    {
        // NOVA FÍSICA PARA TODOS OS TANQUES: O Segredo de não travar em prédio!
        verificarColisaoCenarioFase2(tanque.x, tanque.y, tanque.esfera.raio);
        tanque.esfera.x = tanque.x; tanque.esfera.y = tanque.y;

        for (auto& inimigo : listaInimigos) {
            if (inimigo.vivo) {
                verificarColisaoCenarioFase2(inimigo.x, inimigo.y, inimigo.esfera.raio);
                inimigo.esfera.x = inimigo.x; inimigo.esfera.y = inimigo.y;
            }
        }
        
        if (tigerII.vivo) {
            verificarColisaoCenarioFase2(tigerII.x, tigerII.y, tigerII.esferaChefao.raio);
            tigerII.esferaChefao.x = tigerII.x; tigerII.esferaChefao.y = tigerII.y;
        }

        verificarRicocheteBalasJogadorFase2(balas);
        verificarBalasInimigasCenarioFase2(balasInimigas);

        // Mesmo ricochete bala-vs-bala que já existia na fase 1 (choque frontal
        // entre balas inimigas, e "raspão" entre bala do jogador e bala inimiga).
        // As funções não dependem da geometria da mesa de sinuca, então valem
        // igual aqui na fase 2.
        verificaColisoesBombaInimigosVsBombaInimigos(balasInimigas);
        verificaColisoesBombaPlayerVsBombaInimigos(balas, balasInimigas);

        desenharDebugPrediosFase2(); 
    }

    verificarColisoes(tanque, tigerII, tanque.velocidade, velocidadeOriginalTanque);
}

#endif // PROCESSA_COLISOES_CENA_H