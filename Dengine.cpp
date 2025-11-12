#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"




#include "Logger.h"
#include "Dengine.h"

#include <iostream>
#include <vector>
#include <mutex>
#include <string>

Dengine::Dengine(int widht, int height) {
    // Constructor implementation (if needed)
    Wwidth = widht;
	Wheight = height;

    MESHDATA_HANDELER = MeshDataHandeler();
}

void Dengine::InitImGUI() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    // Optional: style
    ImGui::StyleColorsDark();

    // Init SDL3 + OpenGL backends
    ImGui_ImplSDL3_InitForOpenGL(window, SDL_GL_GetCurrentContext());
    ImGui_ImplOpenGL3_Init("#version 150");  // GLSL version string
}

SDL_AppResult Dengine::InitSDL(void** appstate, int argc, char* argv[]) {
    // init log

    SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Request OpenGL 3.3 Core context
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    window = SDL_CreateWindow("test window", Wwidth, Wheight, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS);
    if (!window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    gl_context = SDL_GL_CreateContext(window);
    if (!gl_context) {
        SDL_Log("Couldn't create OpenGL context: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1); // enable vsync

    // 🟢 Load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        SDL_Log("Failed to initialize GLAD!");
        return SDL_APP_FAILURE;
    }

    // Optional: print version for confirmation
    SDL_Log("OpenGL loaded: %d.%d", GLVersion.major, GLVersion.minor);

    // Now that OpenGL is ready, we can safely init ImGui
    InitImGUI();
	EngineInit();

    Logger::Log(LogLevel::INFO, "Initialized Dengine. . .");
    return SDL_APP_CONTINUE;
}


// add differnet colors for log types
void Dengine::DrawLogWindow()
{
    static bool autoScroll = true;

    ImGui::SetNextWindowPos(ImVec2(0, 20)); // left side, below menu bar
    ImGui::SetNextWindowSize(ImVec2(400, ImGui::GetIO().DisplaySize.y - 20));

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove;

    if (ImGui::Begin("Engine Log", &Logg, flags))
    {
        const auto& logs = Logger::GetMessages();
        for (const auto& msg : logs)
        {
            // TODO: add different colors for different types of logs
            // this did not work for some reason
            //if (msg.rfind("[WARNING]"))

            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(msg.r, msg.g, msg.b, 255));

            ImGui::TextUnformatted(msg.msg.c_str());
            ImGui::PopStyleColor();
        }

        if (autoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
            ImGui::SetScrollHereY(1.0f);

        ImGui::Checkbox("Auto-scroll", &autoScroll);
    }
    ImGui::End();
}


// fix Log command
void Dengine::RenderImGUI() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    // Grab IO *here*
    ImGuiIO& io = ImGui::GetIO();


    // MENU BAR
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Dengine"))
        {
            if (ImGui::MenuItem("Exit", "Esc")) {
                quit = true;
            }
            if (ImGui::MenuItem("Toggle Debug Mode", "F1", DEBUG_MODE)) {
                DEBUG_MODE = !DEBUG_MODE;
            }
            if (ImGui::MenuItem("Show Logs", "F2", Logg)) {
                Logg = !Logg;
            }

            ImGui::EndMenu();
        }


        ImGui::SameLine(ImGui::GetWindowWidth() - 150);
        ImGui::Text("Debug Mode: %s", DEBUG_MODE ? "ON" : "OFF");

        ImGui::SameLine(ImGui::GetWindowWidth() - 250); // push text to right
        ImGui::Text("FPS: %.1f", io.Framerate);

        ImGui::EndMainMenuBar();
    }

    if (Logg) {
        DrawLogWindow();
    }


    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

}


void Dengine::EngineInit() {
    // Any additional engine initialization can go here
}


SDL_AppResult Dengine::Events(void* appstate, SDL_Event* event) {
    ImGui_ImplSDL3_ProcessEvent(event);


    switch(event->type) {
		// pressing the window close button
        case SDL_EVENT_QUIT : 
            return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */

			// keyboard inputs
		case SDL_EVENT_KEY_DOWN:
			return KeyInputs(appstate, event->key.scancode);
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */

}


SDL_AppResult Dengine::GameLoop(void* appstate) {
    Update();
    Render();

    // quit if this bool is true
    if (quit) {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}


void Dengine::CleanUp(void* appstate, SDL_AppResult result) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    if (gl_context)
        SDL_GL_DestroyContext(gl_context);
    if (window)
        SDL_DestroyWindow(window);

    SDL_Quit();
}


void Dengine::Update() {
    /* Update game state here (if needed) */
}


void Dengine::Render() {
    glViewport(0, 0, Wwidth, Wheight);
    glClearColor(0.0, 0.5, 0.6, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // ImGui rendering
    RenderImGUI();

    SDL_GL_SwapWindow(window);
}


SDL_AppResult Dengine::KeyInputs(void* appstate, SDL_Scancode key_code) {
    // Handle key inputs here (if needed)
    switch (key_code) {
		// pressing the ESCAPE key to quit
        case SDL_SCANCODE_ESCAPE:
            return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */

            // debug mode
        case SDL_SCANCODE_F1:
            DEBUG_MODE = !DEBUG_MODE;
            break;

            // logger
        case SDL_SCANCODE_F2:
            Logg = !Logg;
            break;


        default:
			break;

    }

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}