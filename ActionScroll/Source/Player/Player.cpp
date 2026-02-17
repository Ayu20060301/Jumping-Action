//ヘッダー
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "../Scene/Scene.h"
#include "../Key/checkKey.h"
#include "../Data/Data.h"
#include "../Map/Map.h"
#include "Player.h"
#include "../Enemy/Enemy.h"
#include "../Zanki/Zanki.h"

//プレイヤーの初期化処理
int InitPlayer(DATA* data)
{
	data->player.playerX = PLAYER_POS_X; //プレイヤーのx座標
	data->player.playerY = PLAYER_POS_Y; //プレイヤーのy座標
	UpdatePlayerEdge(data);   //プレイヤーの4辺の座標
	data->player.speed = PLAYER_MOVE; //プレイヤーのスピード
	data->player.downSpeed = 0.0f;
	data->player.isJump = false; //ジャンプフラグ
	data->player.isFalling = false; //落下フラグ
	data->player.isBlinking = false;  //はじめは点滅しない
	data->player.blinkTimer = 0; //点滅時間のカウントは0
	data->player.blinkDuration = 60; //点滅時間を60フレームに設定
	data->player.walkTimer = 0; //歩行アニメーションタイマー
	//メモリのロード
	data->player.image = LoadGraph("Source/Resource/player1R_3 (1).png");
	data->player.image2 = LoadGraph("Source/Resource/player1R_0.png");

	//オーディオ
	data->player.jumpSound = LoadSoundMem("Source/AudioSource/ニュッ2 (1).mp3");
	return 0;
}

//入力処理
int InputPlayer(DATA* data)
{
	data->player.input = GetJoypadInputState(DX_INPUT_KEY_PAD1); //キー入力とパッド入力
	return 0;
}

//プレイヤーの処理内容
int UpdatePlayer(DATA* data)
{
	//移動量用の一時変数
	float moveX = 0;
	float moveY = 0;

	moveX = Walk(data);
	//上下の移動量分の毎フレーム加算
	data->player.downSpeed += (Jump(data) + Fall(data));
	//最終的な上下の移動量を入れる
	moveY = data->player.downSpeed;

	data->player.playerX += MovePlayerHorizontal(data, moveX);
	data->player.playerY += MovePlayerVertical(data, moveY);


	UpdatePlayerEdge(data); //プレイヤーの4辺の更新

	//敵とプレイヤーの衝突判定
	CheckHit(data);
	//接地判定
	Ground(data);
	//横スクロール
	data->map.scroll = GetPlayerMapHorizontal(data);

	//左端に当たらない処理
	if (data->player.playerX < 0)
	{
		data->player.playerX = 0;
	}

	//プレイヤーの点滅時間を減少
	if (data->player.isBlinking)
	{
		data->player.blinkTimer--;
		if (data->player.blinkTimer <= 0)
		{
			data->player.isBlinking = false;
		}
	}

	//歩行アニメーションのタイマー更新
	if (moveX != 0.0f)
	{
		data->player.walkTimer++;
		if (data->player.walkTimer > 10)
		{
			data->player.walkTimer = 0; //タイマーリセット
		}
	}

	return 0;
	
}

//プレイヤーの4辺の更新
int UpdatePlayerEdge(DATA* data)
{
	
	data->player.edge.top = data->player.playerY - 32 * 0.1f;
	data->player.edge.bottom = data->player.playerY + 32;
	data->player.edge.left = data->player.playerX - 32 * 0.05f;
	data->player.edge.right = data->player.playerX + 32 * 0.8f;
	return 0;
}

