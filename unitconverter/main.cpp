// NAME: unitconverter v1.0.1
// DATE: 20261207
// FILE: main.cpp
// DESC: Converts a selection of units in both directions.
// TODO:
// v1.0.1: Bugfix: unit dropdowns now update their selection preview after measurement changes
// v1.1.0: Several visual changes (label, input, dropdown positions and overall window layout)

// Learn about Dear ImGui:
// - FAQ                  https://dearimgui.com/faq
// - Getting Started      https://dearimgui.com/getting-started
// - Documentation        https://dearimgui.com/docs (same as your local docs/ folder).
// - Introduction, links and more at the top of imgui.cpp

#include <iostream>
#include <sstream>
#include <vector>
//#include <algorithm>
#include "converter.h"

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <tchar.h>

// Variables
std::vector<std::string> categories = get_categories();
std::string measurement = categories[0];
std::vector<std::string> current_units = get_units(measurement);
std::string unit_a = current_units[0];
std::string unit_b = current_units[1];
double amount_a = 0.0;

// Data
static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static bool                     g_SwapChainOccluded = false;
static UINT                     g_ResizeWidth = 0, g_ResizeHeight = 0;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

// Forward declarations of helper functions
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Main code
int main(int, char**)
{
    // Make process DPI aware and obtain main monitor scale
    ImGui_ImplWin32_EnableDpiAwareness();
    float main_scale = ImGui_ImplWin32_GetDpiScaleForMonitor(::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY));

    // Create application window
    WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"ImGui Example", nullptr };
    ::RegisterClassExW(&wc);
    HWND hwnd = ::CreateWindowW(wc.lpszClassName, L"***", WS_OVERLAPPEDWINDOW, 0, 0, (int)(200 * main_scale), (int)(0 * main_scale), nullptr, nullptr, wc.hInstance, nullptr);

    // Initialize Direct3D
    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    // Show the window
    ::ShowWindow(hwnd, SW_HIDE);
    ::UpdateWindow(hwnd);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows
    //io.ConfigViewportsNoAutoMerge = true;
    //io.ConfigViewportsNoTaskBarIcon = true;
    //io.ConfigDockingAlwaysTabBar = true;
    //io.ConfigDockingTransparentPayload = true;

    // Setup Dear ImGui style
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();
    //style.FontSizeBase = 16.0f;           // Default to 13.0f when unspecified, which allows crisp legacy font for non-4K screens.
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    // Setup scaling
    style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)
    io.ConfigDpiScaleFonts = true;          // [Experimental] Automatically overwrite style.FontScaleDpi in Begin() when Monitor DPI changes. This will scale fonts but _NOT_ scale sizes/padding for now.
    io.ConfigDpiScaleViewports = true;      // [Experimental] Scale Dear ImGui and Platform Windows when Monitor DPI changes.

    // When viewports are enabled we tweak WindowRounding/WindowBg so platform windows can look identical to regular ones.
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        style.WindowRounding = 0.0f;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    // Load Fonts
    // - If fonts are not explicitly loaded, Dear ImGui will select an embedded font: either AddFontDefaultVector() or AddFontDefaultBitmap().
    //   This selection is based on (style.FontSizeBase * style.FontScaleMain * style.FontScaleDpi) reaching a threshold.
    // - You can load multiple fonts and use ImGui::PushFont()/PopFont() to select them.
    // - If a file cannot be loaded, AddFont functions will return a nullptr. Please handle those errors in your code (e.g. use an assertion, display an error and quit).
    // - Read 'docs/FONTS.md' for more instructions and details.
    // - Use '#define IMGUI_ENABLE_FREETYPE' in your imconfig file to use FreeType for higher quality font rendering.
    // - Remember that in C/C++ if you want to include a backslash \ in a string literal you need to write a double backslash \\ !
    //io.Fonts->AddFontDefaultVector();
    //io.Fonts->AddFontDefaultBitmap();
    //io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf");
    //io.Fonts->AddFontFromFileTTF("../../misc/fonts/DroidSans.ttf");
    //io.Fonts->AddFontFromFileTTF("../../misc/fonts/Roboto-Medium.ttf");
    //io.Fonts->AddFontFromFileTTF("../../misc/fonts/Cousine-Regular.ttf");
    //ImFont* font = io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\ArialUni.ttf");
    //IM_ASSERT(font != nullptr);

    // Our state
    bool show_demo_window = true;
    bool show_another_window = false;
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    // Main loop
    bool done = false;
    while (!done)
    {
        // Poll and handle messages (inputs, window resize, etc.)
        // See the WndProc() function below for our to dispatch events to the Win32 backend.
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            break;

        // Handle window being minimized or screen locked
        //if (g_SwapChainOccluded && g_pSwapChain->Present(0, DXGI_PRESENT_TEST) == DXGI_STATUS_OCCLUDED)
        //{
        //    ::Sleep(10);
        //    continue;
        //}
        //g_SwapChainOccluded = false;

        // Handle window resize (we don't resize directly in the WM_SIZE handler)
        if (g_ResizeWidth != 0 && g_ResizeHeight != 0)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
            g_ResizeWidth = g_ResizeHeight = 0;
            CreateRenderTarget();
        }

        // Start the Dear ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // Window
        bool is_open = true;
        ImGui::SetNextWindowPos(ImVec2(200, 200), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_FirstUseEver);
        ImGui::Begin("Unit Converter", &is_open);
        
        //if (ImGui::BeginCombo("MEASUREMENT", measurement.c_str()))
        //{
        //    if (ImGui::Selectable("distance", measurement == "distance")) { measurement = "distance"; }
        //    if (ImGui::Selectable("volume", measurement == "volume")) { measurement = "volume"; }
        //    if (ImGui::Selectable("weight", measurement == "weight")) { measurement = "weight"; }
        //    if (ImGui::Selectable("time", measurement == "time")) { measurement = "time"; }
        //    if (ImGui::Selectable("temperature", measurement == "temperature")) { measurement = "temperature"; }
        //    if (ImGui::Selectable("energy", measurement == "energy")) { measurement = "energy"; }

        //    ImGui::EndCombo();
        //}
        if (ImGui::BeginCombo("MEASUREMENT", measurement.c_str()))
        {
            for (const std::string& cat : categories)
            {
                bool is_selected = (measurement == cat);
                if (ImGui::Selectable(cat.c_str(), is_selected))
                {
                    if (measurement != cat)
                    {
                        measurement = cat;
                        std::vector<std::string> new_units = get_units(measurement);
                        if (!new_units.empty())
                        {
                            unit_a = new_units[0];
                            unit_b = (new_units.size() > 1) ? new_units[1] : new_units[0];
                        }
                    }
                }
            }
            ImGui::EndCombo();
        }
        if (measurement == "distance")
        {
            if (ImGui::BeginCombo("UNIT A", unit_a.c_str()))
            {
                if (ImGui::Selectable("foot", unit_a == "foot")) { unit_a = "foot"; }
                if (ImGui::Selectable("mile", unit_a == "mile")) { unit_a = "mile"; }
                if (ImGui::Selectable("meter", unit_a == "meter")) { unit_a = "meter"; }
                ImGui::EndCombo();
            }

            ImGui::InputDouble("AMOUNT A", &amount_a);

            if (ImGui::BeginCombo("UNIT B", unit_b.c_str()))
            {
                if (ImGui::Selectable("foot", unit_b == "foot")) { unit_b = "foot"; }
                if (ImGui::Selectable("mile", unit_b == "mile")) { unit_b = "mile"; }
                if (ImGui::Selectable("meter", unit_b == "meter")) { unit_b = "meter"; }
                ImGui::EndCombo();
            }
        }
        if (measurement == "volume")
        {
            if (ImGui::BeginCombo("UNIT A", unit_a.c_str()))
            {
                if (ImGui::Selectable("teaspoon", unit_a == "teaspoon")) { unit_a = "teaspoon"; }
                if (ImGui::Selectable("tablespoon", unit_a == "tablespoon")) { unit_a = "tablespoon"; }
                if (ImGui::Selectable("fluid ounce", unit_a == "fluid ounce")) { unit_a = "fluid ounce"; }
                if (ImGui::Selectable("cup", unit_a == "cup")) { unit_a = "cup"; }
                if (ImGui::Selectable("pint", unit_a == "pint")) { unit_a = "pint"; }
                if (ImGui::Selectable("quart", unit_a == "quart")) { unit_a = "quart"; }
                if (ImGui::Selectable("gallon", unit_a == "gallon")) { unit_a = "gallon"; }
                if (ImGui::Selectable("milliliter", unit_a == "milliliter")) { unit_a = "milliliter"; }
                if (ImGui::Selectable("liter", unit_a == "liter")) { unit_a = "liter"; }
                ImGui::EndCombo();
            }

            ImGui::InputDouble("AMOUNT A", &amount_a);

            if (ImGui::BeginCombo("UNIT B", unit_b.c_str()))
            {
                if (ImGui::Selectable("teaspoon", unit_b == "teaspoon")) { unit_b = "teaspoon"; }
                if (ImGui::Selectable("tablespoon", unit_b == "tablespoon")) { unit_b = "tablespoon"; }
                if (ImGui::Selectable("fluid ounce", unit_b == "fluid ounce")) { unit_b = "fluid ounce"; }
                if (ImGui::Selectable("cup", unit_b == "cup")) { unit_b = "cup"; }
                if (ImGui::Selectable("pint", unit_b == "pint")) { unit_b = "pint"; }
                if (ImGui::Selectable("quart", unit_b == "quart")) { unit_b = "quart"; }
                if (ImGui::Selectable("gallon", unit_b == "gallon")) { unit_b = "gallon"; }
                if (ImGui::Selectable("milliliter", unit_b == "milliliter")) { unit_b = "milliliter"; }
                if (ImGui::Selectable("liter", unit_b == "liter")) { unit_b = "liter"; }
                ImGui::EndCombo();
            }
        }
        if (measurement == "weight")
        {
            if (ImGui::BeginCombo("UNIT A", unit_a.c_str()))
            {
                if (ImGui::Selectable("pound", unit_a == "pound")) { unit_a = "pound"; }
                if (ImGui::Selectable("kilogram", unit_a == "kilogram")) { unit_a = "kilogram"; }
                ImGui::EndCombo();
            }

            ImGui::InputDouble("AMOUNT A", &amount_a);

            if (ImGui::BeginCombo("UNIT B", unit_b.c_str()))
            {
                if (ImGui::Selectable("pound", unit_b == "pound")) { unit_b = "pound"; }
                if (ImGui::Selectable("kilogram", unit_b == "kilogram")) { unit_b = "kilogram"; }
                ImGui::EndCombo();
            }
        }
        if (measurement == "time")
        {
            if (ImGui::BeginCombo("UNIT A", unit_a.c_str()))
            {
                if (ImGui::Selectable("second", unit_a == "second")) { unit_a = "second"; }
                if (ImGui::Selectable("minute", unit_a == "minute")) { unit_a = "minute"; }
                if (ImGui::Selectable("hour", unit_a == "hour")) { unit_a = "hour"; }
                if (ImGui::Selectable("day", unit_a == "day")) { unit_a = "day"; }
                if (ImGui::Selectable("week", unit_a == "week")) { unit_a = "week"; }
                if (ImGui::Selectable("month", unit_a == "month")) { unit_a = "month"; }
                if (ImGui::Selectable("year", unit_a == "year")) { unit_a = "year"; }
                ImGui::EndCombo();
            }

            ImGui::InputDouble("AMOUNT A", &amount_a);

            if (ImGui::BeginCombo("UNIT B", unit_b.c_str()))
            {
                if (ImGui::Selectable("second", unit_b == "second")) { unit_b = "second"; }
                if (ImGui::Selectable("minute", unit_b == "minute")) { unit_b = "minute"; }
                if (ImGui::Selectable("hour", unit_b == "hour")) { unit_b = "hour"; }
                if (ImGui::Selectable("day", unit_b == "day")) { unit_b = "day"; }
                if (ImGui::Selectable("week", unit_b == "week")) { unit_b = "week"; }
                if (ImGui::Selectable("month", unit_b == "month")) { unit_b = "month"; }
                if (ImGui::Selectable("year", unit_b == "year")) { unit_b = "year"; }
                ImGui::EndCombo();
            }
        }
        if (measurement == "temperature")
        {
            if (ImGui::BeginCombo("UNIT A", unit_a.c_str()))
            {
                if (ImGui::Selectable("fahrenheit", unit_a == "fahrenheit")) { unit_a = "fahrenheit"; }
                if (ImGui::Selectable("celsius", unit_a == "celsius")) { unit_a = "celsius"; }
                if (ImGui::Selectable("kelvin", unit_a == "kelvin")) { unit_a = "kelvin"; }
                ImGui::EndCombo();
            }

            ImGui::InputDouble("AMOUNT A", &amount_a);

            if (ImGui::BeginCombo("UNIT B", unit_b.c_str()))
            {
                if (ImGui::Selectable("fahrenheit", unit_b == "fahrenheit")) { unit_b = "fahrenheit"; }
                if (ImGui::Selectable("celsius", unit_b == "celsius")) { unit_b = "celsius"; }
                if (ImGui::Selectable("kelvin", unit_b == "kelvin")) { unit_b = "kelvin"; }
                ImGui::EndCombo();
            }
        }
        if (measurement == "energy")
        {
            if (ImGui::BeginCombo("UNIT A", unit_a.c_str()))
            {
                if (ImGui::Selectable("joule", unit_a == "joule")) { unit_a = "joule"; }
                if (ImGui::Selectable("watt hour", unit_a == "watt hour")) { unit_a = "watt hour"; }
                if (ImGui::Selectable("foot pound", unit_a == "foot pound")) { unit_a = "foot pound"; }
                ImGui::EndCombo();
            }

            ImGui::InputDouble("AMOUNT A", &amount_a);

            if (ImGui::BeginCombo("UNIT B", unit_b.c_str()))
            {
                if (ImGui::Selectable("joule", unit_b == "joule")) { unit_b = "joule"; }
                if (ImGui::Selectable("watt hour", unit_b == "watt hour")) { unit_b = "watt hour"; }
                if (ImGui::Selectable("foot pound", unit_b == "foot pound")) { unit_b = "foot pound"; }
                ImGui::EndCombo();
            }
        }

        double amount_b = convert_value(measurement, unit_a, unit_b, amount_a);
        ImGui::Text("AMOUNT B: %.6f", amount_b);
        ImGui::End();

        if (!is_open)
            done = true;

        // Rendering
        ImGui::Render();
        const float clear_color_with_alpha[4] = { clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        // Update and Render additional Platform Windows
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
        }

        // Present
        HRESULT hr = g_pSwapChain->Present(1, 0);   // Present with vsync
        //HRESULT hr = g_pSwapChain->Present(0, 0); // Present without vsync
        g_SwapChainOccluded = (hr == DXGI_STATUS_OCCLUDED);
    }

    // Cleanup
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}

