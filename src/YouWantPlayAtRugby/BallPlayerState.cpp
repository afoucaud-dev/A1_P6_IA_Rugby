#include "BallPlayerState.h"
#include "Player.h"
#include "Ball.h"
#include "RugbyScene.h"
void BallPlayerState::Start(Player* player)
{
	
}

void BallPlayerState::Update(Player* player, float dt)
{
	RugbyScene* scene = player->GetScene<RugbyScene>();
	if (scene->IsBallPaused()) {
		return;
	}
	SetIsBall(player);
}

void BallPlayerState::End(Player* player)
{
	player->SetDirection(0, 0);
}

void BallPlayerState::SetIsBall(Player* player)
{
	RugbyScene* scene = player->GetScene<RugbyScene>();
	int ball_x = scene->GetBall()->GetPosition().x;

	float demarcatedY = 0;
	float ennemycloseX = 0;
	float ennemyfarX = 0;
	scene->GoToDemarcated(&demarcatedY, &ennemycloseX, &ennemyfarX);
	scene->PassMateDemarcated(demarcatedY);

	float posX = 0;
	float addX = 0;

	if (player->IsTag(1))
	{
		addX = ennemycloseX - player->GetPosition().x;
		posX = player->GetPosition().x + addX;
		if (ennemycloseX == 0 && ennemyfarX == 0)
		{
			player->GoToPosition(1280, player->GetPosition().y);
		}
		else
		{
			player->GoToPosition(posX, demarcatedY);
		}
	}
	else
	{
		addX = player->GetPosition().x - ennemycloseX;
		posX = player->GetPosition().x - addX;
		if (ennemycloseX == 0 && ennemyfarX == 0)
		{
			player->GoToPosition(0, player->GetPosition().y);
		}
		else
		{
			player->GoToPosition(posX, demarcatedY);
		}
	}
}