//プレイヤーと敵の衝突判定
int CheckHit(DATA* data)
{
	
		//一体目の敵の左辺上辺右辺下辺の座標
		float hitEnemyTop = data->enemy.enemyY - 32 * 0.1f;
		float hitEnemyBottom = data->enemy.enemyY + 32;
		float hitEnemyLeft = data->enemy.enemyX - 32 * 0.05f;
		float hitEnemyRight = data->enemy.enemyX + 32 * 0.8f;

		//プレイヤーの左辺上辺右辺下辺の座標
		float hitPlayerTop = data->player.playerY - 32 * 0.1f;
		float hitPlayerBottom = data->player.playerY + 32;
		float hitPlayerLeft = data->player.playerX - 32 * 0.05f;
		float hitPlayerRight = data->player.playerX + 32 * 0.8f;

		//プレイヤーが点滅している場合は衝突判定をスキップ
		if (data->player.isBlinking && data->player.blinkTimer > 0)
		{
			//点滅中は残機が減らない
			return 0;
		}
		if (hitPlayerLeft < hitEnemyRight &&
			hitPlayerRight >= hitEnemyLeft &&
			hitPlayerBottom >= hitEnemyTop &&
			hitPlayerTop < hitEnemyBottom)
		{
			//点滅開始
			data->player.isBlinking = true;
			data->player.blinkTimer = data->player.blinkDuration;


			//点滅中でない場合残機を減らす
			if (data->player.isBlinking)
			{
				UpdateZanki(data); //残機を減らす
			}

			//data->player.playerX = PLAYER_POS_X;

			if (hitPlayerBottom >= hitEnemyTop)
			{
				//data->enemy.isActive = false;
			}

		}

		//２体目の敵の左辺上辺右辺下辺の座標
		float hitEnemy2Top = data->enemy2.enemyY - 32 * 0.1f;
		float hitEnemy2Bottom = data->enemy2.enemyY + 32;
		float hitEnemy2Left = data->enemy2.enemyX - 32 * 0.05f;
		float hitEnemy2Right = data->enemy2.enemyX + 32 * 0.8f;
	
		if (hitPlayerLeft < hitEnemy2Right &&
			hitPlayerRight >= hitEnemy2Left &&
			hitPlayerBottom >= hitEnemy2Top &&
			hitPlayerTop < hitEnemy2Bottom)
		{
			//点滅開始
			data->player.isBlinking = true;
			data->player.blinkTimer = data->player.blinkDuration;

			//点滅中でない場合残機を減らす
			if (data->player.isBlinking)
			{
				UpdateZanki(data); //残機を減らす
			}

			//data->player.playerX = PLAYER_POS_X;

			if (hitPlayerBottom >= hitEnemy2Top)
			{
				//data->enemy.isActive = false;
			}

		}
		
		//3体目の敵の左辺上辺右辺下辺の座標
		float hitEnemy3Top = data->enemy3.enemyY - 32 * 0.1f;
		float hitEnemy3Bottom = data->enemy3.enemyY + 32;
		float hitEnemy3Left = data->enemy3.enemyX - 32 * 0.05f;
		float hitEnemy3Right = data->enemy3.enemyX + 32 * 0.8f;


		if (hitPlayerLeft < hitEnemy3Right &&
			hitPlayerRight >= hitEnemy3Left &&
			hitPlayerBottom >= hitEnemy3Top &&
			hitPlayerTop < hitEnemy3Bottom)
		{
			//点滅開始
			data->player.isBlinking = true;
			data->player.blinkTimer = data->player.blinkDuration;


			//点滅中でない場合残機を減らす
			if (data->player.isBlinking)
			{
				UpdateZanki(data); //残機を減らす
			}

			//data->player.playerX = PLAYER_POS_X;

			if (hitPlayerBottom >= hitEnemy2Top)
			{
				//data->enemy.isActive = false;
			}

		}
		
		//4体目の敵の左辺上辺右辺下辺の座標
		float hitEnemy4Top = data->enemy4.enemyY - 32 * 0.1f;
		float hitEnemy4Bottom = data->enemy4.enemyY + 32;
		float hitEnemy4Left = data->enemy4.enemyX - 32 * 0.05f;
		float hitEnemy4Right = data->enemy4.enemyX + 32 * 0.8f;


		if (hitPlayerLeft < hitEnemy4Right &&
			hitPlayerRight >= hitEnemy4Left &&
			hitPlayerBottom >= hitEnemy4Top &&
			hitPlayerTop < hitEnemy4Bottom)
		{
			//点滅開始
			data->player.isBlinking = true;
			data->player.blinkTimer = data->player.blinkDuration;

			//点滅中でない場合残機を減らす
			if (data->player.isBlinking)
			{
				UpdateZanki(data); //残機を減らす
			}

			//data->player.playerX = PLAYER_POS_X;

			if (hitPlayerBottom >= hitEnemy2Top)
			{
				//data->enemy.isActive = false;
			}

		}

		//5体目の敵の左辺上辺右辺下辺の座標
		float hitEnemy5Top = data->enemy5.enemyY - 32 * 0.1f;
		float hitEnemy5Bottom = data->enemy5.enemyY + 32;
		float hitEnemy5Left = data->enemy5.enemyX - 32 * 0.05f;
		float hitEnemy5Right = data->enemy5.enemyX + 32 * 0.8f;


		if (hitPlayerLeft < hitEnemy5Right &&
			hitPlayerRight >= hitEnemy5Left &&
			hitPlayerBottom >= hitEnemy5Top &&
			hitPlayerTop < hitEnemy5Bottom)
		{
			//点滅開始
			data->player.isBlinking = true;
			data->player.blinkTimer = data->player.blinkDuration;


			//点滅中でない場合残機を減らす
			if (data->player.isBlinking)
			{
				UpdateZanki(data); //残機を減らす
			}

			//data->player.playerX = PLAYER_POS_X;

			if (hitPlayerBottom >= hitEnemy2Top)
			{
				//data->enemy.isActive = false;
			}

		}

		for (int i = 0; i < 2; i++)
		{
			//パックンフラワーの左辺上辺右辺下辺の座標
			float hitPipeEnemyTop = data->pipeEnemy[i].enemyY - 32 * 0.1f;
			float hitPipeEnemyBottom = data->pipeEnemy[i].enemyY + 32;
			float hitPipeEnemyLeft = data->pipeEnemy[i].enemyX - 32 * 0.05f;
			float hitPipeEnemyRight = data->pipeEnemy[i].enemyX + 32 * 0.8f;


			if (hitPlayerLeft < hitPipeEnemyRight &&
				hitPlayerRight >= hitPipeEnemyLeft &&
				hitPlayerBottom >= hitPipeEnemyTop &&
				hitPlayerTop < hitPipeEnemyBottom)
			{
				//点滅開始
				data->player.isBlinking = true;
				data->player.blinkTimer = data->player.blinkDuration;


				//点滅中でない場合残機を減らす
				if (data->player.isBlinking)
				{
					UpdateZanki(data); //残機を減らす
				}

				//data->player.playerX = PLAYER_POS_X;

				if (hitPlayerBottom >= hitEnemy2Top)
				{
					//data->enemy.isActive = false;
				}

			}
		}
	
	return 0;
}

