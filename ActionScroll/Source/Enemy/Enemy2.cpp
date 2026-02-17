#include "DxLib.h"
#include <math.h>
#include "../GameSetting/GameSetting.h"
#include "../Data/Data.h"
#include "Enemy.h"
#include "Enemy2.h"
#include "../Player/Player.h"
#include "../Map/Map.h"
#include "../Zanki/Zanki.h"

//プレイヤーの初期化処理
int InitEnemy2(DATA* data)
{

	data->enemy2.enemyX = ENEMY_POS_X + 700; //敵のx座標
	data->enemy2.enemyY = ENEMY_POS_Y; //敵のy座標
	UpdateEnemyEdge2(data);
	data->enemy2.speed = ENEMY_MOVE; //敵のスピード
	data->enemy2.downSpeed = 0.0f;
	data->enemy2.isActive = true; //生きているか
	data->enemy2.isJump = false; //ジャンプフラグ
	data->enemy2.isMovingRight = true; //右に移動する
	//メモリのロード
	data->enemy2.enemyHandle = LoadGraph("Source/Resource/character_monster_slime_green.png");

	return 0;
}

//敵の処理内容
int UpdateEnemy2(DATA* data)
{
	float moveX = 0.0f;

	moveX = EnemyWalk2(data);

	data->enemy2.enemyX += MoveEnemy2Horizontal(data, moveX); //横移動

	UpdateEnemyEdge2(data); //敵の4辺の更新
	


	return 0;

}

//2体目の敵の4辺の更新
int UpdateEnemyEdge2(DATA* data)
{
	data->enemy2.edge.top = data->enemy2.enemyY - 32 * 0.5;
	data->enemy2.edge.bottom = data->enemy2.enemyY + 32 * 0.5f;
	data->enemy2.edge.left = data->enemy2.enemyX - 32* 0.5f;
	data->enemy2.edge.right = data->enemy2.enemyX + 32 * 0.5f;

	return 0;
}

//歩く処理
float EnemyWalk2(DATA* data)
{
	//移動用の一時変数
	float move = 0.0f;

	//右移動
	if (data->enemy2.isMovingRight)
	{
		move = data->enemy2.speed;
	}
	//左移動
	else
	{
		move = -data->enemy2.speed;
	}

	//data->enemy.enemyX += move;

	return move;
}

//敵の描画
int DrawEnemy2(DATA* data)
{
	int x = data->enemy2.enemyX;
	int y = data->enemy2.enemyY;

	//生きている場合は描画する
	if (data->enemy2.isActive)
	{
		DrawGraph(x - data->map.scroll, y, data->enemy2.enemyHandle, true);
	}

	return 0;
}

//画像ファイルの削除
int DeleteEnemy2(DATA* data)
{
	DeleteGraph(data->enemy2.enemyHandle);

	return 0;
}
//敵の横移動
float MoveEnemy2Horizontal(DATA* data, float moveX)
{
	//移動量の一時変数
	float move = moveX;

	//右移動
	if (data->enemy2.isMovingRight)
	{
		//ブロックと接触していた場合の移動量の補正
		if (CheckMapHitHoriZontal(data->enemy2.edge, moveX) == HitResult::Left)
		{
			//ブロックの左辺の座標
			float blockLeft = (float)((int)(data->enemy2.edge.right + moveX) / 32 + 1) * 32;

			//ブロックの左辺から1ピクセル左の位置とプレイヤーの右辺が一致するように移動量を計算
			move = blockLeft - data->enemy2.edge.right - 1.0f;

			data->enemy2.isMovingRight = false;
		}
	}
	//左移動
	else
	{
		//左端に当たったら右に移動
		if (data->enemy2.enemyX <= 0)
		{
			move = 0;
			data->enemy2.isMovingRight = true;
		}

		if (CheckMapHitHoriZontal(data->enemy2.edge, moveX) == HitResult::Right)
		{

			//ブロックの右辺の座標
			float blockRight = (float)((int)(data->enemy2.edge.left + moveX) / 32 + 1) * 32;
			//ブロックの右辺から1ピクセル右の位置とプレイヤーの左辺が一致するように移動量を計算
			move = blockRight - data->enemy2.edge.left + 1.0f;

			data->enemy2.isMovingRight = true;
		}
	}
	return move;
}



