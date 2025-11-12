



#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>


#include "Dengine.h"
#include "Logger.h"


Dengine dengine(1600, 1000);

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
	Logger::Log(LogLevel::INFO, "Info Test");
	Logger::Log(LogLevel::WARNING, "Warning Test");
	Logger::Log(LogLevel::ERROR, "Error Test");

	return dengine.InitSDL(appstate, argc, argv);
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
	return dengine.Events(appstate, event);
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate)
{
	return dengine.GameLoop(appstate);
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
	dengine.CleanUp(appstate, result);
}
