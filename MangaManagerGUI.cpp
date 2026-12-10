#ifdef _WIN32
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <gdiplus.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <sstream>
#include "Bibliotheque.h"

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "comctl32.lib")

using namespace Gdiplus;
using namespace std;

// IDs des controles graphiques
#define IDC_SEARCH_EDIT   101
#define IDC_MANGA_LIST    102
#define IDC_BTN_ADD       103
#define IDC_BTN_EDIT      104
#define IDC_BTN_DELETE    105

Bibliotheque g_biblio;
vector<Manga> g_affiches;
int g_selectedIndex = 0;

HBRUSH g_brBgDark = CreateSolidBrush(RGB(22, 25, 34));
HBRUSH g_brPanel  = CreateSolidBrush(RGB(32, 36, 48));
HBRUSH g_brBlue   = CreateSolidBrush(RGB(45, 118, 232));
HBRUSH g_brRed    = CreateSolidBrush(RGB(214, 58, 73));
HFONT  g_fontTitle, g_fontSub, g_fontText, g_fontBtn;

wstring toWide(const string& s) {
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    wstring ws(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &ws[0], len);
    ws.pop_back();
    return ws;
}

void rafraichirListe(HWND hList, const string& filtre = "") {
    SendMessage(hList, LB_RESETCONTENT, 0, 0);
    const auto& touteListe = g_biblio.getListe();
    g_affiches.clear();

    for (const auto& m : touteListe) {
        if (filtre.empty() || m.getTitre().find(filtre) != string::npos) {
            g_affiches.push_back(m);
            wstring item = toWide(m.getTitre());
            SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)item.c_str());
        }
    }

    if (!g_affiches.empty()) {
        g_selectedIndex = 0;
        SendMessage(hList, LB_SETCURSEL, 0, 0);
    } else {
        g_selectedIndex = -1;
        SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)L"(Aucun manga charge)");
    }
}

