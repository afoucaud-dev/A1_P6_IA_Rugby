#pragma once
#include "Entity.h"
#include "StateMachine.h"
#include "StateBase.h"
class RugbyScene;

class Player : public Entity{

private:
	enum class State
	{
		Attacking,
		Idle,
		WaitingPass,
		HasBall,
		Defending,

		Count
	};

	StateMachine<Player> m_stateMachine;

	float m_PassZone = 60;
	float m_DangerZone = 200;
	float m_dangerCoef; 

	bool change = false;
	float m_timer = 0;
	float m_timerToGetBall= 1;
	int m_initialX = 0;
	int m_initialY = 0;
	int m_lane = 0;
	int m_toplane = 720 / 6 * 1.5;
	int m_midlane = 720 / 6 * 3;
	int m_botlane = 720 / 6 * 4.5;
public:
	friend class WaitingPassPlayerState;
	friend class BallPlayerState;
	friend class DefendingPlayerState;
	friend class AttackingPlayerState;

	friend class AttackingCondition;
	friend class DenfendingCondition;


	void OnInitialize() override;
	void InitializePos();
	void OnCollision(Entity* entity) override;
	const char* StateToStr() const;
	void OnUpdate() override;
	void Pass();
	void Pass(Player* player);
	int GetTeam();
	int GetEnemyTeam();
	void SetIsBall();
	bool AttackingOrDefending();
	void SetPositionToInitial();
	bool InZone(Player* other, int zoneRadius, float centerX, float centerY) const;
	bool InZone(Player* other, int zoneRadius, sf::Vector2f pos) const;
	int GetDangerZone() { return m_DangerZone; }
	int GetPassZone() { return m_PassZone; }
	void ChangeLeader();
};



class IdlePlayerState : public StateBase<Player> {
public:
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
	void End(Player* player) override;
};
