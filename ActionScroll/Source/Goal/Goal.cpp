#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "Goal.h"



//ƒS[ƒ‹‚Ì‰Šú‰»
int InitGoal(DATA* data)
{
	data->goal.goalX = 4960;
	data->goal.goalY = SCREEN_HEIGHT - 32 * 2;

	data->goal.isReached = false;

	return 0;
}

//ƒS[ƒ‹‚Ì•`‰æ
int DrawGoal(DATA* data)
{
	int x = data->goal.goalX;
	int y = data->goal.goalY;

	

	return 0;
}
