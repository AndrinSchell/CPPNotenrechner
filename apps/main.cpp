#include <iostream>
#include <filesystem>
#include <SDL.h>
#include <imgui.h>
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_sdlrenderer2.h"
#include "MainUtils.h"
#include "GUI.h"


std::string gradedPath = "";

int DebugWindow()
{
    ImGui::Begin("Grades File Path");
    ImGui::End();
    return 1;
}

int main(int argc, char* argv[]) 
{

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    
    SDL_Window* window = SDL_CreateWindow(
        "SDL2 Hello World",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_RESIZABLE
    );
    if (window == nullptr) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    
    bool running = true;
    SDL_Event event;

    const int targetFps = 60;
    float targetDelta = (1000.0f / targetFps);
    int deltaTime = 1;
    Uint64 frameStartTick = SDL_GetTicks();

    std::filesystem::path dataPath = std::filesystem::current_path() / "data" / "exams.csv";

    if(!std::filesystem::exists(dataPath))
    {
        printf("No CSV found! This is currently unhandled Application will close now");
        return 1;
    }
    Loader::CSVPath = dataPath;
    
    GradeCalculator Calc = GradeCalculator(Loader::examsFromCSV(dataPath.string()));
    MainGUI mainGui = MainGUI(Calc);
    
    ImGuiDockNodeFlags imGuiDockingflags = ImGuiDockNodeFlags_PassthruCentralNode | 
                           ImGuiDockNodeFlags_AutoHideTabBar;
    ImGuiViewport* imGUIviewport = ImGui::GetMainViewport();

    // Main loop
    while (running) {
        frameStartTick = SDL_GetTicks();
        // Handle events
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) {
                running = false;
            }
            // Close on ESC key
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
        }
        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        ImGui::DockSpaceOverViewport(ImGui::GetID("MainDock"), imGUIviewport, imGuiDockingflags);  
        ImGui::ShowDemoWindow();
        

        mainGui.renderUI();

        ImGui::Render();
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        deltaTime = SDL_GetTicks64() - frameStartTick; 
        if(deltaTime < targetDelta)
            SDL_Delay(targetDelta - deltaTime);
        deltaTime = SDL_GetTicks64() - frameStartTick;        
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

