
#include <SFML/Graphics.hpp>
#include <iostream>

#include "GameManager.h"
#include "RugbyScene.h"

#include <cstdlib>
#include <crtdbg.h>

int main()
{
	srand(time(NULL));

	GameManager* pInstance = GameManager::Get();

	pInstance->CreateWindow(1280, 720, "SampleScene", 60, sf::Color(20, 100, 0));

	pInstance->LaunchScene<RugbyScene>();

	return 0;
}