//歩く処理
float Walk(DATA* data)
{

	//左右入力があった場合の移動量を設定
	float move = 0.0f;

	//---キー入力とパッド入力どっちも対応---

	//右に移動した場合の処理
	if (data->player.input & PAD_INPUT_RIGHT)
	{
		move = data->player.speed;
	}

	//左に移動した場合の処理
	if (data->player.input & PAD_INPUT_LEFT)
	{
		move = -data->player.speed;
	}
	
	return move;
}

//ジャンプ
float Jump(DATA* data)
{
	//地上でジャンプ入力があった場合上への初速度を設定
	float moveY = 0.0f;

	//地面についているときにSpaceキーもしくはAボタンを押した場合にジャンプする
	if (data->player.isJump == false && (data->player.input & PAD_INPUT_A) != 0 || data->player.isJump == false && (data->player.input & PAD_INPUT_10) != 0)
	{
		PlaySoundMem(data->player.jumpSound, DX_PLAYTYPE_BACK);
		moveY =  -JUMP_POWER;
		data->player.isJump = true; //ジャンプを開始する
	}
	
	return moveY;
}
//落下
float Fall(DATA* data)
{

	//重力用の一時変数
	float move = 0.0f;

	//ジャンプ中だったら重力が加算される
	if (data->player.isJump == true)
	{
		move = GRAVITY;
	}

	return move;
}
//接地判定
int Ground(DATA* data)
{

	//左下と右下がマップと接触しているか確認
	int hitLeftBottom = GetChipParam(data->player.edge.left, data->player.edge.bottom + 1.0f);
	int hitRightBottom = GetChipParam(data->player.edge.right, data->player.edge.bottom + 1.0f);

	//接触していなければ空中、接触していれば地面にいる
	if (hitLeftBottom == 0 && hitRightBottom == 0)
	{
		data->player.isJump = true;  //空中
	}

	else
	{
		data->player.isJump = false;   //地面に接触
	}
	

	
	return 0;

}
//プレイヤーの描画
int DrawPlayer(DATA* data)
{
	int x = data->player.playerX;
	int y = data->player.playerY;

	//点滅中は描画しない
	if (data->player.isBlinking && data->player.blinkTimer % 2 == 0)
	{
		return 0;
	}

	//左に移動する処理はプレイヤーの向きを変えて描画する
	if (data->player.input & PAD_INPUT_LEFT)
	{
		// 歩行アニメーションのタイミングに合わせて画像を切り替え
		if (data->player.walkTimer < 5) {
			DrawTurnGraph(x - data->map.scroll, y, data->player.image, true); // 歩きの画像
		}
		else {
			DrawTurnGraph(x - data->map.scroll, y, data->player.image2, true); // 静止時の画像
		}
	}
	// 右に移動する処理は向きを変えず描画する
	else
	{
		// 歩行アニメーションのタイミングに合わせて画像を切り替え
		if (data->player.walkTimer < 5) {
			DrawGraph(x - data->map.scroll, y, data->player.image, true); // 歩きの画像
		}
		else {
			DrawGraph(x - data->map.scroll, y, data->player.image2, true); // 静止時の画像
		}
	}

	
	return 0;
}

