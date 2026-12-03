#include "GameSettings.h"
#include "MusicGameSettings.h"
#include "TutorialGameSettings.h"
#include "Ketchup.h"

int CALLBACK WinMain(HINSTANCE , HINSTANCE ,  LPSTR , int)                  
{          
	// start the game
	GameSettings settings; // Use these settings to launch into shooter game
	//MusicGameSettings settings; // Use these settings to launch into rhythm game

	Ketchup::AttachSettings(&settings);
	Ketchup::Run();

	return 0;                                       
}

