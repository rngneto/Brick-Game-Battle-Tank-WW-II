#ifndef WINAMP_JANELA_H
#define WINAMP_JANELA_H

#include <windows.h>
#include <string>
#include <cstdlib>
#include <ctime>
#include "gerenciaAudio.h"

// IDs dos botões e elementos da interface gráfica
#define ID_BTN_PREV 1000
#define ID_BTN_PLAY 1001
#define ID_BTN_STOP 1002
#define ID_BTN_NEXT 1003
#define ID_BTN_SHUF 1004
#define ID_BTN_CLOSE 1005
#define ID_LIST_TRACKS 1006
#define ID_LBL_NOWPLAY 1007
#define HOTKEY_WINAMP 3001

#define TIMER_CHECK_END 2001

// Variáveis de estado global da janela
inline HWND hWinampDlg = NULL;
inline HINSTANCE hInstWinamp = NULL;
inline bool g_modoShuffle = false;
inline bool g_winampVisivel = true;

// Configuração de cores e fontes do estilo clássico Winamp
namespace WinampTheme
{
    inline const COLORREF BG_WINDOW = RGB(18, 18, 22);
    inline const COLORREF BG_LIST = RGB(8, 10, 8);
    inline const COLORREF FG_LIST = RGB(60, 220, 120);
    inline const COLORREF BG_SEL = RGB(30, 90, 55);
    inline const COLORREF FG_SEL = RGB(200, 255, 210);
    inline const COLORREF FG_LABEL = RGB(120, 255, 170);
    inline const COLORREF BTN_CTRL = RGB(50, 60, 70);
    inline const COLORREF BTN_CTRL_HOT = RGB(70, 85, 100);
    inline const COLORREF BTN_SHUF_ON = RGB(30, 140, 180);
    inline const COLORREF BTN_PLAY = RGB(40, 130, 75);
    inline const COLORREF BTN_PLAY_HOT = RGB(55, 170, 100);
    inline const COLORREF BTN_STOP = RGB(120, 45, 45);
    inline const COLORREF BTN_STOP_HOT = RGB(160, 60, 60);
    inline const COLORREF BTN_CLOSE = RGB(45, 45, 52);
    inline const COLORREF BTN_CLOSE_HOT = RGB(65, 65, 74);
    inline const COLORREF BTN_TEXT = RGB(235, 245, 238);
    inline const COLORREF BORDER = RGB(60, 200, 120);

    inline HFONT hFontList = NULL;
    inline HFONT hFontLabel = NULL;
    inline HFONT hFontBtn = NULL;
    inline HBRUSH hBrushWindow = NULL;
    inline HBRUSH hBrushList = NULL;

    inline void CriarRecursos()
    {
        if (!hFontList)
            hFontList = CreateFontA(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                    ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, FIXED_PITCH, "Consolas");

        if (!hFontLabel)
            hFontLabel = CreateFontA(-14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                     ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     CLEARTYPE_QUALITY, VARIABLE_PITCH, "Segoe UI");

        if (!hFontBtn)
            hFontBtn = CreateFontA(-13, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                   ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   CLEARTYPE_QUALITY, VARIABLE_PITCH, "Segoe UI");

        if (!hBrushWindow)
            hBrushWindow = CreateSolidBrush(BG_WINDOW);
        if (!hBrushList)
            hBrushList = CreateSolidBrush(BG_LIST);
    }

    inline void LiberarRecursos()
    {
        if (hFontList)
        {
            DeleteObject(hFontList);
            hFontList = NULL;
        }
        if (hFontLabel)
        {
            DeleteObject(hFontLabel);
            hFontLabel = NULL;
        }
        if (hFontBtn)
        {
            DeleteObject(hFontBtn);
            hFontBtn = NULL;
        }
        if (hBrushWindow)
        {
            DeleteObject(hBrushWindow);
            hBrushWindow = NULL;
        }
        if (hBrushList)
        {
            DeleteObject(hBrushList);
            hBrushList = NULL;
        }
    }
}

