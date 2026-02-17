#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "PipeEnemy.h"

//パックンフラワーの初期化
int InitPipeEnemy(DATA* data)
{
	for (int i = 0; i < 2; i++)
	{
		data->pipeEnemy[i].enemyX = 580 + (i * 32 * 16); //x座標(間隔を開けて)
		data->pipeEnemy[i].enemyY = SCREEN_HEIGHT - 32 * 2; //y座標
		data->pipeEnemy[i].speed = MOVE;
		data->pipeEnemy[i].enemyHandle = LoadGraph("Source/Resource/パックンフラワー.png");
		data->pipeEnemy[i].enemy2Handle = LoadGraph("Source/Resource/パックンフラワー(2).png");
		data->pipeEnemy[i].isInPipe = false; //土管の中にいる状態
		data->pipeEnemy[i].pipeY = SCREEN_HEIGHT - 32 * 2;
		data->pipeEnemy[i].animationTimer = 0; //アニメーションタイマー
	}
	return 0;
}

//パックンフラワーの処理内容
int UpdatePipeEnemy(DATA* data)
{

	for (int i = 0; i < 2; i++)
	{
		data->pipeEnemy[i].enemyY -= data->pipeEnemy[i].speed;

		if (data->pipeEnemy[i].enemyY == SCREEN_HEIGHT - 32 * 4)
		{
			data->pipeEnemy[i].speed = 0;
		}

		data->pipeEnemy[i].animationTimer++;
		if (data->pipeEnemy[i].animationTimer > 10)
		{
			data->pipeEnemy[i].animationTimer = 0;
		}
	}
	return 0;
}

//パックンフラワーの描画
int DrawPipeEnemy(DATA* data)
{

	for (int i = 0; i < 2; i++)
	{
		//一時変数
		float x = data->pipeEnemy[i].enemyX;
		float y = data->pipeEnemy[i].enemyY;

		if (data->pipeEnemy[i].animationTimer < 5)
		{
			DrawGraph(x - data->map.scroll, y, data->pipeEnemy[i].enemyHandle, true);
		}
		else
		{
			DrawGraph(x - data->map.scroll, y, data->pipeEnemy[i].enemy2Handle, true);
		}
	}
	return 0;
}

//画像の削除
int DeletePipeEnemy(DATA* data)
{

	for (int i = 0; i < 2; i++)
	{
		DeleteGraph(data->pipeEnemy[i].enemyHandle);
		DeleteGraph(data->pipeEnemy[i].enemy2Handle);
	}
	return 0;
}