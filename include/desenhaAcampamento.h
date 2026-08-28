#ifndef DESENHA_ACAMPAMENTO_H
#define DESENHA_ACAMPAMENTO_H

#include "campoConstantes.h"
#include "campoTerrenoInterno.h"
#include "campoMuros.h"
#include "campoPredios.h"
#include "campoPortaoPrincipal.h"
#include "campoTerrenoExterno.h"
#include "prediosBunker.h"

inline void desenhaAcampamentoConcentracao() {
    
    //desenhaChaoCampo();
    //desenhaEstradasInternasCampo();    
    desenhaRuasBunker();
    
    // Agora desenha os muros, os pilares de canto e o portão principal tudo de uma vez
    desenhaMurosCampo(); 
    
    // Prédios
    
    desenhaPrediosBunker(); 
       
}

#endif // DESENHA_ACAMPAMENTO_H