#ifndef AUDIO_H
#define AUDIO_H

#include <windows.h>
#include <mmsystem.h>
#include <map>
#include <string>
#include <fstream>
#include <iostream>

// Função simples para checar se o arquivo de áudio existe no disco
bool arquivoExiste(const std::string &caminho)
{
    std::ifstream arquivo(caminho.c_str());
    return arquivo.good();
}

enum AudioEvent
{
    // Efeitos Sonoros (SFX) - Índices de 0 a 10
    TRACK0,
    TRACK1,
    TRACK2,
    TRACK3,
    TRACK4,
    TRACK5,
    TRACK6,
    TRACK7,
    TRACK8,
    TRACK9,
    TRACK10,
    TRACK11,

    // Músicas do Winamp
    BGM_TRACK1,
    BGM_TRACK2,
    BGM_TRACK3,
    BGM_TRACK4,
    BGM_TRACK5,
    BGM_TRACK6,
    BGM_TRACK7,
    BGM_TRACK8,
    BGM_TRACK9,
    BGM_TRACK10,
    BGM_TRACK11,
    BGM_TRACK12
};

// Gerenciador principal de áudio (Suporte a MP3 e separação de pastas)
class AudioManager
{
public:
    AudioManager() : currentTrack(static_cast<AudioEvent>(-1)) {}

    // Retorna qual faixa de música está tocando agora
    AudioEvent getCurrentTrack() const
    {
        return currentTrack;
    }

    // Toca um efeito sonoro pontual (SFX)
    void playAudio(AudioEvent event)
    {
        std::string caminhoArquivo = trackFiles[event];

        if (!arquivoExiste(caminhoArquivo))
        {
            std::cerr << "Erro: Arquivo de audio nao encontrado: " << caminhoArquivo << std::endl;
            return;
        }

        char error[256] = {0};
        std::string alias = "sfx_" + std::to_string(event);

        std::string stopCmd = "close " + alias;
        mciSendStringA(stopCmd.c_str(), NULL, 0, NULL);

        std::string command = "open \"" + caminhoArquivo + "\" type mpegvideo alias " + alias;
        if (mciSendStringA(command.c_str(), error, sizeof(error), NULL) == 0)
        {
            std::string playCmd = "play " + alias;
            mciSendStringA(playCmd.c_str(), NULL, 0, NULL);
        }
        else
        {
            std::cerr << "Erro ao abrir audio: " << error << std::endl;
        }
    }

    // Toca uma música de fundo (BGM) no player
    void playBackgroundMusic(AudioEvent event)
    {
        if (currentTrack != event)
        {
            stopMusic();

            std::string caminhoArquivo = trackFiles[event];
            if (!arquivoExiste(caminhoArquivo))
            {
                std::cerr << "Erro: Arquivo de musica nao encontrado: " << caminhoArquivo << std::endl;
                return;
            }

            char error[256] = {0};
            std::string command = "open \"" + caminhoArquivo + "\" type mpegvideo alias bgm_track";
            if (mciSendStringA(command.c_str(), error, sizeof(error), NULL) == 0)
            {
                mciSendStringA("play bgm_track from 0", NULL, 0, NULL);
                currentTrack = event;
            }
            else
            {
                std::cerr << "Erro ao abrir musica de fundo: " << error << std::endl;
            }
        }
    }

    // Para e fecha a música de fundo atual
    void stopMusic()
    {
        if (currentTrack != static_cast<AudioEvent>(-1))
        {
            mciSendStringA("stop bgm_track", NULL, 0, NULL);
            mciSendStringA("close bgm_track", NULL, 0, NULL);
            currentTrack = static_cast<AudioEvent>(-1);
        }
    }

    // Para um efeito sonoro específico
    void stopAudio(AudioEvent event)
    {
        std::string alias = "sfx_" + std::to_string(event);
        std::string command = "stop " + alias;
        mciSendStringA(command.c_str(), NULL, 0, NULL);
        command = "close " + alias;
        mciSendStringA(command.c_str(), NULL, 0, NULL);
    }

    // Para todos os sons e músicas de uma vez
    void stopAllAudio()
    {
        stopMusic();
        for (int i = TRACK0; i <= TRACK10; ++i)
        {
            stopAudio(static_cast<AudioEvent>(i));
        }
    }

