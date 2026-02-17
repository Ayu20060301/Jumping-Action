#include "DxLib.h"
#include <math.h>
#include "../GameSetting/GameSetting.h"
#include "../Data/Data.h"
#include "Enemy.h"
#include "Enemy4.h"
#include "../Player/Player.h"
#include "../Map/Map.h"
#include "../Zanki/Zanki.h"

//プレイヤーの初期化処理
int InitEnemy4(DATA* data)
{

	data->enemy4.enemyX = 4500; //敵のx座標
	data->enemy4.enemyY = ENEMY_POS_Y; //敵のy座標
	UpdateEnemyEdge4(data);
	data->enemy4.speed = ENEMY_MOVE; //敵のスピード
	data->enemy4.downSpeed = 0.0f;
	data->enemy4.isActive = true; //生きているか
	data->enemy4.isJump = false; //ジャンプフラグ
	data->enemy4.isMovingRight = true; //右に移動する
	//メモリのロード
	data->enemy4.enemyHandle = LoadGraph("Source/Resource/character_monster_slime_green.png");

	return 0;
}

//敵の処理内容
int UpdateEnemy4(DATA* data)
{
	float moveX = 0.0f;

	moveX = EnemyWalk4(data);

	data->enemy4.enemyX += MoveEnemy4Horizontal(data, moveX); //横移動

	UpdateEnemyEdge4(data); //敵の4辺の更新



	return 0;

}

//2体目の敵の4辺の更新
int UpdateEnemyEdge4(DATA* data)
{
	data->enemy4.edge.top = data->enemy4.enemyY - 32 * 0.5f;
	data->enemy4.edge.bottom = data->enemy4.enemyY + 32 * 0.5f;
	data->enemy4.edge.left = data->enemy4.enemyX - 32 * 0.5f;
	data->enemy4.edge.right = data->enemy4.enemyX + 32 * 0.5f;

	return 0;
}

//歩く処理
float EnemyWalk4(DATA* data)
{
	//移動用の一時変数
	float move = 0.0f;

	//右移動
	if (data->enemy4.isMovingRight)
	{
		move = data->enemy4.speed;
	}
	//左移動
	else
	{
		move = -data->enemy4.speed;
	}

	//data->enemy.enemyX += move;

	return move;
}

//敵の描画
int DrawEnemy4(DATA* data)
{
	int x = data->enemy4.enemyX;
	int y = data->enemy4.enemyY;

	//生きている場合は描画する
	if (data->enemy4.isActive)
	{
		DrawGraph(x - data->map.scroll, y, data->enemy4.enemyHandle, true);
	}

	return 0;
}

//画像ファイルの削除
int DeleteEnemy4(DATA* data)
{
	DeleteGraph(data->enemy4.enemyHandle);

	return 0;
}
//敵の横移動
float MoveEnemy4Horizontal(DATA* data, float moveX)
{
	//移動量の一時変数
	float move = moveX;

	//右移動
	if (data->enemy4.isMovingRight)
	{
		//ブロックと接触していた場合の移動量の補正
		if (CheckMapHitHoriZontal(data->enemy4.edge, moveX) == HitResult::Left)
		{
			//ブロックの左辺の座標
			float blockLeft = (float)((int)(data->enemy4.edge.right + moveX) / 32) * 32;

			//ブロックの左辺から1ピクセル左の位置とプレイヤーの右辺が一致するように移動量を計算
			move = blockLeft - data->enemy4.edge.right - 1.0f;

			data->enemy4.isMovingRight = false;
		}
	}
	//左移動
	else
	{
		//左端に当たったら右に移動
		if (data->enemy4.enemyX <= 0)
		{
			move = 0;
			data->enemy4.isMovingRight = true;
		}

		if (CheckMapHitHoriZontal(data->enemy4.edge, moveX) == HitResult::Right)
		{

			//ブロックの右辺の座標
			float blockRight = (float)((int)(data->enemy4.edge.left + moveX) / 32 + 1) * 32;
			//ブロックの右辺から1ピクセル右の位置とプレイヤーの左辺が一致するように移動量を計算
			move = blockRight - data->enemy4.edge.left + 1.0f;

			data->enemy4.isMovingRight = true;
		}
	}
	return move;
}



