#include "RugbyScene.h"
#include <iostream>
#include "Player.h"
#include "Ball.h"
#include "Debug.h"



void sortTable(int test[5]) {

	std::sort(test, test + 5);
}


void sortTable(std::vector<int> test) {

	std::sort(test.begin(), test.end());
}


int NombreAleatoire(int min, int max) {
	int result = rand() % (max - min + 1) + min;
	return result;
}



void RugbyScene::OnInitialize()
{
	int height = GetWindowHeight();
	int lane = height / 6;


	Player* player;
	player = CreateEntity<Player>(25, sf::Color::Green);
	player->SetPosition(100, lane);
	player->InitializePos();
	player->SetTag(1);
	player->SetRigidBody(true);
	m_equipes[0].push_back(player);
	
	player = CreateEntity<Player>(25, sf::Color::Green);
	player->SetPosition(200,lane*2);
	player->InitializePos();
	player->SetTag(1);
	player->SetRigidBody(true);
	m_equipes[0].push_back(player);
	
	player = CreateEntity<Player>(25, sf::Color::Green);
	player->SetPosition(300, lane*3);
	player->InitializePos();
	player->SetTag(1);
	player->SetRigidBody(true);
	m_equipes[0].push_back(player);


	player = CreateEntity<Player>(25, sf::Color::Green);
	player->SetPosition(200, lane* 4);
	player->InitializePos();
	player->SetTag(1);
	player->SetRigidBody(true);
	m_equipes[0].push_back(player);


	player = CreateEntity<Player>(25, sf::Color::Green);
	player->SetPosition(100, lane*5);
	player->InitializePos();
	player->SetTag(1);
	player->SetRigidBody(true);
	m_equipes[0].push_back(player);



	player = CreateEntity<Player>(25, sf::Color::Red);
	player->SetPosition(GetWindowWidth() - 100, lane);
	player->InitializePos();
	player->SetTag(2);
	player->SetRigidBody(true);
	m_equipes[1].push_back(player);

	player = CreateEntity<Player>(25, sf::Color::Red);
	player->SetPosition(GetWindowWidth() - 200, lane*2);
	player->InitializePos();
	player->SetTag(2);
	player->SetRigidBody(true);
	m_equipes[1].push_back(player);

	player = CreateEntity<Player>(25, sf::Color::Red);
	player->SetPosition(GetWindowWidth() - 300, lane * 3);
	player->InitializePos();
	player->SetTag(2);
	player->SetRigidBody(true);
	m_equipes[1].push_back(player);

	player = CreateEntity<Player>(25, sf::Color::Red);
	player->SetPosition(GetWindowWidth() - 200, lane * 4);
	player->InitializePos();
	player->SetTag(2);
	player->SetRigidBody(true);
	m_equipes[1].push_back(player);

	player = CreateEntity<Player>(25, sf::Color::Red);
	player->SetPosition(GetWindowWidth() - 100, lane * 5);
	player->InitializePos();
	player->SetTag(2);
	player->SetRigidBody(true);
	m_equipes[1].push_back(player);


	m_ball = CreateEntity<Ball>(10, sf::Color::Blue);
	m_ball->SetPosition(GetWindowWidth() / 2, GetWindowHeight() / 2);
	m_ball->SetRigidBody(false);
	m_ball->SetPlayer(m_equipes[NombreAleatoire(0, 1)][NombreAleatoire(0, 4)]);
	
	pEntitySelected = nullptr;
}


