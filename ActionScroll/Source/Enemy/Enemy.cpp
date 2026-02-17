#include "DxLib.h"
#include <math.h>
#include "../GameSetting/GameSetting.h"
#include "../Data/Data.h"
#include "Enemy.h"
#include "../Player/Player.h"
#include "../Map/Map.h"
#include "../Zanki/Zanki.h"

//敵の初期化処理
int InitEnemy(DATA* data)
{
		data->enemy.enemyX = ENEMY_POS_X; //敵のx座標
		data->enemy.enemyY = ENEMY_POS_Y; //敵のy座標
		UpdateEnemyEdge(data);
		data->enemy.speed = ENEMY_MOVE; //敵のスピード
		data->enemy.downSpeed = 0.0f;
		data->enemy.isActive = true; //生きているか
		data->enemy.isJump = false; //ジャンプフラグ
		data->enemy.isMovingRight = true; //右に移動する
		//メモリのロード
		data->enemy.enemyHandle = LoadGraph("Source/Resource/character_monster_slime_green.png");
	
	return 0;
}

//敵の処理内容
int UpdateEnemy(DATA* data)
{
	    float moveX = 0.0f;

	    moveX = EnemyWalk(data);
		
		data->enemy.enemyX += MoveEnemyHorizontal(data, moveX); //横移動
		
		
 		
	return 0;

}

//敵の4辺の更新
int UpdateEnemyEdge(DATA* data)
{
		data->enemy.edge.top = data->enemy.enemyY - 32 * 0.5f;
		data->enemy.edge.bottom = data->enemy.enemyY + 32 * 0.5f;
		data->enemy.edge.left = data->enemy.enemyX - 32 * 0.5f;
		data->enemy.edge.right = data->enemy.enemyX + 32 * 0.5f;
	
	return 0;
}

//歩く処理
float EnemyWalk(DATA* data)
{
	//移動用の一時変数
	float move = 0.0f;

		//右移動
		if (data->enemy.isMovingRight)
		{
			move = data->enemy.speed;
		}
		//左移動
		else
		{
			move = -data->enemy.speed;
		}

		//data->enemy.enemyX += move;
	
	return move;
}


//敵の描画
int DrawEnemy(DATA* data)
{	
		int x = data->enemy.enemyX;
		int y = data->enemy.enemyY;

		//生きている場合は描画する
		if (data->enemy.isActive)
		{
			DrawGraph(x - data->map.scroll, y, data->enemy.enemyHandle, true);
		}
	
	return 0;
}

//画像ファイルの削除
int DeleteEnemy(DATA* data)
{
		DeleteGraph(data->enemy.enemyHandle);
	
	return 0;
}
//敵の横移動
float MoveEnemyHorizontal(DATA* data, float moveX)
 {
	//移動量の一時変数
	float move = moveX;

	//左端に当たらないようにする
	if (data->enemy.enemyX < 0)
	{
		data->enemy.isMovingRight = true;//当たったら右に移動する
		//moveX = data->enemy.speed;  // 右に移動するように即時変更
	}

	//右移動
	if (data->enemy.isMovingRight)
	{
		//ブロックと接触していた場合の移動量の補正
 	 	if (CheckMapHitHoriZontal(data->enemy.edge, moveX) == HitResult::Left)
		{
			
			//ブロックの左辺の座標
			float blockLeft = (float)((int)(data->enemy.edge.right + moveX) / 32) * 32;

			//ブロックの左辺から1ピクセル左の位置とプレイヤーの右辺が一致するように移動量を計算
			move = blockLeft - data->enemy.edge.right - 1.0f;

			move = 0;
			data->enemy.isMovingRight = false;
		}
	}
	//左移動
	else
	{
		
		if (CheckMapHitHoriZontal(data->enemy.edge, moveX) == HitResult::Right)
		{
			//ブロックの右辺の座標
			float blockRight = (float)((int)(data->enemy.edge.left + moveX) / 32 + 1) * 32;
			//ブロックの右辺から1ピクセル右の位置とプレイヤーの左辺が一致するように移動量を計算
			move = blockRight - data->enemy.edge.left + 1.0f;

			move = 0;
			data->enemy.isMovingRight = true;
		}
	}

	UpdateEnemyEdge(data);
	return move;
}

