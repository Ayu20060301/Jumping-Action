#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "../Key/CheckKey.h"
#include "../Scene/Scene.h"
#include "../Time/Time.h"
#include "../Data/Data.h"
#include "Frame.h"
#include "../BackGround/BackGround.h"
#include "../Player/Player.h"
#include "../Enemy/Enemy.h"
#include "../Enemy/Enemy2.h"
#include "../Enemy/Enemy3.h"
#include "../Enemy/Enemy4.h"
#include "../Enemy/Enemy5.h"
#include "../Enemy/Enemy6.h"
#include "../Enemy/PipeEnemy.h"
#include "../Map/Map.h"
#include "../Zanki/Zanki.h"
#include "../BackGround/BackGround.h"
#include "../Goal/Goal.h"

SCENE scene = TITLE;

//ループ処理
int GameLoop(void)
{

	DATA data; //DATA構造体の呼び出し
	
	Init(&data);//初期化処理

	//メインループ
	while (ProcessMessage() == 0)
	{
		int time = GetNowCount();

		int pad = GetJoypadInputState(DX_INPUT_PAD1);
		
		ClearDrawScreen(); //画面をクリアにする
		
		if (scene == TITLE)
		{
			DrawTitleScene(&data); //タイトル名の表示
			DrawMap(&data); //タイトル画面に出すマップ

			if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) { break; } //ESCキーを押したらループを抜ける
			//Enterキーを押すまたはパッドのBボタンを押すとゲームシーンに切り替わる
			if (CheckHitKey(KEY_INPUT_RETURN) || pad & PAD_INPUT_A)
			{
				scene = LOADING; //ゲーム開始ボタンを押したらロード画面に切り替わる
			}
		}
		else if (scene == LOADING)
		{
			DrawLoadingScene(&data); //ロード画面の描画

			//ロード画面を3秒表示したらゲームシーンへ
			static int loadingStartTime = 0;
			if (loadingStartTime == 0)
			{
				loadingStartTime = GetNowCount(); //ロード画面開始時の時刻を記録
			}

			//3秒後にゲームシーンに切り替わる
			if (GetNowCount() - loadingStartTime > 3000)
			{
				scene = GAME; //ゲームシーン
			}

		}
		else if (scene == GAME)
		{
			Input(&data);  //入力処理
			Update(&data); //処理内容
			Draw(&data); //描画処理

			DrawTime(&data); //時間の描画

			if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) { break; } //ESCキーを押したらループを抜ける
			
			WaitFrame(time);
		}
			
		else if (scene == LIMIT_TIME)
		{
			DrawlimitTimeScene(&data); //時間切れ画面の表示
			if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) { break; } //ESCキーを押したらループを抜ける
		}

		else if (scene == GAMEOVER)
		{

			DrawGameOverScene(&data); //ゲームオーバーシーンの描画	
		}

		else if (scene == GAMECLEAR)
		{
			DrawGameClearScene(&data); //ゲームクリアシーンの描画
			if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) { break
				; } //ESCキーを押したらループを抜ける
		}

		ScreenFlip(); //フリップ
	}

	Delete(&data);
	DeleteSound(&data);

	return 1;
}
//初期化処理
int Init(DATA* data)
{
	InitPlayer(data); //プレイヤーの初期化
	InitEnemy(data); //敵の初期化処理
	InitEnemy2(data);
	InitEnemy3(data);
	InitEnemy4(data);
	InitEnemy5(data);
	InitEnemy6(data);
	InitPipeEnemy(data);
	InitMap(data);  //マップの初期化
	InitTime(data); //時間の初期化
	InitZanki(data);  //残機の初期化
	InitScene(data); //シ－ンの初期化処理
	InitGoal(data);
	

	return 0;
}

int Input(DATA* data)
{
	InputPlayer(data);

	return 0;
}

//処理内容
int  Update(DATA* data)
{
	UpdatePlayer(data); //プレイヤーの処理内容
	UpdateTime(data); //時間の処理内容
	UpdateEnemy(data); //敵の処理内容
	UpdateEnemy2(data); //敵の処理内容
	UpdateEnemy3(data); //敵の処理内容
	UpdateEnemy4(data); //敵の処理内容
	UpdateEnemy5(data); //敵の処理内容
	UpdateEnemy6(data); //敵の処理内容
	UpdatePipeEnemy(data); //パックンフラワーの処理内容

	//0秒になったら強制終了
	if (data->time.limitTime < 1)
	{
		scene = LIMIT_TIME;
	}

	//残機が0になったらゲームオーバーシーンに切り替わる
	if (data->zanki.zankiCount == 0)
	{
		scene = GAMEOVER;
	}

	//プレイヤーが穴に落ちたらゲームオーバーシーンに切り替わる
	if (data->player.playerY >= SCREEN_HEIGHT)
	{
		scene = GAMEOVER;
	}

	return 0;
}

//描画処理
int Draw(DATA* data)
{
	DrawPlayer(data); //プレイヤーの描画
	DrawEnemy(data); //敵の描画
	DrawEnemy2(data); //敵2の描画
	DrawEnemy3(data); //敵3の描画
	DrawEnemy4(data); //敵4の描画
	DrawEnemy5(data); //敵5の描画
	DrawEnemy6(data); //敵5の描画
	DrawPipeEnemy(data); //パックンフラワーの描画
	DrawMap(data);  //マップの描画
	DrawZanki(data);
	DrawGoal(data);

	if (data->player.playerX >= data->goal.goalX)
	{
		scene = GAMECLEAR;
	}

	return 0;
}

//画像メモリの削除
int Delete(DATA* data)
{	
	DeletePlayer(data); 
	DeleteEnemy(data);
	DeleteEnemy2(data);
	DeleteEnemy3(data);
	DeleteEnemy4(data);
	DeleteEnemy5(data);
	DeleteEnemy6(data);
	DeletePipeEnemy(data);
	DeleteMap(data);
	DeleteZanki(data);

	return 0;
}

//音声メモリの開放
int DeleteSound(DATA* data)
{
	DeletePlayerSound(data);

	return 1;
}



int StartFrame(void)
{
	return GetNowCount();
}

int WaitFrame(int before)
{

	int after = GetNowCount();
	int interval = (int)(1000 / FRAME_RATE) - (after - before);
	if (interval <= 0)
	{
		interval = 1;
	}
	WaitTimer(interval);
	return interval;
}