void RugbyScene::OnEvent(const sf::Event& event)
{

	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
		if (m_ball->GetPlayer() == nullptr) {
			return;
		}
		m_ball->GetPlayer()->Pass();	
		std::cout << "Passe !" << std::endl;
	}

	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P) {
		IsPaused() ? m_isPaused = false : m_isPaused = true;
		if (m_isBallPaused == false) {
			m_isBallPaused = true;
		}
		for (int i = 0; i < m_equipes->size(); i++) {
			m_equipes[0][i]->GoToPosition(m_equipes[0][i]->GetPosition().x, m_equipes[0][i]->GetPosition().y);
			m_equipes[1][i]->GoToPosition(m_equipes[1][i]->GetPosition().x, m_equipes[1][i]->GetPosition().y);
		}
	}

	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::M) {
		IsDebug() ? m_isDebug = false : m_isDebug = true;
	}

	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::T) {
		IsShowText() ? m_isShowText = false : m_isShowText = true;
	}

	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::B) {
		IsBallPaused() ? m_isBallPaused = false : m_isBallPaused = true;
		if (IsBallPaused() == true) {
			Player* playerBall = m_ball->GetPlayer();
			if (playerBall == nullptr)
				return;
			playerBall->GoToPosition(playerBall->GetPosition().x, playerBall->GetPosition().y);
		}
	}

	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{

		for (int i = 0; i < m_equipes[0].size(); i++) {
			TrySetSelectedEntity(m_equipes[0][i], event.mouseButton.x, event.mouseButton.y);
			TrySetSelectedEntity(m_equipes[1][i], event.mouseButton.x, event.mouseButton.y);
		}

	}

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100);
		}
	}
}

void RugbyScene::TrySetSelectedEntity(Player* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return;

	pEntitySelected = pEntity;
}




void RugbyScene::OnUpdate()
{
	int lane = GetWindowHeight() / 6;
	int lane_top = lane * 1.5;
	int lane_mid = lane * 3;
	int lane_bot = lane * 4.5;

	if (IsDebug() == true)
	{
		Debug::DrawLine(0, lane_top, GetWindowWidth(), lane_top, sf::Color::White);
		Debug::DrawLine(0, lane_mid, GetWindowWidth(), lane_mid, sf::Color::White);
		Debug::DrawLine(0, lane_bot, GetWindowWidth(), lane_bot, sf::Color::White);
	}

	std::string score = std::to_string(score1) + " - " + std::to_string(score2);
	Debug::DrawText(GetWindowWidth() / 2 - 70, 40, score, sf::Color::Black, 50);
	Debug::DrawLine(90, 0, 90, GetWindowHeight(), sf::Color::White);
	Debug::DrawLine(GetWindowWidth() - 90, 0, GetWindowWidth() - 90, GetWindowHeight(), sf::Color::White);

	Player* playerHasBall = m_ball->GetPlayer();

	
	CheckTry();
	if (IsDebug()) {
		GetSafePassTarget(0,0);
	}

	if (playerHasBall == nullptr) {
		return;
	}
	

	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition();
		if (m_isDebug) {

			Debug::DrawCircle(position.x, position.y, 10, sf::Color::Blue);
		}
	}

	if (playerHasBall != nullptr) {
		if (IsDebug()) {
			Debug::DrawCircle(playerHasBall->GetPosition().x, playerHasBall->GetPosition().y, playerHasBall->GetPassZone(), sf::Color::White);
			Debug::DrawCircle(playerHasBall->GetPosition().x, playerHasBall->GetPosition().y, playerHasBall->GetDangerZone(), sf::Color::Magenta);
		}
		sf::Vector2f playerBallPos = playerHasBall->GetPosition();
		m_ball->SetPosition(playerBallPos.x, playerBallPos.y);
	}

}


void RugbyScene::CheckTry() {
	Player* playerHasBall = m_ball->GetPlayer();

	if (m_ball->GetPosition().x < 90 || m_ball->GetPosition().x > GetWindowWidth() - 90)
	{
		if (playerHasBall == nullptr) {
			return;
		}

		if (m_ball->GetPosition().x < 90)
		{
			score2++;
			std::cout << "Score : " << score1 << " - " << score2 << std::endl;
			playerHasBall->ChangeLeader();
			m_ball->SetPlayer(m_equipes[0][NombreAleatoire(0, 4)]);
		}
		else {
			score1++;
			std::cout << "Score : " << score1 << " - " << score2 << std::endl;
			playerHasBall->ChangeLeader();
			m_ball->SetPlayer(m_equipes[1][NombreAleatoire(0, 4)]);
		}

		for (int team = 0; team < 2; team++)
		{
			for (int pos = 0; pos < m_equipes[team].size(); pos++)
			{
				m_equipes[team][pos]->SetPositionToInitial();
			}
		}
	}
}

