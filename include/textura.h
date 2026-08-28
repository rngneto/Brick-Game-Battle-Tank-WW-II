#ifndef TEXTURA_H
#define TEXTURA_H

#include "todasTexturas.h"

// Quantidade total de texturas do jogo 3D (37 no total)
#define QUANT_TEX_TOTAL 37

unsigned int id_texturas[QUANT_TEX_TOTAL];

// Inicialização unificada de todas as texturas 3D do jogo
void initTextures()
{
    glGenTextures(QUANT_TEX_TOTAL, id_texturas);

    // IDs 0 a 3: Gramas e Paving
    glBindTexture(GL_TEXTURE_2D, id_texturas[0]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_grama1, TEXTURE_grama1, 0, GL_RGB, GL_UNSIGNED_BYTE, grama1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[1]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_grama2, TEXTURE_grama2, 0, GL_RGB, GL_UNSIGNED_BYTE, grama2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[2]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_grama3, TEXTURE_grama3, 0, GL_RGB, GL_UNSIGNED_BYTE, grama3_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[3]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_paving, TEXTURE_paving, 0, GL_RGB, GL_UNSIGNED_BYTE, paving_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 4 a 7: Cimentos (1 a 4)
    glBindTexture(GL_TEXTURE_2D, id_texturas[4]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_cimento1, TEXTURE_cimento1, 0, GL_RGB, GL_UNSIGNED_BYTE, cimento1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[5]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_cimento2, TEXTURE_cimento2, 0, GL_RGB, GL_UNSIGNED_BYTE, cimento2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[6]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_cimento3, TEXTURE_cimento3, 0, GL_RGB, GL_UNSIGNED_BYTE, cimento3_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[7]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_cimento4, TEXTURE_cimento4, 0, GL_RGB, GL_UNSIGNED_BYTE, cimento4_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 8 a 11: Lamas (1 a 4)
    glBindTexture(GL_TEXTURE_2D, id_texturas[8]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_lama1, TEXTURE_lama1, 0, GL_RGB, GL_UNSIGNED_BYTE, lama1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[9]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_lama2, TEXTURE_lama2, 0, GL_RGB, GL_UNSIGNED_BYTE, lama2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[10]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_lama3, TEXTURE_lama3, 0, GL_RGB, GL_UNSIGNED_BYTE, lama3_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[11]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_lama4, TEXTURE_lama4, 0, GL_RGB, GL_UNSIGNED_BYTE, lama4_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // ID 12: Madeira1
    glBindTexture(GL_TEXTURE_2D, id_texturas[12]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_madeira1, TEXTURE_madeira1, 0, GL_RGB, GL_UNSIGNED_BYTE, madeira1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 13 a 16: Militares (1 a 4)
    glBindTexture(GL_TEXTURE_2D, id_texturas[13]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_militar1, TEXTURE_militar1, 0, GL_RGB, GL_UNSIGNED_BYTE, militar1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[14]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_militar2, TEXTURE_militar2, 0, GL_RGB, GL_UNSIGNED_BYTE, militar2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[15]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_militar3, TEXTURE_militar3, 0, GL_RGB, GL_UNSIGNED_BYTE, militar3_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[16]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_militar4, TEXTURE_militar4, 0, GL_RGB, GL_UNSIGNED_BYTE, militar4_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 17 a 20: Telhados (1 a 4)
    glBindTexture(GL_TEXTURE_2D, id_texturas[17]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_telhado1, TEXTURE_telhado1, 0, GL_RGB, GL_UNSIGNED_BYTE, telhado1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[18]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_telhado2, TEXTURE_telhado2, 0, GL_RGB, GL_UNSIGNED_BYTE, telhado2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[19]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_telhado3, TEXTURE_telhado3, 0, GL_RGB, GL_UNSIGNED_BYTE, telhado3_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[20]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_telhado4, TEXTURE_telhado4, 0, GL_RGB, GL_UNSIGNED_BYTE, telhado4_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 21 a 28: Tijolos (1 a 8)
    glBindTexture(GL_TEXTURE_2D, id_texturas[21]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos1, TEXTURE_tijolos1, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[22]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos2, TEXTURE_tijolos2, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[23]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos3, TEXTURE_tijolos3, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos3_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[24]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos4, TEXTURE_tijolos4, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos4_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[25]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos5, TEXTURE_tijolos5, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos5_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[26]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos6, TEXTURE_tijolos6, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos6_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[27]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos7, TEXTURE_tijolos7, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos7_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[28]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_tijolos8, TEXTURE_tijolos8, 0, GL_RGB, GL_UNSIGNED_BYTE, tijolos8_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 29 e 30: Vidros (1 a 2)
    glBindTexture(GL_TEXTURE_2D, id_texturas[29]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_vidro1, TEXTURE_vidro1, 0, GL_RGB, GL_UNSIGNED_BYTE, vidro1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[30]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_vidro2, TEXTURE_vidro2, 0, GL_RGB, GL_UNSIGNED_BYTE, vidro2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // ID 31: Grunge
    glBindTexture(GL_TEXTURE_2D, id_texturas[31]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_grunge, TEXTURE_grunge, 0, GL_RGB, GL_UNSIGNED_BYTE, grunge_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 32 e 33: Concretos (1 a 2)
    glBindTexture(GL_TEXTURE_2D, id_texturas[32]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_concreto1, TEXTURE_concreto1, 0, GL_RGB, GL_UNSIGNED_BYTE, concreto1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[33]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_concreto2, TEXTURE_concreto2, 0, GL_RGB, GL_UNSIGNED_BYTE, concreto2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // IDs 34 e 35: Metais (1 a 2)
    glBindTexture(GL_TEXTURE_2D, id_texturas[34]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_metal1, TEXTURE_metal1, 0, GL_RGB, GL_UNSIGNED_BYTE, metal1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, id_texturas[35]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_metal2, TEXTURE_metal2, 0, GL_RGB, GL_UNSIGNED_BYTE, metal2_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // ID 36: Nuvem1 (Movida para o índice final)
    glBindTexture(GL_TEXTURE_2D, id_texturas[36]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_nuvem1, TEXTURE_nuvem1, 0, GL_RGB, GL_UNSIGNED_BYTE, nuvem1_data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glEnable(GL_TEXTURE_2D);
}

#endif // TEXTURA_H