// Helper functions
bool CreateDeviceD3D(HWND hWnd)
{
    // Setup swap chain
    // This is a basic setup. Optimally could use e.g. DXGI_SWAP_EFFECT_FLIP_DISCARD and handle fullscreen mode differently. See #8979 for suggestions.
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
    //createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res == DXGI_ERROR_UNSUPPORTED) // Try high-performance WARP software driver if hardware is not available.
        res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res != S_OK)
        return false;

    // Disable DXGI's default Alt+Enter fullscreen behavior.
    // - You are free to leave this enabled, but it will not work properly with multiple viewports.
    // - This must be done for all windows associated to the device. Our DX11 backend does this automatically for secondary viewports that it creates.
    IDXGIFactory* pSwapChainFactory;
    if (SUCCEEDED(g_pSwapChain->GetParent(IID_PPV_ARGS(&pSwapChainFactory))))
    {
        pSwapChainFactory->MakeWindowAssociation(hWnd, DXGI_MWA_NO_ALT_ENTER);
        pSwapChainFactory->Release();
    }

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

// Forward declare message handler from imgui_impl_win32.cpp
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Win32 message handler
// You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
// - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
// - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
// Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            return 0;
        g_ResizeWidth = (UINT)LOWORD(lParam); // Queue resize
        g_ResizeHeight = (UINT)HIWORD(lParam);
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}