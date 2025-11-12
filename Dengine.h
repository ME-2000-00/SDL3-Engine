#pragma once




#include <SDL3/SDL.h>
#include <glad/glad.h> // or <GL/gl3w.h>, depending on your setup

#include <iostream>
#include <string>

#include "MeshDataHandeler.h"


class Dengine {
public:
	Dengine(int width, int height);
	SDL_AppResult InitSDL(void** appstate, int argc, char* argv[]);
	SDL_AppResult Events(void* appstate, SDL_Event* event);
	SDL_AppResult GameLoop(void* appstate);
	void CleanUp(void* appstate, SDL_AppResult result);

	void InitImGUI();
	void RenderImGUI();
	void EngineInit();
private:
	SDL_Window* window = nullptr;
	SDL_GLContext gl_context = nullptr;
	bool quit = false;
	bool DEBUG_MODE = false;
	bool Logg = false;

	int Wwidth;
	int Wheight;

	void Render();
	void Update();
	void DrawLogWindow();

	SDL_AppResult KeyInputs(void* appstate, SDL_Scancode key_code);


	MeshDataHandeler MESHDATA_HANDELER;

};