// Nomes exibidos na lista (começando da faixa 01 até a 12)
inline const char *const kNomesFaixas[] = {
    "01. Avenged Sevenfold - Blinded in Chains (06:34)",
    "02. Buckethead - Pathless Road (06:33)",
    "03. Charlie Brown Jr. - Lugar Ao Sol (03:22)",
    "04. CPM 22 - Dias Atras (04:08)",
    "05. Dio - Holy Diver (04:00)",
    "06. Elvis Presley - If I Can Dream (03:12)",
    "07. Geraldo Vandre - Pra nao dizer que nao falei das flores (06:01)",
    "08. Metallica - The Day That Never Comes (07:57)",
    "09. Pink Floyd - Comfortably Numb (07:16)",
    "10. Rammstein - Sonne (04:12)",
    "11. Robert Miles - Children (04:03)",
    "12. System Of A Down - Aerials (04:03)",
};

inline const int kNumFaixas = sizeof(kNomesFaixas) / sizeof(kNomesFaixas[0]);

// Desenha os botões personalizados da interface com efeito visual de clique
inline void DesenharBotao(LPDRAWITEMSTRUCT dis, const char *label,
                          COLORREF corBase, COLORREF corHover)
{
    bool pressionado = (dis->itemState & ODS_SELECTED) != 0;
    COLORREF cor = pressionado ? corHover : corBase;

    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;

    HBRUSH hBrush = CreateSolidBrush(cor);
    FillRect(hdc, &rc, hBrush);
    DeleteObject(hBrush);

    HPEN hPen = CreatePen(PS_SOLID, 1, WinampTheme::BORDER);
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, WinampTheme::BTN_TEXT);
    HFONT hOldFont = (HFONT)SelectObject(hdc, WinampTheme::hFontBtn);
    DrawTextA(hdc, label, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, hOldFont);
}

