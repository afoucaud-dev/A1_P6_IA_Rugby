#include "AttackingPlayerState.h"
#include "Player.h"
#include "RugbyScene.h"
#include "Ball.h"
void AttackingPlayerState::Start(Player* player)
{
}

void AttackingPlayerState::Update(Player* player, float dt)
{
	RugbyScene* scene = player->GetScene<RugbyScene>();
	if (scene->IsPaused()) {
		return;
	}
	SetAttacking(player);
}

void AttackingPlayerState::End(Player* player)
{
	player->SetDirection(0, 0);
}

void AttackingPlayerState::SetAttacking(Player* player)
{
	RugbyScene* scene = player->GetScene<RugbyScene>();

	int ball_x = scene->GetBall()->GetPosition().x;

	if (player->GetTeam() == 1)
	{
		if (player->GetPosition().x >= ball_x + 20)
		{
			player->GoToPosition(ball_x + 20, player->m_initialY);
		}
		else
		{
			player->GoToPosition(ball_x + 20, player->m_initialY);
		}
	}
	else
	{
		if (player->GetPosition().x <= ball_x - 20)
		{
			player->GoToPosition(ball_x - 20, player->m_initialY);
		}
		else
		{
			player->GoToPosition(ball_x - 20, player->m_initialY);
		}
	}
}