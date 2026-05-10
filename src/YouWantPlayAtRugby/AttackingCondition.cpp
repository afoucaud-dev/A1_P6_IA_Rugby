#include "AttackingCondition.h"
#include "Player.h"

bool AttackingCondition::Test(Player* player)
{
	return player->AttackingOrDefending();
}