#pragma once

#include "StateBase.h"
class Player;

class DefendingPlayerState : public StateBase<Player> {
public:
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
	void End(Player* player) override;
	void SetDefending(Player* player);
	void DefendingOnBall(Player* player);
};