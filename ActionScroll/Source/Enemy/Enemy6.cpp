#include "DxLib.h"
#include <math.h>
#include "../GameSetting/GameSetting.h"
#include "../Data/Data.h"
#include "Enemy.h"
#include "Enemy6.h"
#include "../Player/Player.h"
#include "../Map/Map.h"
#include "../Zanki/Zanki.h"

//プレイヤーの初期化処理
int InitEnemy6(DATA* data)
{

	data->enemy6.enemyX = ENEMY_POS_X + 1000 + 800 + 700; //敵のx座標
	data->enemy6.enemyY = ENEMY_POS_Y; //敵のy座標
	UpdateEnemyEdge6(data);
	data->enemy6.speed = ENEMY_MOVE; //敵のスピード
	data->enemy6.downSpeed = 0.0f;
	data->enemy6.isActive = true; //生きているか
	data->enemy6.isJump = false; //ジャンプフラグ
	data->enemy6.isMovingRight = true; //右に移動する
	//メモリのロード
	data->enemy6.enemyHandle = LoadGraph("Source/Resource/character_monster_slime_green.png");

	return 0;
}

//敵の処理内容
int UpdateEnemy6(DATA* data)
{
	float moveX = 0.0f;

	moveX = EnemyWalk6(data);

	data->enemy6.enemyX += MoveEnemy6Horizontal(data, moveX); //横移動

	UpdateEnemyEdge6(data); //敵の4辺の更新



	return 0;

}

//5体目の敵の4辺の更新
int UpdateEnemyEdge6(DATA* data)
{
	data->enemy6.edge.top = data->enemy6.enemyY - 32 * 0.5f;
	data->enemy6.edge.bottom = data->enemy6.enemyY + 32 * 0.5f;
	data->enemy6.edge.left = data->enemy6.enemyX - 32 * 0.5f;
	data->enemy6.edge.right = data->enemy6.enemyX + 32 * 0.5f;

	return 0;
}

//歩く処理
float EnemyWalk6(DATA* data)
{
	//移動用の一時変数
	float move = 0.0f;

	//右移動
	if (data->enemy6.isMovingRight)
	{
		move = data->enemy6.speed;
	}
	//左移動
	else
	{
		move = -data->enemy6.speed;
	}

	//data->enemy.enemyX += move;

	return move;
}

//敵の描画
int DrawEnemy6(DATA* data)
{
	int x = data->enemy6.enemyX;
	int y = data->enemy6.enemyY;

	//生きている場合は描画する
	if (data->enemy6.isActive)
	{
		DrawGraph(x - data->map.scroll, y, data->enemy6.enemyHandle, true);
	}

	return 0;
}

//画像ファイルの削除
int DeleteEnemy6(DATA* data)
{
	DeleteGraph(data->enemy6.enemyHandle);

	return 0;
}
//敵の横移動
float MoveEnemy6Horizontal(DATA* data, float moveX)
{
	//移動量の一時変数
	float move = moveX;

	//右移動
	if (data->enemy6.isMovingRight)
	{
		//ブロックと接触していた場合の移動量の補正
		if (CheckMapHitHoriZontal(data->enemy6.edge, moveX) == HitResult::Left)
		{
			//ブロックの左辺の座標
			float blockLeft = (float)((int)(data->enemy6.edge.right + moveX) / 32) * 32;

			//ブロックの左辺から1ピクセル左の位置とプレイヤーの右辺が一致するように移動量を計算
			move = blockLeft - data->enemy6.edge.right - 1.0f;

			data->enemy6.isMovingRight = false;
		}
	}
	//左移動
	else
	{
		//左端に当たったら右に移動
		if (data->enemy6.enemyX <= 0)
		{
			move = 0;
			data->enemy6.isMovingRight = true;
		}

		if (CheckMapHitHoriZontal(data->enemy6.edge, moveX) == HitResult::Right)
		{

			//ブロックの右辺の座標
			float blockRight = (float)((int)(data->enemy6.edge.left + moveX) / 32 + 1) * 32;
			//ブロックの右辺から1ピクセル右の位置とプレイヤーの左辺が一致するように移動量を計算
			move = blockRight - data->enemy6.edge.left + 1.0f;

			data->enemy6.isMovingRight = true;
		}
	}
	return move;
}
