#include "Core/Quest5GameMode.h"

#include "Core/Quest5GameState.h"

AQuest5GameMode::AQuest5GameMode()
{
	DefaultPawnClass=AQuest5GameMode::StaticClass();
	PlayerControllerClass=AQuest5GameMode::StaticClass();
	GameStateClass=AQuest5GameState::StaticClass();
}
