#include "ui.hpp"
#include <imgui.h>
#include <D3DX11tex.h>

#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include <src/Overlay/Overlay.hpp>
#include <src/Globals.hpp>
#include <src/Fonts/FontInter.hpp>
#include <imgui_internal.h>
#include <src/Fonts/FontAwesome.hpp>
#include "../Fonts/Fonts.hpp"
#include "../Fonts/FontsTwo.hpp"
#include <thread>
#include <FontAwesome6.hpp>
#include <lmcons.h>
#include <sstream>    
#include <iomanip>   
#include <chrono>     
#include <ctime>      
#include <iostream>
#include <Particles/Particles.hpp>
#include "src/ConfigManager.hpp"
#include "src/Chams.hpp"
#include "../Authentication/Authentication.h"
#include "../Memorys/PatternScan/MemoryPatterScan.hpp"
#include <src/SysmonPatching/SysmonPatch.hpp>


#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dx11.lib")

static inline ImVec2 Size = ImVec2(540, 400);

ID3D11Device* g_pd3dDevice = nullptr;
ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
HWND hwnd = nullptr;
ID3D11ShaderResourceView* Logo = nullptr;

int CurrentTab = 1;

namespace {
    void EnterMenuFromLogin() {
        CurrentTab = 4;
    }

    void MouseMovement() {
        if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
            return;
        if (ImGui::IsAnyItemActive() || ImGui::IsAnyItemHovered())
            return;
        if (!ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup))
            return;

        HWND overlay = FWork::Overlay::GetOverlayWindow();
        if (!overlay)
            return;

        static ImVec2 lastMousePos = ImGui::GetMousePos();
        ImVec2 mousePos = ImGui::GetMousePos();
        ImVec2 delta(mousePos.x - lastMousePos.x, mousePos.y - lastMousePos.y);
        lastMousePos = mousePos;

        if (delta.x == 0.f && delta.y == 0.f)
            return;

        RECT rect{};
        if (GetWindowRect(overlay, &rect))
            SetWindowPos(overlay, nullptr, rect.left + (int)delta.x, rect.top + (int)delta.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    }
}


// Fontes
ImFont* InterBlack = nullptr;
ImFont* InterBold = nullptr;
ImFont* InterBold12 = nullptr;
ImFont* InterBold24 = nullptr;
ImFont* InterExtraBold = nullptr;
ImFont* InterExtraLight = nullptr;
ImFont* InterLight = nullptr;
ImFont* InterMedium = nullptr;
ImFont* InterRegular = nullptr;
ImFont* InterSemiBold = nullptr;
ImFont* InterThin = nullptr;
ImFont* GeistBoldHuge = nullptr;
ImFont* ElysiumTitleFont = nullptr;

ImFont* FontAwesomeRegular = nullptr;
ImFont* FontAwesomeSolid = nullptr;
ImFont* FontAwesomeSolid20 = nullptr;
ImFont* FontAwesomeSolid19 = nullptr;
ImFont* FontAwesomeSolid14 = nullptr;
ImFont* FontAwesomeBrands = nullptr;
static void CustomSliderFloat(const char* label, float* v, float vmin, float vmax, const char* format = "%.2f")
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return;

    ImGuiContext& g = *GImGui;
    const ImGuiID id = window->GetID(label);
    ImVec2 pos = window->DC.CursorPos;

    const float barH = 52.f;
    const float trackH = 8.f;
    const float padding = 14.f;
    const float handleRadius = 10.f;
    const ImRect total_bb(pos, pos + ImVec2(ImGui::GetContentRegionAvail().x - 10, barH));
    ImGui::ItemSize(total_bb);
    if (!ImGui::ItemAdd(total_bb, id)) return;

    bool hovered, held;
    ImGui::ButtonBehavior(total_bb, id, &hovered, &held, ImGuiButtonFlags_PressedOnClick | ImGuiButtonFlags_AllowOverlap);

    if (held)
    {
        float t = ImClamp((g.IO.MousePos.x - total_bb.Min.x) / total_bb.GetWidth(), 0.f, 1.f);
        *v = vmin + t * (vmax - vmin);
        ImGui::MarkItemEdited(id);
    }

    float fraction = (*v - vmin) / (vmax - vmin);
    ImDrawList* dl = window->DrawList;
    const float alpha = ImGui::GetStyle().Alpha;
    const ImU32 bgColor = ImColor(18, 24, 28, (int)(alpha * 255));
    const ImU32 trackColor = ImColor(45, 50, 60, (int)(alpha * 255));
    const ImU32 fillColor = ImColor(70, 160, 255, (int)(alpha * 255));
    const ImU32 handleOuter = ImColor(255, 255, 255, (int)(alpha * 220));
    const ImU32 handleInner = ImColor(22, 26, 32, (int)(alpha * 255));

    dl->AddRectFilled(total_bb.Min, total_bb.Max, bgColor, 14.f);

    const ImVec2 trackMin(total_bb.Min.x + padding, total_bb.Max.y - padding - trackH);
    const ImVec2 trackMax(total_bb.Max.x - padding, trackMin.y + trackH);
    dl->AddRectFilled(trackMin, trackMax, trackColor, trackH * 0.5f);
    dl->AddRectFilled(trackMin, ImVec2(ImLerp(trackMin.x, trackMax.x, fraction), trackMax.y), fillColor, trackH * 0.5f);

    const ImVec2 handleCenter(ImLerp(trackMin.x, trackMax.x, fraction), (trackMin.y + trackMax.y) * 0.5f);
    dl->AddCircleFilled(handleCenter, handleRadius + 2.0f, ImColor(255, 255, 255, (int)(alpha * 70)));
    dl->AddCircleFilled(handleCenter, handleRadius, handleOuter);
    dl->AddCircleFilled(handleCenter, handleRadius - 3.0f, handleInner);

    ImGui::PushFont(InterRegular);
    const ImVec2 labelSz = ImGui::CalcTextSize(label);
    dl->AddText(ImVec2(total_bb.Min.x + padding, total_bb.Min.y + 10.0f), ImColor(115, 115, 120, (int)(alpha * 255)), label);

    char buf[32]; snprintf(buf, sizeof(buf), format, *v);
    const ImVec2 valSz = ImGui::CalcTextSize(buf);
    dl->AddText(ImVec2(total_bb.Max.x - valSz.x - padding, total_bb.Min.y + 10.0f), ImColor(190, 190, 190, (int)(alpha * 255)), buf);
    ImGui::PopFont();
}


