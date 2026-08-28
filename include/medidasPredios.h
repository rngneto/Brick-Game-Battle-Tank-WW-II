#ifndef MEDIDAS_PREDIOS_H
#define MEDIDAS_PREDIOS_H

// ------------------------------------------------------------------
// Medidas fixas (independentes do tamanho de cada prédio) usadas por
// desenhaEscadaEPortaPredio, desenhaTelhadoPredio e desenhaCalhasPredio.
// ------------------------------------------------------------------
inline const float larguraPortaPredio = 1.6f;       // Largura fixa da porta
inline const float alturaPortaPredio = 2.4f * 1.2f; // Altura fixa da porta, +20%
inline const int quantidadeDegrausPredio = 3;
inline const float alturaDegrauPredio = 0.10f;
inline const float alturaTotalEscadaPredio = quantidadeDegrausPredio * alturaDegrauPredio;

inline const float hTelhadoPredio = 1.6f;
inline const float beiralPredio = 0.35f;

#endif // MEDIDAS_PREDIOS_H
