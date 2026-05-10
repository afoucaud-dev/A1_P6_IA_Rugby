#include "WaitingPassPlayerState.h"
#include "Player.h"
#include <iostream>
#include "RugbyScene.h"
void WaitingPassPlayerState::Start(Player* player)
{
	player->mSpeed *= 2;
	m_timer = m_delay;
}

void WaitingPassPlayerState::Update(Player* player, float dt)
{
	RugbyScene* scene = player->GetScene<RugbyScene>();
	
	m_timer -= dt;
	//if (scene->IsPaused()) {
	//	return;
	//}
	player->SetIsBall();
	if (m_timer > 0)
		return;

	player->m_stateMachine.TryTransitionTo(player, (int)Player::State::HasBall);
}	

void WaitingPassPlayerState::End(Player* player)
{
	player->SetDirection(0, 0);
	player->mSpeed /= 2;

}