// Procedimento principal que gerencia mensagens e cliques da janela do Winamp
inline LRESULT CALLBACK WinampDlgProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    AudioManager *audioMgr = (AudioManager *)GetWindowLongPtr(hwnd, GWLP_USERDATA);

    switch (message)
    {
    case WM_CREATE:
    {
        CREATESTRUCT *pCreate = (CREATESTRUCT *)lParam;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)pCreate->lpCreateParams);

        WinampTheme::CriarRecursos();
        srand((unsigned int)time(NULL));
        SetTimer(hwnd, TIMER_CHECK_END, 1000, NULL);

        RegisterHotKey(hwnd, HOTKEY_WINAMP, 0, VK_OEM_2);
        break;
    }

    case WM_HOTKEY:
    {
        if (wParam == HOTKEY_WINAMP)
        {
            if (IsWindowVisible(hwnd))
            {
                ShowWindow(hwnd, SW_HIDE);
                g_winampVisivel = false;
            }
            else
            {
                ShowWindow(hwnd, SW_RESTORE);
                SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
                g_winampVisivel = true;
            }
            return 0;
        }
        break;
    }

    case WM_TIMER:
    {
        if (wParam == TIMER_CHECK_END && audioMgr)
        {
            // Apenas verifica se há uma música selecionada/tocando
            if (audioMgr->getCurrentTrack() != static_cast<AudioEvent>(-1))
            {
                // Se a música parou de tocar por ter chegado ao fim
                if (!audioMgr->isMusicPlaying())
                {
                    HWND hList = GetDlgItem(hwnd, ID_LIST_TRACKS);
                    int selIndex = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
                    if (selIndex == LB_ERR)
                        selIndex = 0;

                    int proxIndice = 0;
                    if (g_modoShuffle)
                    {
                        proxIndice = rand() % kNumFaixas;
                    }
                    else
                    {
                        proxIndice = (selIndex + 1) % kNumFaixas;
                    }

                    // Dispara o clique do botão de avançar simulando o evento
                    SendMessage(hList, LB_SETCURSEL, proxIndice, 0);
                    AudioEvent track = static_cast<AudioEvent>(BGM_TRACK1 + proxIndice);
                    audioMgr->playBackgroundMusic(track);

                    HWND hLabel = GetDlgItem(hwnd, ID_LBL_NOWPLAY);
                    if (hLabel)
                    {
                        std::string texto = std::string("Tocando: ") + kNomesFaixas[proxIndice];
                        SetWindowTextA(hLabel, texto.c_str());
                    }
                }
            }
        }
        break;
    }
    case WM_CTLCOLORSTATIC:
    {
        HDC hdcStatic = (HDC)wParam;
        SetTextColor(hdcStatic, WinampTheme::FG_LABEL);
        SetBkColor(hdcStatic, WinampTheme::BG_WINDOW);
        return (LRESULT)WinampTheme::hBrushWindow;
    }

    case WM_ERASEBKGND:
    {
        HDC hdc = (HDC)wParam;
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, WinampTheme::hBrushWindow);
        return 1;
    }

    case WM_MEASUREITEM:
    {
        LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
        if (mis->CtlID == ID_LIST_TRACKS)
            mis->itemHeight = 20;
        return TRUE;
    }

    case WM_DRAWITEM:
    {
        LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;

        if (dis->CtlID == ID_BTN_PREV)
        {
            DesenharBotao(dis, "<", WinampTheme::BTN_CTRL, WinampTheme::BTN_CTRL_HOT);
            return TRUE;
        }
        if (dis->CtlID == ID_BTN_PLAY)
        {
            DesenharBotao(dis, "PLAY", WinampTheme::BTN_PLAY, WinampTheme::BTN_PLAY_HOT);
            return TRUE;
        }
        if (dis->CtlID == ID_BTN_STOP)
        {
            DesenharBotao(dis, "STOP", WinampTheme::BTN_STOP, WinampTheme::BTN_STOP_HOT);
            return TRUE;
        }
        if (dis->CtlID == ID_BTN_NEXT)
        {
            DesenharBotao(dis, ">", WinampTheme::BTN_CTRL, WinampTheme::BTN_CTRL_HOT);
            return TRUE;
        }
        if (dis->CtlID == ID_BTN_SHUF)
        {
            COLORREF corShuf = g_modoShuffle ? WinampTheme::BTN_SHUF_ON : WinampTheme::BTN_CTRL;
            DesenharBotao(dis, "SHUF", corShuf, WinampTheme::BTN_CTRL_HOT);
            return TRUE;
        }
        if (dis->CtlID == ID_BTN_CLOSE)
        {
            DesenharBotao(dis, "X", WinampTheme::BTN_CLOSE, WinampTheme::BTN_CLOSE_HOT);
            return TRUE;
        }

        if (dis->CtlID == ID_LIST_TRACKS && dis->itemID != (UINT)-1)
        {
            bool selecionado = (dis->itemState & ODS_SELECTED) != 0;
            HDC hdc = dis->hDC;
            RECT rc = dis->rcItem;

            HBRUSH hBg = CreateSolidBrush(selecionado ? WinampTheme::BG_SEL : WinampTheme::BG_LIST);
            FillRect(hdc, &rc, hBg);
            DeleteObject(hBg);

            char texto[128] = {0};
            SendMessageA(dis->hwndItem, LB_GETTEXT, dis->itemID, (LPARAM)texto);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, selecionado ? WinampTheme::FG_SEL : WinampTheme::FG_LIST);
            HFONT hOldFont = (HFONT)SelectObject(hdc, WinampTheme::hFontList);

            RECT rcTexto = rc;
            rcTexto.left += 8;
            DrawTextA(hdc, texto, -1, &rcTexto, DT_VCENTER | DT_SINGLELINE | DT_LEFT);

            SelectObject(hdc, hOldFont);
            return TRUE;
        }
        break;
    }

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        int wmEvent = HIWORD(wParam);
        HWND hList = GetDlgItem(hwnd, ID_LIST_TRACKS);
        HWND hLabel = GetDlgItem(hwnd, ID_LBL_NOWPLAY);

        auto tocarIndice = [&](int index)
        {
            if (index < 0)
                index = kNumFaixas - 1;
            if (index >= kNumFaixas)
                index = 0;

            SendMessage(hList, LB_SETCURSEL, index, 0);
            if (audioMgr)
            {
                // Mapeia diretamente do índice 0-9 para BGM_TRACK1 até BGM_TRACK10
                AudioEvent track = static_cast<AudioEvent>(BGM_TRACK1 + index);
                audioMgr->playBackgroundMusic(track);

                if (hLabel)
                {
                    std::string texto = std::string("Tocando: ") + kNomesFaixas[index];
                    SetWindowTextA(hLabel, texto.c_str());
                }
            }
        };

        if (wmId == ID_BTN_PLAY)
        {
            int selIndex = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
            if (selIndex == LB_ERR)
                selIndex = 0;
            tocarIndice(selIndex);
        }
        else if (wmId == ID_BTN_PREV)
        {
            int selIndex = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
            if (g_modoShuffle)
                tocarIndice(rand() % kNumFaixas);
            else
                tocarIndice(selIndex - 1);
        }
        else if (wmId == ID_BTN_NEXT)
        {
            int selIndex = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
            if (g_modoShuffle)
                tocarIndice(rand() % kNumFaixas);
            else
                tocarIndice(selIndex + 1);
        }
        else if (wmId == ID_BTN_SHUF)
        {
            g_modoShuffle = !g_modoShuffle;
            HWND hBtnShuf = GetDlgItem(hwnd, ID_BTN_SHUF);
            if (hBtnShuf)
                InvalidateRect(hBtnShuf, NULL, TRUE);

            if (g_modoShuffle)
            {
                tocarIndice(rand() % kNumFaixas);
            }
        }
        else if (wmId == ID_BTN_STOP && audioMgr)
        {
            audioMgr->stopMusic();
            if (hLabel)
                SetWindowTextA(hLabel, "Parado");
        }
        else if (wmId == ID_BTN_CLOSE)
        {
            ShowWindow(hwnd, SW_HIDE);
            g_winampVisivel = false;
        }

        if (wmId == ID_LIST_TRACKS && wmEvent == LBN_DBLCLK)
        {
            int selIndex = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
            tocarIndice(selIndex);
        }
        break;
    }

    case WM_CLOSE:
        ShowWindow(hwnd, SW_HIDE);
        g_winampVisivel = false;
        return 0;

    case WM_DESTROY:
        UnregisterHotKey(hwnd, HOTKEY_WINAMP);
        KillTimer(hwnd, TIMER_CHECK_END);
        WinampTheme::LiberarRecursos();
        break;

    default:
        return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