Player* RugbyScene::GetSafePassTarget(float demarcatedY, int disthasball)
{
	int olddist = disthasball;
	Player* playerHasBall = m_ball->GetPlayer();
	if (!playerHasBall)
		return nullptr;

	int equipe = GetBallTeam();
	if (equipe == -1)
		return nullptr;

	Player* bestTarget = nullptr;
	Player* bestnewTarget = nullptr;

	for (Player* mate : m_equipes[equipe])
	{
		if (mate == playerHasBall) {
			continue;
		}

		if (!isBehindBallPlayer(mate)) {
			continue;
		}

		if (!playerHasBall->InZone( mate, playerHasBall->GetDangerZone(), playerHasBall->GetPosition())) {
			continue;
		}

		float dist = GetDistance(
			playerHasBall->GetPosition(),
			mate->GetPosition());

		sf::Vector2f posA = playerHasBall->GetPosition();
		sf::Vector2f posB = mate->GetPosition();
		sf::Vector2f mid{
			(posA.x + posB.x) / 2.f,
			(posA.y + posB.y) / 2.f
		};

		float radiusZone = dist / 2.f - playerHasBall->GetRadius();


		
		bool enemyInZone = false;
		int enemyTeam = 1 - equipe;

		for (Player* enemy : m_equipes[enemyTeam]) {
			float dEnemy = GetDistance(enemy->GetPosition(), mid);

			if (dEnemy < radiusZone + enemy->GetRadius()) {
				enemyInZone = true;
				if (IsDebug()) {
					Debug::DrawCircle( enemy->GetPosition().x, enemy->GetPosition().y, enemy->GetRadius(), sf::Color::Red );

				}
			}
		}

		if (IsDebug()) {
			Debug::DrawCircle(mid.x,mid.y,radiusZone,enemyInZone ? sf::Color::Magenta : sf::Color::Green);
		}

		if (!enemyInZone)
		{
			bestTarget = mate;
		}

		if (bestTarget == nullptr)
		{
			continue;
		}

		float targetY = bestTarget->GetPosition().y;
		float newdist;

		if (targetY < demarcatedY)
		{
			newdist = demarcatedY - targetY;
		}
		else
		{
			newdist = targetY - demarcatedY;
		}

		if (newdist < olddist)
		{
			olddist = newdist;
			bestnewTarget = bestTarget;
		}
	}

	return bestnewTarget;
}

bool RugbyScene::isBehindBallPlayer(Player* player) {
	int equipe = m_ball->GetPlayer()->GetTeam();
	Player* hasBallPlayer = m_ball->GetPlayer();

	if (equipe == 0) {
		if (player->GetPosition().x > hasBallPlayer->GetPosition().x) {
			return false;
		}
	}
	else if (equipe == 1) {
		if (player->GetPosition().x < hasBallPlayer->GetPosition().x) {
			return false;
		}
	}
	return true;
}

int RugbyScene::GetBallTeam() {
	int equipe = -1;
	Player* hasBallPlayer = m_ball->GetPlayer();

	if (hasBallPlayer == nullptr) {
		return -1;
	}

	if (hasBallPlayer->IsTag(1)) {
		equipe = 0;
	}

	else if (hasBallPlayer->IsTag(2)) {
		equipe = 1;
	}

	return equipe;
}


	

Player* RugbyScene::GetClosestMate()
{
	int smallerDist = 2000;
	int currentDist = 0;
	int equipe = GetBallTeam();
	Player* hasBallPlayer = m_ball->GetPlayer();
	if (hasBallPlayer == nullptr) {
		return nullptr;
	}
	Player* closestEnemy = nullptr;
	
	if (m_equipes[equipe].empty() == false) {


		for (Player* player : m_equipes[equipe]) {
			if (player == hasBallPlayer) {
				continue;
			}
			
			if (isBehindBallPlayer(player) == false) {
				continue;
			}

			currentDist = GetDistance(hasBallPlayer->GetPosition(), player->GetPosition());
			if (currentDist < smallerDist) {
				smallerDist = currentDist;
				closestEnemy = player;
			}
		}
	}
	return closestEnemy;
}




