#include "Player.h"
#include "Ball.h"
#include <iostream>
#include "Debug.h"
#include "RugbyScene.h"
#include "DefendingCondition.h"
#include "AttackingCondition.h"
#include "AttackingPlayerState.h"
#include "DefendingPlayerState.h"
#include "BallPlayerState.h"
#include "WaitingPassPlayerState.h"


void Player::OnInitialize() {
	
	mSpeed = NombreAleatoire(90, 110);
	//ATTACKING
	{
		AttackingPlayerState* attacking = new AttackingPlayerState();
		m_stateMachine.AddState(attacking);

		//->Defending
		{
			Transition<Player>* t = m_stateMachine.AddTransition((int)State::Attacking, (int)State::Defending);
			t->AddCondition(new DefendingCondition());
		}
	}

	
	
	{
		m_stateMachine.AddState(new IdlePlayerState());

		//->Defending
		{
			Transition<Player>* t = m_stateMachine.AddTransition((int)State::Idle, (int)State::Defending);
			t->AddCondition(new DefendingCondition());
		}

		//->Attacking
		{
			Transition<Player>* t = m_stateMachine.AddTransition((int)State::Idle, (int)State::Attacking);
			t->AddCondition(new AttackingCondition());
		}
	}

	//WAITING
	{
		WaitingPassPlayerState* waiting = new WaitingPassPlayerState();
		waiting->m_delay = 1.f;
		m_stateMachine.AddState(waiting);
	}
	
	//HASBALL
	{
		BallPlayerState* ball = new BallPlayerState();
		m_stateMachine.AddState(ball);
	}


	//DEFENDING
	{
		DefendingPlayerState* defending = new DefendingPlayerState();
		m_stateMachine.AddState(defending);

		//->Attacking
		{
			Transition<Player>* t = m_stateMachine.AddTransition((int)State::Defending, (int)State::Attacking);
			t->AddCondition(new AttackingCondition());
		}
	}


}


void Player::InitializePos()
{
	m_initialX = GetPosition().x;
	m_initialY = GetPosition().y;

	if (m_initialY < 720 / 2)
	{
		m_lane = 1;
	}
	else if (m_initialY == 720 / 2)
	{
		m_lane = 2;
	}
	else
	{
		m_lane = 3;
	}
}


void Player::SetPositionToInitial() {
	SetPosition(m_initialX, m_initialY);
}

void Player::OnCollision(Entity* entity)
{

	if (Player* other = dynamic_cast<Player*>(entity))
	{
		RugbyScene* scene = GetScene<RugbyScene>();
		Ball* ball = scene->GetBall();

		if (ball->GetPlayer() != this)
			return;

		if (other->m_timer > 0) {
			return;
		}
		if (m_timer > 0) {
			return;
		}
		if (m_stateMachine.GetState() == (int)State::WaitingPass) {
			return;
		}


		m_timer = m_timerToGetBall;
		m_stateMachine.TryTransitionTo(this, (int)State::Defending);
		other->m_stateMachine.TryTransitionTo(other, (int)State::WaitingPass);
		ball->SetPlayer(other);

		return;
	}

	if (Ball* d = dynamic_cast<Ball*>(entity); d != nullptr){
		
		if (m_stateMachine.GetState() == (int)Player::State::HasBall) {
			return;
		}
			
			
		if(m_stateMachine.GetState() == (int)Player::State::WaitingPass){
			return;
		}

		if (m_timer > 0) { 
			return; 
		}

		d->SetPlayer(this);
		m_stateMachine.TryTransitionTo(this, (int)Player::State::WaitingPass);
		return;
	}
}

bool Player::InZone(Player* other, int zoneRadius, float centerX, float centerY) const
{
	sf::Vector2f pos{ centerX, centerY };
	sf::Vector2f distance = pos - other->GetPosition(0.5f, 0.5f);

	float sqrLength = (distance.x * distance.x) + (distance.y * distance.y);

	float radius1 = zoneRadius;
	float radius2 = other->GetRadius();

	float sqrRadius = (radius1 + radius2) * (radius1 + radius2);
	return sqrLength < sqrRadius;
}

