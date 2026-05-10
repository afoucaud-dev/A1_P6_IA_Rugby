#pragma once
#include "Condition.h"
class Player;

class DefendingCondition : public Condition<Player>
{
public:
	bool Test(Player* player) override;
};