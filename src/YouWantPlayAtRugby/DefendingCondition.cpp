#include "DefendingCondition.h"
#include "Player.h"
bool DefendingCondition::Test(Player* player)
{
	return !player->AttackingOrDefending();
}