#ifndef GERENCIADOR_SAVE_H
#define GERENCIADOR_SAVE_H

#include <iostream>
#include <fstream>
#include <string>

// Estrutura que guarda os dados de progresso do jogador
struct DadosSave {
    int faseAtual = 1;      // Fase em que o jogador está (1 ou 2)
    bool fase1Concluida = false;
    bool jogoZerado = false;
};

// Caminho do arquivo de save
const std::string CAMINHO_SAVE = "assets/player.save";

// Carrega o save do arquivo de texto (se não existir, cria um padrão)
inline DadosSave carregarProgresso() {
    DadosSave save;
    std::ifstream arquivo(CAMINHO_SAVE);

    if (!arquivo.is_open()) {
        // Se o arquivo não existe, cria um arquivo padrão (Fase 1 iniciada)
        std::ofstream novoArquivo(CAMINHO_SAVE);
        if (novoArquivo.is_open()) {
            novoArquivo << "faseAtual=1\n";
            novoArquivo << "fase1Concluida=0\n";
            novoArquivo << "jogoZerado=0\n";
            novoArquivo.close();
        }
        return save; // Retorna o padrão (fase 1)
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        size_t pos = linha.find('=');
        if (pos != std::string::npos) {
            std::string chave = linha.substr(0, pos);
            int valor = std::stoi(linha.substr(pos + 1));

            if (chave == "faseAtual") save.faseAtual = valor;
            else if (chave == "fase1Concluida") save.fase1Concluida = (valor == 1);
            else if (chave == "jogoZerado") save.jogoZerado = (valor == 1);
        }
    }
    arquivo.close();
    return save;
}

// Salva o progresso atualizado no arquivo de texto
inline void salvarProgresso(const DadosSave& save) {
    std::ofstream arquivo(CAMINHO_SAVE);
    if (arquivo.is_open()) {
        arquivo << "faseAtual=" << save.faseAtual << "\n";
        arquivo << "fase1Concluida=" << (save.fase1Concluida ? 1 : 0) << "\n";
        arquivo << "jogoZerado=" << (save.jogoZerado ? 1 : 0) << "\n";
        arquivo.close();
    } else {
        std::cout << "Erro ao salvar o progresso em: " << CAMINHO_SAVE << std::endl;
    }
}

// Reseta o progresso para o estado inicial (Zera tudo e volta pra Fase 1)
inline void resetarProgressoTotal() {
    DadosSave savePadrao;
    savePadrao.faseAtual = 1;
    savePadrao.fase1Concluida = false;
    savePadrao.jogoZerado = false;
    salvarProgresso(savePadrao);
    std::cout << "[SAVE] Progresso resetado com sucesso! Jogo do zero." << std::endl;
}

#endif // GERENCIADOR_SAVE_H