inline void AlternarVisibilidadeWinamp()
{
    if (!hWinampDlg)
        return;

    if (IsWindowVisible(hWinampDlg))
    {
        ShowWindow(hWinampDlg, SW_HIDE);
        g_winampVisivel = false;
    }
    else
    {
        ShowWindow(hWinampDlg, SW_RESTORE);
        SetWindowPos(hWinampDlg, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        g_winampVisivel = true;
    }
}

// Cria e inicializa todos os controles visuais da janela do Winamp com largura de 512 pixels reais
inline HWND criarJanelaWinamp(HINSTANCE hInstance, AudioManager *audioMgr)
{
    hInstWinamp = hInstance;
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WinampDlgProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    wc.lpszClassName = "WinampPlayerClass";

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        "WinampPlayerClass",
        "WINAMP - FEB Sound Control",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_SIZEBOX,
        100, 100, 512, 290,
        NULL, NULL, hInstance, audioMgr);

    if (!hwnd)
        return NULL;

    WinampTheme::CriarRecursos();

    HWND hLabel = CreateWindowExA(0, "STATIC", "Selecione uma faixa",
                                  WS_CHILD | WS_VISIBLE,
                                  12, 12, 472, 22,
                                  hwnd, (HMENU)ID_LBL_NOWPLAY, hInstance, NULL);
    SendMessageA(hLabel, WM_SETFONT, (WPARAM)WinampTheme::hFontLabel, TRUE);

    HWND hList = CreateWindowExA(WS_EX_CLIENTEDGE, "LISTBOX", "",
                                 WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS,
                                 12, 40, 472, 150,
                                 hwnd, (HMENU)ID_LIST_TRACKS, hInstance, NULL);

    for (int i = 0; i < kNumFaixas; ++i)
        SendMessageA(hList, LB_ADDSTRING, 0, (LPARAM)kNomesFaixas[i]);

    SendMessageA(hList, LB_SETCURSEL, 0, 0);

    CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 12, 202, 55, 36, hwnd, (HMENU)ID_BTN_PREV, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 75, 202, 95, 36, hwnd, (HMENU)ID_BTN_PLAY, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 178, 202, 95, 36, hwnd, (HMENU)ID_BTN_STOP, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 281, 202, 55, 36, hwnd, (HMENU)ID_BTN_NEXT, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 344, 202, 65, 36, hwnd, (HMENU)ID_BTN_SHUF, hInstance, NULL);
    CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 417, 202, 67, 36, hwnd, (HMENU)ID_BTN_CLOSE, hInstance, NULL);

    hWinampDlg = hwnd;
    g_winampVisivel = true;
    return hwnd;
}

#endif // WINAMP_JANELA_H