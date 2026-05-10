#pragma once
#include "Entity.h"
#include "Player.h"

class Player;

class Ball : public Entity {

	Player* m_owner;

public:
	Player* GetPlayer() { return m_owner; }
	void SetPlayer(Player* player);
	void OnInitialize() override;
};