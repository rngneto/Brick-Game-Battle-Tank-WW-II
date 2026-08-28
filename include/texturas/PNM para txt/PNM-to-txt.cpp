/*

:F

cd "Texturas"

g++ -std=c++17 PNM-to-txt.cpp -o pnm_to_txt.exe

./pnm_to_txt.exe

*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <string>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

struct Pixel
{
    int r, g, b;
};

std::vector<Pixel> readPNM(const std::string& filename, int& width, int& height)
{
    std::ifstream file(filename.c_str());  
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::string line;
    std::getline(file, line); 
    if (line != "P3")
    {
        throw std::runtime_error("Unsupported PNM format or corrupted file (Apenas P3 ASCII): " + filename);
    }

    // Pula comentários
    while (std::getline(file, line))
    {
        if (!line.empty() && line[0] != '#')
        {
            break;
        }
    }

    // Leitura de dimensões
    std::istringstream iss(line);
    if (!(iss >> width >> height))
    {
        std::getline(file, line);
        std::istringstream iss2(line);
        iss2 >> width >> height;
    }

    int max_val;
    file >> max_val;

    // Leitura de valores dos pixels
    std::vector<Pixel> image(width * height);
    for (int i = 0; i < width * height; ++i)
    {
        if (!(file >> image[i].r >> image[i].g >> image[i].b))
        {
            break;
        }
    }

    file.close();
    return image;
}

std::string maiuscula(const std::string& str) {
    if (str.empty()) return str;
    std::string s = str;
    for (auto& c : s) c = toupper(c);
    return s;
}

void gerarCabecalhoH(const std::vector<Pixel>& image, int width, int height, const std::string& nomeBase)
{
    std::string nomeLimpo = nomeBase;
    size_t pos = nomeLimpo.find("_novo");
    if (pos != std::string::npos) {
        nomeLimpo.erase(pos);
    }

    // Padrão solicitado: militar1.h -> MILITAR1_H, TEXTURE_militar1, militar1_data
    std::string nomeMacro = maiuscula(nomeLimpo) + "_H";
    std::string nomeConstanteTex = "TEXTURE_" + nomeLimpo;
    std::string nomeVetorData = nomeLimpo + "_data";
    std::string outputH = nomeLimpo + ".h";

    std::ofstream outFile(outputH.c_str());
    if (!outFile.is_open())
    {
        throw std::runtime_error("Could not open output header file: " + outputH);
    }

    outFile << "#ifndef " << nomeMacro << "\n";
    outFile << "#define " << nomeMacro << "\n\n";
    outFile << "#define " << nomeConstanteTex << " " << width << "\n\n";
    outFile << "const unsigned char " << nomeVetorData << "[" << nomeConstanteTex << " * " << nomeConstanteTex << " * 3] = {\n\t";

    for (size_t i = 0; i < image.size(); ++i)
    {
        if (i > 0)
        {
            outFile << ",";
            if (i % 30 == 0) outFile << "\n\t";
        }
        outFile << image[i].r << "," << image[i].g << "," << image[i].b;
    }

    outFile << "\n};\n\n";
    outFile << "#endif\n";

    outFile.close();
    std::cout << "-> Gerado com sucesso: " << outputH << " (" << width << "x" << height << ")" << std::endl;
}

int main()
{
    try
    {
        // Pega o caminho onde o executável/pasta de trabalho está rodando
        fs::path pastaAtual = fs::current_path();
        std::cout << "Buscando arquivos .pnm em: " << pastaAtual << std::endl;

        int convertidos = 0;
        for (const auto& entry : fs::directory_iterator(pastaAtual))
        {
            if (entry.is_regular_file())
            {
                std::string ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                if (ext == ".pnm")
                {
                    std::string inputFilename = entry.path().string();
                    std::string nomeBase = entry.path().stem().string();

                    std::cout << "Processando: " << entry.path().filename().string() << "... ";
                    
                    int width, height;
                    std::vector<Pixel> image = readPNM(inputFilename, width, height);
                    gerarCabecalhoH(image, width, height, nomeBase);
                    
                    convertidos++;
                }
            }
        }

        if (convertidos == 0) {
            std::cout << "Nenhum arquivo .pnm encontrado nesta pasta!" << std::endl;
        } else {
            std::cout << "\nAutomacao concluida! " << convertidos << " arquivo(s) convertido(s) para .h com sucesso." << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erro: " << e.what() << std::endl;
    }

    return 0;
}