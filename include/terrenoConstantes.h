#ifndef TERRENO_CONSTANTES_H
#define TERRENO_CONSTANTES_H

constexpr int TAMANHO_TEXTURA_LAMA = 256;
constexpr unsigned int SEMENTE_LAMA_INICIAL = 2606;
constexpr float Z_PLANO_LAMA = -0.08f;
constexpr float Z_ESTRADA = -0.06f;
constexpr float Z_CRATERA = -0.055f;

// Raios da elipse do terreno externo (casando com o domo redondo do céu,
// em vez do quadrado anterior). X maior que Y porque o bunker/pátio
// interno também é mais largo em X (limitInX 86.6 vs limitInY 48.6).
constexpr float RAIO_TERRENO_X = 175.0f;
constexpr float RAIO_TERRENO_Y = 130.0f;

#endif // TERRENO_CONSTANTES_H