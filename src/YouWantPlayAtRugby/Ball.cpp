#include "Ball.h"
#include "Player.h"

void Ball::SetPlayer(Player* player) {

	m_owner = player;
}

void Ball::OnInitialize() {
	mSpeed = 300;
}