void dessinerInterface(HWND hwnd, HDC hdc) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    FillRect(hdc, &rc, g_brBgDark);

    // Panneau droit (Carte detaillee)
    RECT rcCard = {270, 55, rc.right - 20, rc.bottom - 20};
    FillRect(hdc, &rcCard, g_brPanel);

    if (g_selectedIndex < 0 || g_selectedIndex >= (int)g_affiches.size()) return;
    const Manga& m = g_affiches[g_selectedIndex];

    // Affichage de la couverture (Image GDI+)
    Graphics graphics(hdc);
    wstring imgPath = toWide(m.getMedia().cover);
    Image img(imgPath.c_str());
    if (img.GetLastStatus() == Ok) {
        graphics.DrawImage(&img, 290, 75, 190, 265);
    } else {
        RECT rcNoImg = {290, 75, 480, 340};
        FillRect(hdc, &rcNoImg, g_brBgDark);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(150, 160, 180));
        DrawText(hdc, L"Aucune couverture", -1, &rcNoImg, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    // Informations textuelles a droite de l'image
    SetBkMode(hdc, TRANSPARENT);
    SelectObject(hdc, g_fontTitle);
    SetTextColor(hdc, RGB(255, 255, 255));
    wstring titre = toWide(m.getTitre());
    TextOut(hdc, 505, 80, titre.c_str(), (int)titre.length());

    SelectObject(hdc, g_fontText);
    SetTextColor(hdc, RGB(180, 195, 220));
    string genresStr = "Genres : ";
    for (size_t i = 0; i < m.getGenres().size(); i++)
        genresStr += m.getGenres()[i] + (i + 1 < m.getGenres().size() ? ", " : "");
    wstring wGenres = toWide(genresStr.empty() ? "Genres : Non renseignes" : genresStr);
    TextOut(hdc, 505, 125, wGenres.c_str(), (int)wGenres.length());

    wstringstream wss;
    wss << L"Score : " << m.getScore() << L" / 10   |   Chapitres : "
        << (m.getChapitres() == 0 ? L"Inconnu" : to_wstring(m.getChapitres()));
    wstring wStats = wss.str();
    TextOut(hdc, 505, 155, wStats.c_str(), (int)wStats.length());

    wstring wStatut = L"Statut : " + toWide(m.getStatut());
    TextOut(hdc, 505, 185, wStatut.c_str(), (int)wStatut.length());

    // Section Informations supplementaires en bas
    SelectObject(hdc, g_fontSub);
    SetTextColor(hdc, RGB(230, 235, 245));
    TextOut(hdc, 290, 365, L"Informations supplementaires", 28);

    SelectObject(hdc, g_fontText);
    SetTextColor(hdc, RGB(165, 175, 195));
    wstring wPersos = L"Personnages enregistres : " + to_wstring(m.getPersonnages().size());
    TextOut(hdc, 290, 395, wPersos.c_str(), (int)wPersos.length());
}
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static HWND hSearch, hList, hBtnAdd, hBtnEdit, hBtnDel;

    switch (msg) {
        case WM_CREATE: {
            g_fontTitle = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
            g_fontSub   = CreateFont(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
            g_fontText  = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
            g_fontBtn   = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");

            hSearch = CreateWindow(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                                   20, 18, 230, 28, hwnd, (HMENU)IDC_SEARCH_EDIT, nullptr, nullptr);
            SendMessage(hSearch, WM_SETFONT, (WPARAM)g_fontText, TRUE);

            hList = CreateWindow(L"LISTBOX", nullptr, WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL,
                                 20, 55, 230, 330, hwnd, (HMENU)IDC_MANGA_LIST, nullptr, nullptr);
            SendMessage(hList, WM_SETFONT, (WPARAM)g_fontText, TRUE);

            hBtnAdd = CreateWindow(L"BUTTON", L"+ Ajouter un manga", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                   20, 400, 230, 38, hwnd, (HMENU)IDC_BTN_ADD, nullptr, nullptr);

            hBtnEdit = CreateWindow(L"BUTTON", L"Modifier", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                    505, 255, 130, 38, hwnd, (HMENU)IDC_BTN_EDIT, nullptr, nullptr);

            hBtnDel = CreateWindow(L"BUTTON", L"Supprimer", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                   650, 255, 130, 38, hwnd, (HMENU)IDC_BTN_DELETE, nullptr, nullptr);

            g_biblio.chargerJSON("mangas.json");
            rafraichirListe(hList);
            InvalidateRect(hwnd, nullptr, TRUE);
            break;
        }
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lp;
            HBRUSH br = (dis->CtlID == IDC_BTN_DELETE) ? g_brRed : g_brBlue;
            FillRect(dis->hDC, &dis->rcItem, br);
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, RGB(255, 255, 255));
            SelectObject(dis->hDC, g_fontBtn);
            wchar_t txt[64];
            GetWindowText(dis->hwndItem, txt, 64);
            DrawText(dis->hDC, txt, -1, &dis->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            return TRUE;
        }
        case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLOREDIT: {
            HDC hdcCtrl = (HDC)wp;
            SetTextColor(hdcCtrl, RGB(240, 245, 255));
            SetBkColor(hdcCtrl, RGB(32, 36, 48));
            return (LRESULT)g_brPanel;
        }
        case WM_COMMAND: {
            if (LOWORD(wp) == IDC_MANGA_LIST && HIWORD(wp) == LBN_SELCHANGE) {
                g_selectedIndex = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
                InvalidateRect(hwnd, nullptr, TRUE);
            } else if (LOWORD(wp) == IDC_SEARCH_EDIT && HIWORD(wp) == EN_CHANGE) {
                wchar_t buf[128];
                GetWindowText(hSearch, buf, 128);
                wstring ws(buf);
                string s(ws.begin(), ws.end());
                rafraichirListe(hList, s);
                InvalidateRect(hwnd, nullptr, TRUE);
            } else if (LOWORD(wp) == IDC_BTN_ADD) {
                int newId = (int)g_biblio.getListe().size() + 100;
                g_biblio.ajouterManga(Manga(newId, "Nouveau Manga", 12, 8.5, "", {}, "Auteur", "2026", "En cours"));
                g_biblio.sauvegarderJSONSecurise("mangas.json");
                rafraichirListe(hList);
                InvalidateRect(hwnd, nullptr, TRUE);
            } else if (LOWORD(wp) == IDC_BTN_EDIT && g_selectedIndex >= 0) {
                int id = g_affiches[g_selectedIndex].getId();
                g_biblio.modifierManga(id, "", -1, 9.8, "Termine");
                g_biblio.sauvegarderJSONSecurise("mangas.json");
                rafraichirListe(hList);
                InvalidateRect(hwnd, nullptr, TRUE);
            } else if (LOWORD(wp) == IDC_BTN_DELETE && g_selectedIndex >= 0) {
                int id = g_affiches[g_selectedIndex].getId();
                if (MessageBox(hwnd, L"Supprimer ce manga ?", L"Confirmation", MB_YESNO | MB_ICONWARNING) == IDYES) {
                    g_biblio.supprimerMangaAvecConfirmation(id, true);
                    g_biblio.sauvegarderJSONSecurise("mangas.json");
                    rafraichirListe(hList);
                    InvalidateRect(hwnd, nullptr, TRUE);
                }
            }
            break;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            dessinerInterface(hwnd, hdc);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}



int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);

    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"MangaManagerGUIClass";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
        L"MangaManagerGUIClass",
        L"Manga Manager - Interface Graphique",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 840, 500,
        nullptr, nullptr, hInst, nullptr
    );
    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    GdiplusShutdown(gdiplusToken);
    return 0;
}
#endif