#ifndef TERRENO_NEVOA_H
#define TERRENO_NEVOA_H

#include "dependencias.h"

// Garante acesso à variável global da câmera
extern int cameraMode; 

inline void configuraNevoaCarmesim() {
    GLfloat corNevoa[4];
    
    // Sincroniza a cor da névoa estritamente com a cor do glClearColor da câmera atual
    if (cameraMode == 1 || cameraMode == 2 || cameraMode == 4 || cameraMode == 5) {
        corNevoa[0] = 0.01f; corNevoa[1] = 0.01f; corNevoa[2] = 0.01f; corNevoa[3] = 1.0f; // Preto
    } else {
        corNevoa[0] = 0.12f; corNevoa[1] = 0.01f; corNevoa[2] = 0.01f; corNevoa[3] = 1.0f; // Carmesim
    }
    
    glFogfv(GL_FOG_COLOR, corNevoa);

    // GL_LINEAR: o segredo contra o "pop-in"
    glFogi(GL_FOG_MODE, GL_LINEAR);
    
    // Começa a escurecer o muro a 60 metros de distância
    glFogf(GL_FOG_START, 60.0f); 
    
    // Engole o muro por completo aos 180 metros de distância
    glFogf(GL_FOG_END, 180.0f);  
    
    glHint(GL_FOG_HINT, GL_NICEST);
}

inline void ativaNevoaCarmesim() {
    configuraNevoaCarmesim();
    glEnable(GL_FOG);
}

inline void desativaNevoaCarmesim() {
    glDisable(GL_FOG);
}

#endif // TERRENO_NEVOA_H