void RugbyScene::GoToDemarcated(float* demarcatedY, float* ennemycloseX, float* ennemyfarX) {
	Player* playerHasBall = m_ball->GetPlayer();
	int enemyTeam = -1;
	std::vector<int> posEnemyY;
	std::vector<int> posEnemyX;
	float demarcatedy = playerHasBall->GetPosition().y;

	if (playerHasBall->GetTeam() == 0) {
		enemyTeam = 1;
	}
	else if (playerHasBall->GetTeam() == 1) {
		enemyTeam = 0;
	}
	
	for (int i = 0; i < 5; i++) {
		if (enemyTeam == 1)
		{
			if (m_equipes[enemyTeam][i]->GetPosition().x > playerHasBall->GetPosition().x)
			{
				posEnemyY.push_back(m_equipes[enemyTeam][i]->GetPosition().y);
				posEnemyX.push_back(m_equipes[enemyTeam][i]->GetPosition().x);
			}
		}
		else
		{
			if (m_equipes[enemyTeam][i]->GetPosition().x < playerHasBall->GetPosition().x)
			{
				posEnemyY.push_back(m_equipes[enemyTeam][i]->GetPosition().y);
				posEnemyX.push_back(m_equipes[enemyTeam][i]->GetPosition().x);
			}
		}
	}

	sortTable(posEnemyY);

	int posY1 = 0;
	int posY2 = 0;
	float posX_prox = 0;
	float posX_far = 0;
	int dist;
	float greatestDistance = 0;

	if (posEnemyY.size() == NULL)
	{
		return;
	}

	else if (posEnemyY.size() >= 1)
	{
		posY2 = posEnemyY[0];
		posX_prox = posEnemyX[0];
		posX_far = posEnemyX[0];
		greatestDistance = posEnemyY[0];
	}

	for (int i = posEnemyY.size() - 1; i > 0; i--) {
		dist = posEnemyY[i] - posEnemyY[i - 1];
		if (dist > greatestDistance) {
			greatestDistance = dist;
			posY1 = posEnemyY[i - 1];
			posY2 = posEnemyY[i];
			posX_prox = posEnemyX[i];
			posX_far = posEnemyX[i - 1];
			if (enemyTeam == 1)
			{
				if (posX_prox > posEnemyX[i - 1])
				{
					posX_prox = posEnemyX[i - 1];
					posX_far = posEnemyX[i];
				}
			}
			else
			{
				if (posX_prox < posEnemyX[i - 1])
				{
					posX_prox = posEnemyX[i - 1];
					posX_far = posEnemyX[i];
				}
			}
		}
	}
	dist = GetWindowHeight() - posEnemyY[posEnemyY.size() - 1];
	if (dist > greatestDistance) {
		greatestDistance = dist;
		posY1 = posEnemyY[posEnemyY.size() - 1];
		posY2 = GetWindowHeight();
		posX_prox = posEnemyX[posEnemyY.size() - 1];
		posX_far = posEnemyX[posEnemyY.size() - 1];
	}

	demarcatedy = posY1 + greatestDistance / 2;
	*demarcatedY = demarcatedy;
	*ennemycloseX = posX_prox;
	*ennemyfarX = posX_far;
}

std::vector<Player*> RugbyScene::GetPlayersInTeam(int team) {
	std::vector<Player*> players;
	for (Player* player : m_equipes[team]) {
		players.push_back(player);
	}
	return players;
}

void RugbyScene::PassMateDemarcated(float demarcatedY)
{
	Player* playerHasBall = m_ball->GetPlayer();
	int enemyTeam = playerHasBall->GetEnemyTeam();
	float meY = playerHasBall->GetPosition().y;
	float dist;

	if (playerHasBall == nullptr)
	{
		return;
	}

	if (meY < demarcatedY)
	{
		dist = demarcatedY - meY;
	}
	else
	{
		dist = meY - demarcatedY;
	}

	playerHasBall->Pass(GetSafePassTarget(demarcatedY, dist));

}




float GetDistance(float x1, float y1, float x2, float y2)
{
	float distanceX = (x1 - x2) * (x1 - x2);
	float distanceY = (y1 - y2) * (y1 - y2);
	float distance = sqrt(distanceX + distanceY);

	return distance;
}

float GetDistance(sf::Vector2f pos1, sf::Vector2f pos2)
{
	return GetDistance(pos1.x, pos1.y, pos2.x, pos2.y);
}