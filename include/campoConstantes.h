#ifndef CAMPO_CONSTANTES_H
#define CAMPO_CONSTANTES_H

// ============================================================================
// DIMENSÕES GERAIS DO CAMPO (Restauradas para o limite real do mapa)
// ============================================================================
constexpr float CAMPO_MEIA_LARGURA_X      = 100.0f; // Limite da lama e colisão X
constexpr float CAMPO_MEIA_PROFUNDIDADE_Y = 60.0f; // Limite da lama e colisão Y
constexpr float CAMPO_ESPESSURA_MURO      = 2.0f;  
constexpr float CAMPO_ALTURA_MURO         = 6.0f;  

// Rua central e Portão
constexpr float CAMPO_MEIA_LARGURA_RUA_CENTRAL = 14.0f; // Mantém a largura do portão antigo
// O portão fica embutido exatamente no meio da espessura do muro superior
constexpr float CAMPO_Y_PORTAO_PRINCIPAL       = CAMPO_MEIA_PROFUNDIDADE_Y + (CAMPO_ESPESSURA_MURO * 0.5f);

// Estradas internas em formato de "H"
constexpr float CAMPO_Y_ESTRADA_SUPERIOR = 25.0f;
constexpr float CAMPO_Y_ESTRADA_INFERIOR = -25.0f;
constexpr float CAMPO_ESPESSURA_ESTRADA  = 3.0f;

// Prédios (barracões genéricos)
constexpr float CAMPO_PREDIO_LARGURA      = 10.0f;
constexpr float CAMPO_PREDIO_PROFUNDIDADE = 5.0f;
constexpr float CAMPO_PREDIO_ALTURA       = 3.2f;

#endif // CAMPO_CONSTANTES_H