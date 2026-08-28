#ifndef PREDIOS_COMUNS_H
#define PREDIOS_COMUNS_H

#include "dependencias.h"

enum TipoPredio {
    PREDIO_TORRE = 0,
    PREDIO_CASARAO = 1
};

struct PredioIndividual {
    float x;
    float y;
    float largura;
    float profundidade;
    float altura;
    float alturaTelhado;
    TipoPredio tipo;
    float tomCor;
};

#endif // PREDIOS_COMUNS_H