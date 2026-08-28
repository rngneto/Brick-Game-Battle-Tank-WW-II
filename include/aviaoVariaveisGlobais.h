#ifndef AVIAO_VARIAVEIS_GLOBAIS_H
#define AVIAO_VARIAVEIS_GLOBAIS_H

#include <vector>
#include "aviaoEstruturas.h"

inline float aviaoX = -50.0f;
inline float aviaoY = 10.0f;
inline float aviaoZ = 6.0f;       
inline float velAviao = 0.05f;     

inline float dirX = 1.0f;         
inline float dirY = 0.0f;         
inline float anguloVoo = -90.0f;  

inline int tempoEspera = 0;       
inline bool emVoo = true;         
inline int contadorTiroFab = 0;   
inline float tempoZigZag = 0.0f;  

inline float timerPiscaDano = 0.0f;

inline bool quedaFinalIniciada = false;
inline bool alemaoCaiuNoChao = false;
inline bool colisaoCadastrada = false;

inline bool brasilTerminouPassadaAtual = false;

inline std::vector<PontoColisaoAviao> gradeColisaoAviao;
inline std::vector<ProjetilAereo> tirosAereos;

inline float alemaoCaidoX = 0.0f;
inline float alemaoCaidoY = 0.0f;

inline bool vooVitoriaAtivo = false;
inline float vooVitoriaX = 0.0f;
inline float vooVitoriaY = 0.0f;
inline float vooVitoriaDirXInicial = 1.0f;
inline float vooVitoriaDirYInicial = 0.0f;
inline float vooVitoriaDirXAlvo = 1.0f;
inline float vooVitoriaDirYAlvo = 0.0f;
inline float vooVitoriaAngulo = -90.0f;
inline float vooVitoriaDistancia = 0.0f;

#endif // AVIAO_VARIAVEIS_GLOBAIS_H