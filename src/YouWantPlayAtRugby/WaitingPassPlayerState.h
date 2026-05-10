#pragma once

#include "StateBase.h"
class Player;

class WaitingPassPlayerState : public StateBase<Player> {
public:
	float m_delay;

private:
	float m_timer;
public:
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
	void End(Player* player) override;
};