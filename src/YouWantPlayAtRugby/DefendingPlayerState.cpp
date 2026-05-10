#include "DefendingPlayerState.h"
#include "Player.h"
#include "RugbyScene.h"
#include "Ball.h"
void DefendingPlayerState::Start(Player* player)
{
}

void DefendingPlayerState::Update(Player* player, float dt)
{
	RugbyScene* scene = player->GetScene<RugbyScene>();
	if (scene->IsPaused()) {
		return;
	}
	SetDefending(player);
	//Pour quand la defense intelligente sera fini (pour l'instant les trois plus proches de la balle foncent dessus
	// DefendingOnBall(player);
}

void DefendingPlayerState::End(Player* player)
{
	player->SetDirection(0, 0);
}

void DefendingPlayerState::SetDefending(Player* player)
{

	int m_toplane = 720 / 6 * 1.5;
	int m_midlane = 720 / 6 * 3;
	int m_botlane = 720 / 6 * 4.5;

	int playerLane = player->m_lane;
	RugbyScene* scene = player->GetScene<RugbyScene>();
	int ball_x = scene->GetBall()->GetPosition().x;
	int ball_y = scene->GetBall()->GetPosition().y;

	if (playerLane == 1 && ball_y > m_midlane)
	{
		int a = player->GetPosition().y;
		player->GoToPosition(ball_x, m_midlane);
	}

	else if (playerLane == 2 && ball_y < m_toplane)
	{
		player->GoToPosition(ball_x, m_toplane);
	}

	else if (playerLane == 2 && ball_y > m_botlane)
	{
		player->GoToPosition(ball_x, m_botlane);
	}

	else if (playerLane == 3 && ball_y < m_midlane)
	{
		player->GoToPosition(ball_x, m_midlane);
	}

	else
	{
		player->GoToPosition(ball_x, ball_y);
	}
}

void DefendingPlayerState::DefendingOnBall(Player* player) {
	RugbyScene* scene = player->GetScene<RugbyScene>();
	Player* playerHasBall = scene->GetBall()->GetPlayer();
	if (playerHasBall == nullptr) {
		return;
	}

	int team = player->GetTeam();
	std::vector<Player*> playersTeam = scene->GetPlayersInTeam(team);

	Player* playersClosetsBall[3];
	for (int i = 0; i < 3; i++) {
		float smallerDist = INTMAX_MAX;
		Player* closestPlayer = nullptr;
		for (Player* member : playersTeam) {
			if (member == playersClosetsBall[0])
				continue;
			if (member == playersClosetsBall[1])
				continue;
			int dist = GetDistance(playerHasBall->GetPosition(), member->GetPosition());
			if (dist < smallerDist) {
				smallerDist = dist;
				closestPlayer = member;
			}
			

		}

		if (player == closestPlayer) {
			SetDefending(player);
		}
		playersClosetsBall[i] = closestPlayer;
	}
}