//画像ファイルの削除
int DeletePlayer(DATA* data)
{
	DeleteGraph(data->player.image);
	
	return 0;
}

int DeletePlayerSound(DATA* data)
{
	DeleteSoundMem(data->player.jumpSound);
	return 0;
}

//プレイヤーの横移動
float MovePlayerHorizontal(DATA* data, float moveX)
{
	//移動量の一時変数
	float move = moveX;

	//ブロックと接触していた場合の移動量の補正
	if (CheckMapHitHoriZontal(data->player.edge, moveX) == HitResult::Left)
	{
		//ブロックの左辺の座標
		float blockLeft = (float)((int)(data->player.edge.right + moveX) / 32) * 32;
		
		//ブロックの左辺から1ピクセル左の位置とプレイヤーの右辺が一致するように移動量を計算
		move = blockLeft - data->player.edge.right - 1.0f;
	}

	if (CheckMapHitHoriZontal(data->player.edge, moveX) == HitResult::Right)
	{
		//ブロックの右辺の座標
		float blockRight = (float)((int)(data->player.edge.left + moveX) / 32 + 1) * 32;
		//ブロックの右辺から1ピクセル右の位置とプレイヤーの左辺が一致するように移動量を計算
		move = blockRight - data->player.edge.left + 1.0f;
	}

	return move;
}

//プレイヤーの縦移動
float MovePlayerVertical(DATA* data, float moveY)
{
	//移動量の一時変数
	float move = moveY;

	//ブロックの上辺と当たるか
	if (CheckMapHitVertical(data->player.edge, moveY) == HitResult::Top)
	{
		//ブロックの上辺の座標を取得
		float mapBlockTop = (float)((int)(data->player.edge.bottom + moveY) / 32) * 32;

		move = mapBlockTop - data->player.edge.bottom - 1.0f;

		//落下速度を0にする
		data->player.downSpeed = 0.0f;
		//ジャンプ中か判定を切る
		data->player.isJump = false;
	}

	//ブロックの下辺と当たるか
	if (CheckMapHitVertical(data->player.edge, moveY) == HitResult::Bottom)
	{
		//ブロックの下辺の座標を取得
		float blockBottom = (float)((int)(data->player.edge.top + moveY) / 32 + 1) * 32;
		//ブロックの下辺から1ピクセル下の位置とプレイヤーの上辺の位置が一致するように移動量を計算
		move = blockBottom - data->player.edge.top + 1.0f;

		//落下速度を0にする
		data->player.downSpeed = 0;
		
		data->player.isJump = false;
	}
	return move;
}

int GetPlayerMapHorizontal(DATA* data)
{
	//プレイヤーの現在の座標
	int mapPlayerX = data->player.playerX;

	int scrollValue = mapPlayerX - SCROLL_MAX * 32;

	if (scrollValue > 0)
	{
		return scrollValue;
	}
	return 0;
}
