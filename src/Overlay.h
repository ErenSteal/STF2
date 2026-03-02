#pragma once
#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <dwmapi.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dwmapi.lib")

class SimpleOverlay {
public:
    HWND hwnd;
    HWND gameWindow;
    HDC hdc;
    int width, height;
    bool initialized;
    
    HFONT hIconFont;

    SimpleOverlay() : hwnd(nullptr), gameWindow(nullptr), hdc(nullptr), width(0), height(0), initialized(false), hIconFont(nullptr) {}
    
    bool Initialize() {
        // CS2 penceresini bul
        gameWindow = FindWindowA(nullptr, "Counter-Strike 2");
        if (!gameWindow) {
            MessageBoxA(nullptr, "CS2 window not found!\n\nMake sure:\n- CS2 is running\n- Game is in Borderless or Windowed mode", "Error", MB_OK | MB_ICONERROR);
            return false;
        }
        
        RECT rect;
        GetClientRect(gameWindow, &rect);
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
        
        // Overlay penceresi oluştur
        WNDCLASSEX wc = {sizeof(WNDCLASSEX), CS_HREDRAW | CS_VREDRAW, DefWindowProc, 0, 0, 
                        GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, "OverlayClass", nullptr};
        RegisterClassEx(&wc);
        
        hwnd = CreateWindowEx(
            WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE,
            wc.lpszClassName, "Overlay",
            WS_POPUP,
            0, 0, width, height,
            nullptr, nullptr, wc.hInstance, nullptr
        );
        
        if (!hwnd) return false;
        
        SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
        
        MARGINS margins = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);
        
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
        
        // Try to load icon font if exists
        if (AddFontResourceExA("csgo_icons.ttf", FR_PRIVATE, 0) > 0) {
            hIconFont = CreateFontA(
                24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "csgo_icons"
            );
        }

        initialized = true;
        return true;
    }
    
    void UpdatePosition() {
        if (!gameWindow || !hwnd) return;
        
        RECT rect;
        GetWindowRect(gameWindow, &rect);
        SetWindowPos(hwnd, HWND_TOPMOST, rect.left, rect.top, 
                    rect.right - rect.left, rect.bottom - rect.top, 
                    SWP_NOACTIVATE);
    }
    
    void BeginDraw() {
        hdc = GetDC(hwnd);
    }
    
    void EndDraw() {
        ReleaseDC(hwnd, hdc);
    }
    
    void DrawBox(int x, int y, int w, int h, COLORREF color) {
        HPEN pen = CreatePen(PS_SOLID, 2, color);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Rectangle(hdc, x, y, x + w, y + h);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    
    void DrawText(const char* text, int x, int y, COLORREF color) {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, color);
        TextOutA(hdc, x, y, text, strlen(text));
    }
    
    void DrawIcon(const char* text, int x, int y, COLORREF color) {
        if (!hIconFont) return;
        
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, color);
        
        HFONT oldFont = (HFONT)SelectObject(hdc, hIconFont);
        TextOutA(hdc, x, y, text, strlen(text));
        SelectObject(hdc, oldFont);
    }
    
    void DrawLine(int x1, int y1, int x2, int y2, COLORREF color) {
        HPEN pen = CreatePen(PS_SOLID, 2, color);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        
        MoveToEx(hdc, x1, y1, nullptr);
        LineTo(hdc, x2, y2);
        
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    
    ~SimpleOverlay() {
        if (hwnd) DestroyWindow(hwnd);
    }
};