bool controlrage = false;
bool controllegit = false;
bool precision_enabled = false;
bool hs_pescoco_enabled = false;
bool pixel_estendido_enabled = false;

static void CustomSliderInt(const char* label, int* v, int vmin, int vmax, const char* format = "%d")
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return;

    ImGuiContext& g = *GImGui;
    const ImGuiID id = window->GetID(label);
    ImVec2 pos = window->DC.CursorPos;

    const float barH = 52.f;
    const float trackH = 8.f;
    const float padding = 14.f;
    const float handleRadius = 10.f;
    const ImRect total_bb(pos, pos + ImVec2(ImGui::GetContentRegionAvail().x - 10, barH));
    ImGui::ItemSize(total_bb);
    if (!ImGui::ItemAdd(total_bb, id)) return;

    bool hovered, held;
    ImGui::ButtonBehavior(total_bb, id, &hovered, &held, ImGuiButtonFlags_PressedOnClick | ImGuiButtonFlags_AllowOverlap);

    if (held)
    {
        float t = ImClamp((g.IO.MousePos.x - total_bb.Min.x) / total_bb.GetWidth(), 0.f, 1.f);
        *v = (int)(vmin + t * (vmax - vmin) + 0.5f);
        ImGui::MarkItemEdited(id);
    }

    float fraction = (float)(*v - vmin) / (float)(vmax - vmin);
    ImDrawList* dl = window->DrawList;
    const float alpha = ImGui::GetStyle().Alpha;
    const ImU32 bgColor = ImColor(24, 24, 28, (int)(alpha * 255));
    const ImU32 trackColor = ImColor(45, 50, 60, (int)(alpha * 255));
    const ImU32 fillColor = ImColor(70, 160, 255, (int)(alpha * 255));
    const ImU32 handleOuter = ImColor(255, 255, 255, (int)(alpha * 220));
    const ImU32 handleInner = ImColor(22, 26, 32, (int)(alpha * 255));

    dl->AddRectFilled(total_bb.Min, total_bb.Max, bgColor, 14.f);

    const ImVec2 trackMin(total_bb.Min.x + padding, total_bb.Max.y - padding - trackH);
    const ImVec2 trackMax(total_bb.Max.x - padding, trackMin.y + trackH);
    dl->AddRectFilled(trackMin, trackMax, trackColor, trackH * 0.5f);
    dl->AddRectFilled(trackMin, ImVec2(ImLerp(trackMin.x, trackMax.x, fraction), trackMax.y), fillColor, trackH * 0.5f);

    const ImVec2 handleCenter(ImLerp(trackMin.x, trackMax.x, fraction), (trackMin.y + trackMax.y) * 0.5f);
    dl->AddCircleFilled(handleCenter, handleRadius + 2.0f, ImColor(255, 255, 255, (int)(alpha * 70)));
    dl->AddCircleFilled(handleCenter, handleRadius, handleOuter);
    dl->AddCircleFilled(handleCenter, handleRadius - 3.0f, handleInner);

    ImGui::PushFont(InterRegular);
    const ImVec2 labelSz = ImGui::CalcTextSize(label);
    dl->AddText(ImVec2(total_bb.Min.x + padding, total_bb.Min.y + 10.0f), ImColor(115, 115, 120, (int)(alpha * 255)), label);

    char buf[32]; snprintf(buf, sizeof(buf), format, *v);
    const ImVec2 valSz = ImGui::CalcTextSize(buf);
    dl->AddText(ImVec2(total_bb.Max.x - valSz.x - padding, total_bb.Min.y + 10.0f), ImColor(190, 190, 190, (int)(alpha * 255)), buf);
    ImGui::PopFont();
}

