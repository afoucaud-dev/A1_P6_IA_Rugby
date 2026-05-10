#pragma once
#include "Condition.h"
class Player;

class AttackingCondition : public Condition<Player>
{
public:
	bool Test(Player* player) override;
};