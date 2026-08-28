#ifndef AVIAO_ESTRUTURAS_H
#define AVIAO_ESTRUTURAS_H

#include <vector>

struct ProjetilAereo {
    float x, y, z;
    float dx, dy;
    float vida;
};

struct PontoColisaoAviao {
    float x, y;
};

#endif // AVIAO_ESTRUTURAS_H