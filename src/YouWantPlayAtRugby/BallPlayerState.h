#pragma once

#include "StateBase.h"
class Player;

class BallPlayerState : public StateBase<Player> {
public:
	void Start(Player* player) override;
	void Update(Player* player, float dt) override;
	void End(Player* player) override;
	void SetIsBall(Player* player);
};