bool Player::InZone(Player* other, int zoneRadius, sf::Vector2f pos) const {
	return InZone(other, zoneRadius, pos.x, pos.y);
}


void Player::ChangeLeader()
{
	m_stateMachine.TryTransitionTo(this, (int)State::Defending);
}



const char* Player::StateToStr() const
{
	switch ((State)m_stateMachine.GetState())
	{
	case State::Idle:
		return "Idle";
	case State::HasBall:
		return "Ball";
	case State::WaitingPass:
		return "Waiting";
	case State::Defending:
		return "Defending";
	case State::Attacking:
		return "Attacking";
	}
}

void Player::OnUpdate() {
	sf::Vector2f pos = GetPosition();
	RugbyScene* scene = GetScene<RugbyScene>();

	if (scene->IsShowText()) {
			std::string state = StateToStr();
			Debug::DrawText(pos.x - state.length() * 5, pos.y - 50, StateToStr(), 0.1f, 0.1f, sf::Color::White, 20);
			Debug::DrawText(pos.x, pos.y, std::to_string((int)mSpeed), sf::Color::White, 20);
	}
	
	m_stateMachine.Update(this, GetDeltaTime());

	if (m_timer <= 0) {
		return; 
	}
	m_timer -= GetDeltaTime();

}

void Player::Pass(Player* player)
{
	if (m_stateMachine.GetState() == (int)State::WaitingPass) {
		return;
	}
	RugbyScene* scene = GetScene<RugbyScene>();
	Ball* ball = scene->GetBall();

	if (player)
	{
		ball->GoToPosition(player->GetPosition().x, player->GetPosition().y, 500);
		ball->SetPlayer(nullptr);
		m_timer = m_timerToGetBall;
		m_stateMachine.TryTransitionTo(this, (int)State::Attacking);
	}
}

void Player::Pass()
{
	RugbyScene* scene = GetScene<RugbyScene>();
	int ball_x = scene->GetBall()->GetPosition().x;
	float demarcatedY = 0;
	float ennemycloseX = 0;
	float ennemyfarX = 0;
	scene->GoToDemarcated(&demarcatedY, &ennemycloseX, &ennemyfarX);
	scene->PassMateDemarcated(demarcatedY);
}


int Player::GetTeam() {
	return (IsTag(1)) ? 0 : 1;
}

int Player::GetEnemyTeam() {
	return (IsTag(1)) ? 1 : 0;
}


void Player::SetIsBall()
{
	RugbyScene* scene = GetScene<RugbyScene>();
	int ball_x = scene->GetBall()->GetPosition().x;

	float demarcatedY = 0;
	float ennemycloseX = 0;
	float ennemyfarX = 0;
	scene->GoToDemarcated(&demarcatedY, &ennemycloseX, &ennemyfarX);
	scene->PassMateDemarcated(demarcatedY);

	float posX = 0;
	float addX = 0;

	if (IsTag(1))
	{
		addX = ennemycloseX - GetPosition().x;
		posX = GetPosition().x + addX;
		if (ennemycloseX == 0 && ennemyfarX == 0)
		{
			GoToPosition(1280, GetPosition().y);
		}
		else
		{
			GoToPosition(/*posX*/1280, demarcatedY);
		}
	}
	else
	{
		addX = GetPosition().x - ennemycloseX;
		posX = GetPosition().x - addX;
		if (ennemycloseX == 0 && ennemyfarX == 0)
		{
			GoToPosition(0, GetPosition().y);
		}
		else
		{
			GoToPosition(/*posX*/0, demarcatedY);
		}
	}
}



bool Player::AttackingOrDefending()
{
	RugbyScene* scene = GetScene<RugbyScene>();
	if (IsTag(1))
	{
		if (scene->GetBallTeam() == 0)
			return 1;
		else if (scene->GetBallTeam() == 1)
			return 0;
	}
	else if (IsTag(2))
	{
		if (scene->GetBallTeam() == 1)
			return 1;
		else if (scene->GetBallTeam() == 0)
			return 0;
	}

	return 1;
}




void IdlePlayerState::Start(Player* player)
{

}

void IdlePlayerState::Update(Player* player, float dt)
{
}

void IdlePlayerState::End(Player* player)
{
	

}