    // Verifica se a música de fundo ainda está tocando
    bool isMusicPlaying()
    {
        if (currentTrack == static_cast<AudioEvent>(-1))
            return false;

        char status[128] = {0};
        // Pergunta ao MCI o status atual do alias bgm_track
        if (mciSendStringA("status bgm_track mode", status, sizeof(status), NULL) == 0)
        {
            std::string mode(status);
            return (mode == "playing");
        }
        return false;
    }

    void initialize()
    {
        // ====================================================================
        // 1. EFEITOS SONOROS (SFX)
        // ====================================================================
        trackFiles[TRACK0] = "assets/sfx/track0.mp3";   // Barulho de golpe Seriado Chaves
        trackFiles[TRACK1] = "assets/sfx/track1.mp3";   // "Queima, quengaral!" - Erlineide (João Inácio Show)
        trackFiles[TRACK2] = "assets/sfx/track2.mp3";   // "Oh, no!" - Carl Johnson (GTA: San Andreas)
        trackFiles[TRACK3] = "assets/sfx/track3.mp3";   // "AAaahhh!" - Carl Johnson (GTA: San Andreas)
        trackFiles[TRACK4] = "assets/sfx/track4.mp3";   // "Nooo!" - Carl Johnson (GTA: San Andreas)
        trackFiles[TRACK5] = "assets/sfx/track5.mp3";   // "Grande Explosao" - Dragon Ball Z
        trackFiles[TRACK6] = "assets/sfx/track6.mp3";   // "Pequena Explosao" - Dragon Ball Z / One Piece
        trackFiles[TRACK7] = "assets/sfx/track7.mp3";   // "SHIKANOKO NOKONOKO KOSHITANTAN!!!"
        trackFiles[TRACK8] = "assets/sfx/track8.mp3";   // "AAaahhh!" - CJ / Chaves / May I, Stand Unshaken (RDR II)
        trackFiles[TRACK9] = "assets/sfx/track9.mp3";   // Brick Game - Disparo
        trackFiles[TRACK10] = "assets/sfx/track10.mp3"; // Tema da Vitoria - Ayrton Senna (versao de 1 minuto)
        trackFiles[TRACK11] = "assets/sfx/track11.mp3"; // Hyoga's Themes - Sad Brothers CDZ

        // ====================================================================
        // 2. MÚSICAS DO WINAMP (BGM)
        // ====================================================================
        trackFiles[BGM_TRACK1] = "assets/music/Avenged Sevenfold - Blinded in Chains.mp3";
        trackFiles[BGM_TRACK2] = "assets/music/Buckethead - Pathless Road.mp3";
        trackFiles[BGM_TRACK3] = "assets/music/Charlie Brown Jr. - Lugar Ao Sol.mp3";
        trackFiles[BGM_TRACK4] = "assets/music/CPM 22 - Dias Atras.mp3";
        trackFiles[BGM_TRACK5] = "assets/music/Dio - Holy Diver.mp3";
        trackFiles[BGM_TRACK6] = "assets/music/Elvis Presley - If I Can Dream.mp3";
        trackFiles[BGM_TRACK7] = "assets/music/Geraldo Vandre - Pra nao dizer que nao falei das flores.mp3";
        trackFiles[BGM_TRACK8] = "assets/music/Metallica - The Day That Never Comes.mp3";
        trackFiles[BGM_TRACK9] = "assets/music/Pink Floyd - Comfortably Numb (at Live 8).mp3";
        trackFiles[BGM_TRACK10] = "assets/music/Rammstein - Sonne.mp3";
        trackFiles[BGM_TRACK11] = "assets/music/Robert Miles - Children.mp3";
        trackFiles[BGM_TRACK12] = "assets/music/System Of A Down - Aerials.mp3";
    }

    void playWithDelay(AudioManager &audioManager, AudioEvent track1, AudioEvent track2, unsigned int delayMilliseconds)
    {
        audioManager.playAudio(track1);
        Sleep(delayMilliseconds);
        audioManager.playAudio(track2);
    }

private:
    std::map<AudioEvent, std::string> trackFiles;
    AudioEvent currentTrack;
};

#endif // AUDIO_H