#ifndef FISICA_DETECCAO_H
#define FISICA_DETECCAO_H

#include <cmath>
#include <algorithm> 
#include "esferaEnvolvente.h"
#include "caixaEnvolvente.h"
#include "cilindroEnvolvente.h"

// Estrutura que guarda os dados de uma colisão resolvida matematicamente
struct ManifoldColisao {
    bool colidiu;
    float ajusteX;
    float ajusteY;
    float ajusteZ;
};

class FisicaDeteccao {
public:
    // Retorna apenas se colidiu (rápido)
    static bool checarEsferaEsferaBool(const EsferaEnvolvente& e1, const EsferaEnvolvente& e2) {
        float dx = e1.x - e2.x;
        float dy = e1.y - e2.y;
        float dz = e1.z - e2.z;
        float distanciaQuadrada = (dx * dx) + (dy * dy) + (dz * dz);
        float somaRaios = e1.raio + e2.raio;
        return distanciaQuadrada <= (somaRaios * somaRaios);
    }

    // Retorna se colidiu E os vetores para afastar as esferas (evita calcular raiz quadrada duas vezes)
    static ManifoldColisao checarEsferaEsfera(const EsferaEnvolvente& e1, const EsferaEnvolvente& e2) {
        ManifoldColisao m = {false, 0.0f, 0.0f, 0.0f};
        
        float dx = e1.x - e2.x;
        float dy = e1.y - e2.y;
        float dz = e1.z - e2.z;
        float distanciaQuadrada = (dx * dx) + (dy * dy) + (dz * dz);
        float somaRaios = e1.raio + e2.raio;

        if (distanciaQuadrada < (somaRaios * somaRaios)) {
            m.colidiu = true;
            float distancia = std::sqrt(distanciaQuadrada);
            if (distancia > 0.0001f) {
                float overlap = somaRaios - distancia;
                m.ajusteX = (dx / distancia) * (overlap / 2.0f);
                m.ajusteY = (dy / distancia) * (overlap / 2.0f);
                m.ajusteZ = (dz / distancia) * (overlap / 2.0f);
            }
        }
        return m;
    }

    static bool checarEsferaCaixa(const EsferaEnvolvente& esfera, const CaixaEnvolvente& caixa) {
        // Uso de std::clamp remove aquele monte de if/else
        float pontoMaisProximoX = std::max(caixa.minX, std::min(esfera.x, caixa.maxX));
        float pontoMaisProximoY = std::max(caixa.minY, std::min(esfera.y, caixa.maxY));
        float pontoMaisProximoZ = std::max(caixa.minZ, std::min(esfera.z, caixa.maxZ));

        float dx = esfera.x - pontoMaisProximoX;
        float dy = esfera.y - pontoMaisProximoY;
        float dz = esfera.z - pontoMaisProximoZ;

        return (dx * dx + dy * dy + dz * dz) <= (esfera.raio * esfera.raio);
    }

    static bool checarEsferaCilindro(const EsferaEnvolvente& esfera, const CilindroEnvolvente& cilindro) {
        float dx = esfera.x - cilindro.centroX;
        float dy = esfera.y - cilindro.centroY;
        float distHorizontalQuadrada = (dx * dx) + (dy * dy);
        float somaRaios = esfera.raio + cilindro.raio;

        bool colidiuHorizontal = distHorizontalQuadrada <= (somaRaios * somaRaios);
        bool colidiuVertical = (esfera.z + esfera.raio >= cilindro.minZ) && 
                               (esfera.z - esfera.raio <= cilindro.maxZ);

        return colidiuHorizontal && colidiuVertical;
    }
};

#endif // FISICA_DETECCAO_H