std::string GetUsername()
{
    char username[UNLEN + 1];
    DWORD username_len = UNLEN + 1;
    if (GetUserNameA(username, &username_len))
        return std::string(username);
    return "Unknown";
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
namespace FWork {
    void Interface::Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext) {
        hWindow = Window;
        hTargetWindow = TargetWindow;
        IDevice = Device;
        g_pd3dDevice = Device;
        g_pd3dDeviceContext = DeviceContext;
        ImGui::CreateContext();
        ImGui_ImplWin32_Init(hWindow);
        ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);
        InterRegular = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterSemiBold_compressed_data, InterSemiBold_compressed_size, 17);
        InterBlack = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterBlack_compressed_data, InterBlack_compressed_size, 14);
        InterBold = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 16);
        InterBold12 = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 12);
        InterBold24 = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterBold_compressed_data, InterBold_compressed_size, 24);
        InterExtraBold = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterExtraBold_compressed_data, InterExtraBold_compressed_size, 14);
        InterExtraLight = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterExtraLight_compressed_data, InterExtraLight_compressed_size, 14);
        InterLight = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterLight_compressed_data, InterLight_compressed_size, 16);
        InterMedium = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterMedium_compressed_data, InterMedium_compressed_size, 16);
        InterSemiBold = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterSemiBold_compressed_data, InterSemiBold_compressed_size, 16);
        InterThin = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterThin_compressed_data, InterThin_compressed_size, 14);
        GeistBoldHuge = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(GeistBold_compressed_data, GeistBold_compressed_size, 55);
        ElysiumTitleFont = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(InterBlack_compressed_data, InterBlack_compressed_size, 65);

        ImFontConfig FontAwesomeConfig;
        static const ImWchar FontAwesomeRanges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
        static const ImWchar FontAwesomeRangesBrands[] = { ICON_MIN_FAB, ICON_MAX_FAB, 0 };

        FontAwesomeRegular = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Regular_compressed_data, FontAwesome6Regular_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid20 = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 20.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid19 = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRanges);
        FontAwesomeSolid14 = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Solid_compressed_data, FontAwesome6Solid_compressed_size, 14.f, &FontAwesomeConfig, FontAwesomeRanges);

        FontAwesomeBrands = ImGui::GetIO().Fonts->AddFontFromMemoryCompressedTTF(FontAwesome6Brands_compressed_data, FontAwesome6Brands_compressed_size, 17.f, &FontAwesomeConfig, FontAwesomeRangesBrands);

        Fonts::Initialize(IDevice);

        // Load sidebar logo with high quality
        {
            D3DX11_IMAGE_LOAD_INFO loadInfo;
            ZeroMemory(&loadInfo, sizeof(loadInfo));
            loadInfo.Width = D3DX11_FROM_FILE;
            loadInfo.Height = D3DX11_FROM_FILE;
            loadInfo.Depth = D3DX11_FROM_FILE;
            loadInfo.FirstMipLevel = 0;
            loadInfo.MipLevels = 1;
            loadInfo.Usage = D3D11_USAGE_DEFAULT;
            loadInfo.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            loadInfo.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            loadInfo.Filter = D3DX11_FILTER_LINEAR;
            loadInfo.MipFilter = D3DX11_FILTER_LINEAR;
            D3DX11CreateShaderResourceViewFromFile(IDevice, TEXT("res\\logo.png"), &loadInfo, nullptr, &Logo, nullptr);
        }

        InitializeMenu();
    }

    void Interface::InitializeMenu() {
        bIsMenuOpen = true;
        SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED);
        SetForegroundWindow(hWindow);        SetWindowPos(hWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
    }

    void Interface::UpdateStyle() {

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        ImGuiStyle* Style = &ImGui::GetStyle();
        Style->AntiAliasedLines = true;
        Style->AntiAliasedLinesUseTex = true;
        Style->AntiAliasedFill = true;
        io.IniFilename = nullptr;
        io.LogFilename = nullptr;

        Style->WindowRounding = 10;
        Style->ChildRounding = 10;
        Style->WindowPadding = ImVec2(0, 0);
        Style->WindowShadowSize = 0;
        Style->ScrollbarSize = 1.0f;

        Style->Colors[ImGuiCol_Separator] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_SeparatorActive] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_SeparatorHovered] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_ResizeGrip] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_ResizeGripActive] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_ResizeGripHovered] = ImColor(0, 0, 0, 0);

        Style->Colors[ImGuiCol_WindowBg] = ImColor(17, 17, 17);
        Style->Colors[ImGuiCol_ChildBg] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_Border] = ImColor(23, 24, 25);
        Style->Colors[ImGuiCol_Text] = ImColor(1.f, 1.f, 1.f, 0.8f);
        Style->Colors[ImGuiCol_TextSelectedBg] = ImColor(47, 108, 153, 100);
        Style->Colors[ImGuiCol_FrameBg] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_FrameBgHovered] = ImColor(0, 0, 0, 0);
        Style->Colors[ImGuiCol_FrameBgActive] = ImColor(0, 0, 0, 0);
    }

    void Interface::RenderGui()
    {
        if (!bIsMenuOpen) return;

        static float AnimaTab = 0.f;
        static int LastCurrentTab = 0;

        static float animTop = -300.f;
        static float animBottom = 300.f;
        static int lastForms = -1;
        static bool firstOpen = true;
        static bool spinnerMoving = false;
        static bool spinnerMovedToBottom = false;
        static float Anima = 0.f;


        {
            if (LastCurrentTab > CurrentTab)
            {
                AnimaTab = -460.f;
                LastCurrentTab = CurrentTab;
            }
            else if (LastCurrentTab < CurrentTab)
            {
                AnimaTab = 460.f;
                LastCurrentTab = CurrentTab;
            }
            AnimaTab = ImLerp(AnimaTab, 0.f, 0.1f);

            const ImVec2 loginWindowSize = ImVec2(380, 310);
            const ImVec2 mainWindowSize = ImVec2(540, 360);
            ImGui::SetNextWindowSize(CurrentTab == 0 ? loginWindowSize : mainWindowSize);

            ImGui::Begin("Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
            {
                static bool configLoadedOnce = false;
                if (!configLoadedOnce) {
                    configLoadedOnce = true;
                    //ConfigManager::LoadConfig();
                }

                ImDrawList* DrawList = ImGui::GetWindowDrawList();
                ImVec2 Pos = ImGui::GetWindowPos();
                ImVec2 Size = ImGui::GetWindowSize();

                if (CurrentTab == 0) {
                    ImVec2 childSize = Size;
                    ImGui::SetCursorPos(ImVec2(0, AnimaTab));
                    ImGui::BeginChild("LoginChild", childSize, ImGuiChildFlags_None,
                        ImGuiWindowFlags_NoScrollbar |
                        ImGuiWindowFlags_NoScrollWithMouse);
                    {
                        MouseMovement();
                        static bool isLoggingIn = false;
                        static int loadingStage = 0;
                        static std::string loginErrorMsg;

                        if (isLoggingIn) {
                            ImDrawList* drawList = ImGui::GetWindowDrawList();
                            float time = (float)ImGui::GetTime();
                            float dotRadius = 6.0f;
                            float dotSpacing = 22.0f;

                            ImVec2 loadingWindowPos = ImGui::GetWindowPos();
                            ImVec2 loadingWindowSize = ImGui::GetWindowSize();

                            float totalLoadingHeight = 65.0f;
                            float startY = loadingWindowPos.y + (loadingWindowSize.y - totalLoadingHeight) * 0.5f;
                            float centerX = loadingWindowPos.x + loadingWindowSize.x * 0.5f;

                            const char* msg = "Initializing Auth...";
                            if (loadingStage == 1) msg = "Cleaning Logs...";                                                                                                                                                                    
                            else if (loadingStage == 2) msg = "Initializing Cheating...";

                            float floorY = startY + 25.0f;
                            float lowestDotY = floorY - dotRadius;
                            float highestDotY = lowestDotY - 15.0f;

                            for (int i = 0; i < 3; i++) {
                                float wave = sinf(time * 8.0f + i * 1.5f);
                                float groundProximity = (wave + 1.0f) * 0.5f;

                                float dotY = highestDotY + (lowestDotY - highestDotY) * groundProximity;
                                ImVec2 dotPos(centerX - dotSpacing + (i * dotSpacing), dotY);

                                float shadowW = 4.0f + 6.0f * groundProximity;
                                float shadowH = 1.0f + 1.5f * groundProximity;
                                float shadowAlpha = 5.0f + 30.0f * groundProximity;

                                drawList->AddRectFilled(
                                    ImVec2(dotPos.x - shadowW, floorY - shadowH),
                                    ImVec2(dotPos.x + shadowW, floorY + shadowH),
                                    IM_COL32(140, 140, 145, (int)shadowAlpha),
                                    shadowH
                                );

                                drawList->AddCircleFilled(dotPos, dotRadius, IM_COL32(180, 180, 185, 255));
                            }

                            float textAlpha = 0.6f + 0.4f * sinf(time * 3.0f);
                            ImGui::PushFont(InterBold);
                            ImVec2 textSize = ImGui::CalcTextSize(msg);
                            ImGui::SetCursorScreenPos(ImVec2(centerX - textSize.x * 0.5f, floorY + 18.0f));
                            ImGui::TextColored(ImColor(160, 160, 165, (int)(textAlpha * 255)), msg);
                            ImGui::PopFont();
                        }
                        else {
                            static int LoginSubTab = 0;
                            static int LastLoginSubTab = 0;
                            static float LoginTabAnimX = 0.0f;

                            if (LastLoginSubTab != LoginSubTab) {
                                LoginTabAnimX = (LastLoginSubTab > LoginSubTab) ? -350.f : 350.f;
                                LastLoginSubTab = LoginSubTab;
                            }
                            LoginTabAnimX = ImLerp(LoginTabAnimX, 0.f, 6.f * ImGui::GetIO().DeltaTime);

                            ImGui::SetCursorPos(ImVec2(0, 0));
                            ImGui::BeginChild("LoginContentChild", ImVec2(childSize.x, childSize.y - 70), ImGuiChildFlags_None,
                                ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                            {
                                MouseMovement();
                                if (LoginSubTab == 0) {
                                    ImVec2 childInnerSize = ImGui::GetWindowSize();
                                    ImVec2 loginWindowPos = ImGui::GetWindowPos();

                                    ImGui::PushFont(InterBold24);
                                    const char* titleText = "Free Fire Priv";
                                    ImVec2 titleSize = ImGui::CalcTextSize(titleText);
                                    ImGui::SetCursorScreenPos(loginWindowPos + ImVec2((childInnerSize.x - titleSize.x) * 0.5f + LoginTabAnimX, 30.0f));
                                    ImGui::TextColored(ImColor(115, 115, 120, (int)(ImGui::GetStyle().Alpha * 255)), titleText);
                                    ImGui::PopFont();

                                    float inputWidth = 280.0f;
                                    float inputPosX = (childInnerSize.x - inputWidth) * 0.5f + LoginTabAnimX;

                                    ImGui::SetCursorPos(ImVec2(inputPosX, 120.0f));
                                    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(15, 15, 15, 0));
                                    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(15, 15, 15, 0));
                                    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(15, 15, 15, 0));
                                    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(31, 31, 31, 255));
                                    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
                                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(12, 8));
                                    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

                                    ImGui::InputTextEx("##Username", "Discord ID", g_Globals.General.Username, IM_ARRAYSIZE(g_Globals.General.Username), ImVec2(inputWidth, 35), ImGuiInputTextFlags_None);

                                    ImGui::PopStyleVar(3);
                                    ImGui::PopStyleColor(4);

                                    ImGui::SetCursorPos(ImVec2(inputPosX, 165.0f));

                                    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(15, 15, 15, 0));
                                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(15, 15, 15, 0));
                                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(15, 15, 15, 0));
                                    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(31, 31, 31, 255));
                                    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
                                    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

                                    if (ImGui::Button("Autenticar", ImVec2(inputWidth, 35))) {
                                        if (g_Globals.General.Username[0] == '\0') {
                                            loginErrorMsg = "Preencha o Discord ID";
                                        }
                                        else {
                                            loginErrorMsg.clear();
                                            isLoggingIn = true;
                                            loadingStage = 0;
                                            const std::string username = g_Globals.General.Username;
                                            std::thread([username]() {
                                                std::this_thread::sleep_for(std::chrono::milliseconds(600));
                                                const std::string result = LoginWithBackend(username, GetHWID(), "G9 Private Free Fire");

                                                if (result.find("SUCCESS|") == 0) {
                                                    loadingStage = 1;
                                                    std::this_thread::sleep_for(std::chrono::milliseconds(1200));
                                                    loadingStage = 2;
                                                    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                                                    loginErrorMsg.clear();
                                                    isLoggingIn = false;
                                                    EnterMenuFromLogin();
                                                }
                                                else {
                                                    isLoggingIn = false;
                                                    loginErrorMsg = result.find("ERROR|") == 0 ? result.substr(6) : result;
                                                }
                                            }).detach();
                                        }
                                    }
                                    ImGui::PopStyleVar(2);
                                    ImGui::PopStyleColor(4);

                                    if (!loginErrorMsg.empty()) {
                                        ImGui::PushFont(InterBold12);
                                        ImVec2 errorSize = ImGui::CalcTextSize(loginErrorMsg.c_str());
                                        ImGui::SetCursorScreenPos(loginWindowPos + ImVec2((childInnerSize.x - errorSize.x) * 0.5f + LoginTabAnimX, 255.0f));
                                        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(230, 90, 90, 255));
                                        ImGui::Text("%s", loginErrorMsg.c_str());
                                        ImGui::PopStyleColor();
                                        ImGui::PopFont();
                                    }
                                }
                            }
                            ImGui::EndChild();

                            ImGui::SetCursorPos(ImVec2(0, childSize.y - 90));
                            ImGui::BeginChild("LoginBottomTabs", ImVec2(childSize.x, 70), ImGuiChildFlags_None,
                                ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                            {
                                const float tabGroupWidth = 50.0f;
                                const float startX = (childSize.x - tabGroupWidth) * 0.5f;
                                ImGui::SetCursorPos(ImVec2(startX, 11.0f));
                                ImGui::BeginGroup();
                                {
                                    if (ImGui::Tab("##LoginAuth", ICON_FA_USER, LoginSubTab == 0))
                                        LoginSubTab = 0;
                                }
                                ImGui::EndGroup();
                            }
                            ImGui::EndChild();
                        }
                    }
                    ImGui::EndChild();
                }
                else {
                    
                    static float AnimaTab = 0.0f;
                    static int LastCurrentTab = 0;

                    if (LastCurrentTab != CurrentTab)
                    {
                        AnimaTab = (LastCurrentTab > CurrentTab) ? -460.f : 460.f;
                        LastCurrentTab = CurrentTab;
                    }

                    AnimaTab = ImLerp(AnimaTab, 0.f, 6.f * ImGui::GetIO().DeltaTime);

                    // SubTab
                    static int LastCurrentSub = 0;
                    static int CurrentSub = 0;
                    static float SubAlpha = 1.f;
                    static float SubYOffset = 0.f;

                    if (LastCurrentSub != CurrentSub)
                    {
                        SubAlpha = 0.f;
                        SubYOffset = 10.f; 
                        LastCurrentSub = CurrentSub;
                    }

                    SubAlpha = ImLerp(SubAlpha, 1.f, 10.f * ImGui::GetIO().DeltaTime);
                    SubYOffset = ImLerp(SubYOffset, 0.f, 10.f * ImGui::GetIO().DeltaTime);

                    // Left sidebar tabs
                    const float sidebarWidth = 60.0f;
                    ImGui::SetCursorPos(ImVec2(0, 0));
                    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(17, 17, 17, 255));
                    ImGui::BeginChild("LeftTabs", ImVec2(sidebarWidth, Size.y), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                    {
                        // Logo at the top
                        if (Logo) {
                            float logoSize = 50.0f;
                            float logoX = (sidebarWidth - logoSize) * 0.5f + 3.0f;
                            ImGui::SetCursorPos(ImVec2(logoX, 12.0f));
                            ImGui::Image((ImTextureID)Logo, ImVec2(logoSize, logoSize));
                        }
                        const float tabSpacingY = 12.0f;
                        const float tabSize = 40.0f;
                        float totalTabsH = 4 * tabSize + 3 * tabSpacingY;
                        float startY = 70.0f;
                        float startX = (sidebarWidth - tabSize) * 0.5f;
                        ImGui::SetCursorPos(ImVec2(startX, startY));

                        ImGui::BeginGroup();
                        {
                            if (ImGui::Tab("##Aimbot", ICON_FA_CROSSHAIRS, CurrentTab == 4))
                                CurrentTab = 4;

                            ImGui::SetCursorPosX(startX);
                            ImGui::Dummy(ImVec2(0, tabSpacingY));
                            ImGui::SetCursorPosX(startX);
                            if (ImGui::Tab("##ESP", ICON_FA_EYE, CurrentTab == 3))
                                CurrentTab = 3;

                            ImGui::SetCursorPosX(startX);
                            ImGui::Dummy(ImVec2(0, tabSpacingY));
                            ImGui::SetCursorPosX(startX);
                            if (ImGui::Tab("##Config", ICON_FA_WRENCH, CurrentTab == 5))
                                CurrentTab = 5;

                            ImGui::SetCursorPosX(startX);
                            ImGui::Dummy(ImVec2(0, tabSpacingY));
                            ImGui::SetCursorPosX(startX);
                            if (ImGui::Tab("##Other", ICON_FA_ELLIPSIS, CurrentTab == 6))
                                CurrentTab = 6;
                        }
                        ImGui::EndGroup();
                    }
                    ImGui::EndChild();
                    ImGui::PopStyleColor();

                    // Main content area (right of sidebar)
                    ImGui::SetCursorPos(ImVec2(sidebarWidth, AnimaTab));
                    ImGui::BeginChild("MainChild", ImVec2(Size.x - sidebarWidth, Size.y), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
                    {
                        if (CurrentTab == 3) 
                        {
                            static int LastCurrentSub = 0;
                            static int CurrentSub = 0;
                            ImGui::TabHeader("PlayersHeader", &CurrentSub, { "Esp", "Cores","Chams" }, CurrentTab, { ICON_FA_EYE, ICON_FA_PALETTE });

                            static float Anima = 0.f;

                            if (LastCurrentSub > CurrentSub)
                            {
                                Anima = -460.f;
                                LastCurrentSub = CurrentSub;
                            }
                            else if (LastCurrentSub < CurrentSub)
                            {
                                Anima = 460.f;
                                LastCurrentSub = CurrentSub;
                            }

                            Anima = ImLerp(Anima, 0.f, 0.1f);

                            ImGui::SetCursorPos(ImVec2(Anima, 85));
                            ImGui::BeginChild("Players");
                            {
                                if (CurrentSub == 0)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Esp", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            ImGui::Checkbox("Armas", &g_Globals.Visuals.ESPWeaponIcon);
                                            ImGui::Checkbox("Linhas", &g_Globals.Visuals.Lines);
                                            ImGui::Checkbox("Barra de Vida", &g_Globals.Visuals.HealthBar);
                                            ImGui::Checkbox("Texto de Vida", &g_Globals.Visuals.ESPHealthTEXT);
                                            ImGui::Checkbox("Box", &g_Globals.Visuals.Box);
                                            ImGui::Checkbox("Box Preenchido", &g_Globals.Visuals.FilledBox);
                                            ImGui::Checkbox("Nome", &g_Globals.Visuals.Name);
                                            ImGui::Checkbox("Distancia", &g_Globals.Visuals.Distance);
                                            ImGui::Checkbox("Esqueleto", &g_Globals.Visuals.Skeleton);
                                            ImGui::Checkbox("Head Dot", &g_Globals.Visuals.HeadDot);
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Esp Configurações", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                ImGui::SetNextWindowSizeConstraints(ImVec2(180, 0), ImVec2(FLT_MAX, FLT_MAX));
                                                ImGui::Combo("Linhas", &g_Globals.Visuals.EspLines, "Nenhuma\0Topo\0Baixo\0");
                                                ImGui::SetNextWindowSizeConstraints(ImVec2(180, 0), ImVec2(FLT_MAX, FLT_MAX));
                                                {
                                                    const char* hp_items[] = { "Nenhuma", "Esquerda", "Direita", "Topo", "Baixo" };
                                                    ImGui::Combo("Posicao HP", &g_Globals.Visuals.players_healthbar, hp_items, IM_ARRAYSIZE(hp_items));
                                                }
                                                ImGui::SetNextWindowSizeConstraints(ImVec2(180, 0), ImVec2(FLT_MAX, FLT_MAX));
                                                ImGui::Combo("Box", &g_Globals.Visuals.players_box, "Nenhum\0Completo\0Corners\0");
                                                ImGui::SliderFloat("Espessura Box/Corners", &g_Globals.Visuals.Thickness, 1.0f, 1.5f, "%.1f");
                                                ImGui::Spacing();
                                                ImGui::SliderInt("Distancia Render", &g_Globals.Visuals.DistanceEsp, 0, 250, "%dm");
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                                else if (CurrentSub == 1)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Primario", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            ImGui::ColorEdit4("Cor do Nome", g_Globals.Visuals.NameColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Cor da Distancia", g_Globals.Visuals.DistColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Cor do Esqueleto", g_Globals.Visuals.SkeletonColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Cor do Head Dot", g_Globals.Visuals.HeadDotColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Cor do Box", g_Globals.Visuals.BoxColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Cor das Linhas", g_Globals.Visuals.LinesColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            ImGui::ColorEdit4("Cor da Vida", g_Globals.Visuals.texthColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Secundario", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                ImGui::ColorEdit4("Cor das Armas", g_Globals.Visuals.ESPWeaponColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                                ImGui::ColorEdit4("Cor do Box Preenchido", g_Globals.Visuals.Filledboxcolor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                                ImGui::ColorEdit4("Cor do Alvo", g_Globals.Visuals.AlvoColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                                else if (CurrentSub == 2)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Chams", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            float childW = ImGui::GetWindowWidth() - 30;
                                            if (!g_ctx_chams.is_loaded) {
                                                if (ImGui::Button("Load Chams", ImVec2(childW, 30)))
                                                {
                                                    std::thread(LoadChams).detach();
                                                    control_chams_enabled = true;
                                                }
                                            }
                                            else {
                                                if (ImGui::Button("Unload Chams", ImVec2(childW, 30)))
                                                {
                                                    std::thread(UnloadChams).detach();
                                                }
                                            }
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Ativar Chams", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                if (ImGui::Checkbox("Enable Chams", &control_chams_enabled))
                                                {
                                                    keybd_event('P', 0, 0, 0);
                                                    Sleep(50);
                                                    keybd_event('P', 0, KEYEVENTF_KEYUP, 0);
                                                }
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                            }
                            ImGui::EndChild();
                        }
                        if (CurrentTab == 4) // Aimbot
                        {
                            static int LastCurrentSub = 0;
                            static int CurrentSub = 0;
                            ImGui::TabHeader("LegitBotHeader", &CurrentSub, { "Aim Memory", "Aim Legit", "Outros" }, CurrentTab, { ICON_FA_SNOWFLAKE, ICON_FA_FIRE, ICON_FA_GEAR });

                            static float Anima = 0.f;

                            if (LastCurrentSub > CurrentSub) // Trocou
                            {
                                Anima = -460.f;
                                LastCurrentSub = CurrentSub;
                            }
                            else if (LastCurrentSub < CurrentSub)
                            {
                                Anima = 460.f;
                                LastCurrentSub = CurrentSub;
                            }

                            Anima = ImLerp(Anima, 0.f, 0.1f);

                            ImGui::SetCursorPos(ImVec2(Anima, 85));
                            ImGui::BeginChild("Aimbot");
                            {
                                if (CurrentSub == 1)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Aim Delay", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            ImGui::Checkbox("Aimbot Delay", &g_Globals.AimBot.Enabled);
                                            if (g_Globals.AimBot.Enabled) {
                                                ImGui::KeyBind("KeyBind", &g_Globals.AimBot.AimbotBind, 0, -5);
                                                ImGui::Checkbox("Ignore Knocked", &g_Globals.AimBot.IgnoreKnocked);
                                                ImGui::Checkbox("Ignore Bots", &g_Globals.AimBot.IgnoreBots);
                                                ImGui::Checkbox("Draw Fov", &g_Globals.Misc.ShowAimbotFov);
                                            }
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Delay Configurações", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                if (g_Globals.AimBot.Enabled) {
                                                    ImGui::SliderInt("Max Distance", &g_Globals.AimBot.DistanceAim, 0, 360, "%d");
                                                    ImGui::SliderInt("Fov", &g_Globals.AimBot.Fov, 0, 200, "%dm");
                                                    ImGui::SliderInt("Smoothing ( ms )", &g_Globals.AimBot.UpdateInterval, 0, 500, "%dms");
                                                    ImGui::SetNextItemWidth(-10.5f);
                                                    ImGui::ColorEdit4("Fov Color", g_Globals.Misc.AimbotFovColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                                }
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                                else if (CurrentSub == 0)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Aim Memory", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            ImGui::Checkbox("Aimbot Memory", &g_Globals.AimBot.ExtremeEnabled);
                                            if (g_Globals.AimBot.ExtremeEnabled) {
                                                ImGui::KeyBind("KeyBind", &g_Globals.AimBot.AimKeyExtreme, 0, -5);
                                                ImGui::Checkbox("Ignore Knocked", &g_Globals.AimBot.IgnoreDowned);
                                                ImGui::Checkbox("Ignore Bots", &g_Globals.AimBot.IgnoreBots);
                                                ImGui::Checkbox("Draw Fov", &g_Globals.AimBot.UseFOV);
                                            }
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Memory Configurações", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                if (g_Globals.AimBot.ExtremeEnabled) {
                                                    ImGui::Combo("Hitbox", &g_Globals.AimBot.HitboxExtreme, "Head\0Neck\0L-Shoulder\0R-Shoulder\0");
                                                    ImGui::SliderInt("Max Distance", &g_Globals.AimBot.DistanceExtreme, 0, 360, "%dm");
                                                    ImGui::SliderInt("Fov", &g_Globals.AimBot.FOVRangeExtreme, 0, 500, "%d");
                                                    ImGui::ColorEdit4("Fov Color", g_Globals.AimBot.RageFovColor, ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs);
                                                }
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                                else if (CurrentSub == 2)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Outros", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            if (ImGui::Checkbox("Precision", &precision_enabled)){std::thread taskThread([&]() {if (precision_enabled){Core::Mem.Replace("Enable",new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x41, 0x00, 0x00, 0x0c, 0x42, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0xa0, 0x41, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 },new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x71, 0x41, 0x00, 0x00, 0x0f, 0x38, 0x00, 0x00, 0x72, 0x41, 0x00, 0x00, 0x47, 0x45, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 });}else{Core::Mem.Replace("Disable",new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x71, 0x41, 0x00, 0x00, 0x0f, 0x38, 0x00, 0x00, 0x72, 0x41, 0x00, 0x00, 0x47, 0x45, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 },new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x41, 0x00, 0x00, 0x0c, 0x42, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0xa0, 0x41, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 });}});taskThread.detach();}
                                            if (ImGui::Checkbox("Pixel Estendido", &pixel_estendido_enabled)){std::thread taskThread([&]() {if (pixel_estendido_enabled){Core::Mem.Replace("Enable",new BYTE[]{ 0x90, 0xC1, 0x00, 0x00, 0x70, 0x41, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x3F, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x80, 0x3F },new BYTE[]{ 0x90, 0xC1, 0x00, 0x00, 0x70, 0x41, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x80, 0x3F });}else{Core::Mem.Replace("Disable",new BYTE[]{ 0x90, 0xC1, 0x00, 0x00, 0x70, 0x41, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x80, 0x3F },new BYTE[]{ 0x90, 0xC1, 0x00, 0x00, 0x70, 0x41, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x3F, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x80, 0x3F });}});taskThread.detach();}
                                            if (ImGui::Checkbox("HS Pescoço", &hs_pescoco_enabled)){std::thread taskThread([&]() {if (hs_pescoco_enabled){Core::Mem.Replace("Enable",new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x41, 0x00, 0x00, 0x0c, 0x42, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0xa0, 0x41, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 },new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x71, 0x41, 0x00, 0x00, 0x0f, 0x38, 0x00, 0x00, 0x72, 0x41, 0x00, 0x00, 0x47, 0x45, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 });}else{Core::Mem.Replace("Disable",new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x71, 0x41, 0x00, 0x00, 0x0f, 0x38, 0x00, 0x00, 0x72, 0x41, 0x00, 0x00, 0x47, 0x45, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 },new BYTE[]{ 0x19, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x41, 0x00, 0x00, 0x0c, 0x42, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0xa0, 0x41, 0xcd, 0xcc, 0x4c, 0x3d, 0x00, 0x00, 0x40, 0x3f, 0x66, 0x66 });}});taskThread.detach();}
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Outros External", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                ImGui::Checkbox("No Recoil", &g_Globals.AimBot.NoRecoil);
                                                ImGui::Checkbox("Spin Player", &g_Globals.Exploits.RotatePlayer);
                                                if (g_Globals.Exploits.RotatePlayer) {
                                                    ImGui::SliderFloat("Spin Speed", &g_Globals.Exploits.RotatePlayerSpeed, 0.5f, 25.0f);
                                                }
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                            }
                            ImGui::EndChild();
                        }
                        else if (CurrentTab == 5) 
                        {
                            ImGui::BeginChild("Config");
                            {
                                static int LastCurrentSub = 0;
                                static int CurrentSub = 0;
                                ImGui::TabHeader("ConfigHeader", &CurrentSub, { "Configurações e Bypass" }, CurrentTab, { ICON_FA_WRENCH });

                                static float Anima = 0.f;
                                if (LastCurrentSub > CurrentSub) { Anima = -460.f; LastCurrentSub = CurrentSub; }
                                else if (LastCurrentSub < CurrentSub) { Anima = 460.f; LastCurrentSub = CurrentSub; }
                                Anima = ImLerp(Anima, 0.f, 0.1f);

                                ImGui::SetCursorPos(ImVec2(Anima, 85));
                                ImGui::BeginChild("ConfigContent");
                                {
                                    if (CurrentSub == 0) 
                                    {
                                        ImGui::SetCursorPos(ImVec2(20, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Configurações", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                ImGui::CheckboxPos("Stream Mode", &g_Globals.General.Capture, +5);
                                                ImGui::KeyBind("FrameWork", &g_Globals.General.MenuKey, 0, -5);

                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                            ImGui::CustomChild("Bypass", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                            {
                                                ImGui::SetCursorPosX(10);
                                                if (ImGui::Button("Load Bypass", ImVec2(275, 30)))
                                                {
                                                    exit(0);
                                                }
                                            }
                                            ImGui::EndCustomChild();
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndChild(); 
                                }
                                ImGui::EndChild();
                            }
                        }
                        else if (CurrentTab == 6) 
                        {
                            static int LastMoreSub = 0;
                            static int MoreSub = 0;
                            ImGui::TabHeader("MoreHeader", &MoreSub, { "Informações Do Usuario" }, CurrentTab, { ICON_FA_ELLIPSIS, ICON_FA_WRENCH });

                            static float AnimaM = 0.f;
                            if (LastMoreSub > MoreSub) { AnimaM = -460.f; LastMoreSub = MoreSub; }
                            else if (LastMoreSub < MoreSub) { AnimaM = 460.f; LastMoreSub = MoreSub; }
                            AnimaM = ImLerp(AnimaM, 0.f, 0.1f);

                            ImGui::SetCursorPos(ImVec2(AnimaM, 85));
                            ImGui::BeginChild("MoreContent");
                            {
                                if (MoreSub == 0)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::CustomChild("Informações", ImVec2(ImGui::GetWindowSize().x / 2 - 25, 250));
                                        {
                                            UserInfo userInfo = GetUserInfo();                      
                                            ImU32 col = ImColor(112, 112, 121, (int)(ImGui::GetStyle().Alpha * 255));
                                            ImGui::PushStyleColor(ImGuiCol_Text, col);
                                            
                                            ImGui::SetCursorPosY(10);
                                            ImGui::Text("User: %s", userInfo.username.c_str());
                                            ImGui::Spacing();
                                            ImGui::Text("Plano: %s", userInfo.plan.c_str());
                                            ImGui::Spacing();
                                            ImGui::Text("IP: %s", userInfo.ip.c_str());
                                            ImGui::Spacing();
                                            ImGui::Text("Discord: discord.gg/freefirepriv");
                                            
                                            ImGui::PopStyleColor();
                                        }
                                        ImGui::EndCustomChild();

                                        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x / 2 - 25 + 35, 0));
                                        ImGui::BeginGroup();
                                        {
                                        }
                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                                else if (MoreSub == 1)
                                {
                                    ImGui::SetCursorPos(ImVec2(20, 0));
                                    ImGui::BeginGroup();
                                    {
                                        ImGui::EndCustomChild();


                                        ImGui::EndGroup();
                                    }
                                    ImGui::EndGroup();
                                }
                            }
                            ImGui::EndChild();
                        }
                    }

                    ImGui::EndChild(); 
                } 

                DrawList->AddRect(Pos, Pos + Size, IM_COL32(31, 31, 31, 255), ImGui::GetStyle().WindowRounding, 0, 1.5f);
                ImGui::End();
            }
        }
    }

    void Interface::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                ResizeWidht = (UINT)LOWORD(lParam);
                ResizeHeight = (UINT)HIWORD(lParam);
            }
            break;
        }

        if (bIsMenuOpen) {
            ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
        }
    }

    void Interface::HandleMenuKey()
    {
        static bool MenuKeyDown = false;
        if (GetAsyncKeyState(g_Globals.General.MenuKey) & 0x8000)
        {
            if (!MenuKeyDown)
            {
                MenuKeyDown = true;
                bIsMenuOpen = !bIsMenuOpen;

                if (bIsMenuOpen) {
                    SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED);
                    SetForegroundWindow(hWindow);
                    SetFocus(hWindow);
                }
                else {
                    SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE);
                    SetForegroundWindow(hTargetWindow);
                    SetFocus(hTargetWindow);
                }
                SetWindowPos(hWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
            }
        }
        else {
            MenuKeyDown = false;
        }
    }

    void Interface::ShutDown() {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        Overlay::ShutDown();
    }
}
