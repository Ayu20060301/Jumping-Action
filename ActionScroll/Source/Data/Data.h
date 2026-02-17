#pragma once

//重力
#define GRAVITY 0.3f

#define MAX_PARTICLE 1000


//4辺を表す構造体
typedef struct
{
	float top;   //上辺
	float bottom; //下辺
	float left;  //左辺 
	float right; //右辺

}EDGE;


//プレイヤーの構造体
typedef struct
{
	float playerX;  //プレイヤーのx座標
	float playerY; //プレイヤーのy座標
	float speed;  //プレイヤーのスピード
	float downSpeed;
	int input;
	int image;
	int image2;
	EDGE edge;
	bool isJump;
	bool isFalling;
	int playerHandle; //画像読み込みに必要な変数
	int jumpSound; //ジャンプ音
	bool isBlinking; //点滅しているかのフラグ
	int blinkTimer; //点滅時間
	int blinkDuration; //点滅の持続時間
	int walkTimer; //歩行アニメーションタイマー
}PLAYER;

//敵の構造体
typedef struct
{
	float enemyX; //敵1のx座標
	float enemyY; //敵1のy座標

	float speed; //敵のスピード
	float downSpeed;
	bool isActive; //敵が生きているかどうか
	int enemyHandle; //敵1の画像
	
	bool isMovingRight;; //敵の進行方向
	bool isJump; //ジャンプフラグ(仮)
	EDGE edge;  //敵の当たり判定に必要な変数
	bool isInPipe; //敵が土管の中にいるかどうか
	float pipeY; //土管のy座標の位置
	
}ENEMY;

typedef struct
{
	float enemyX; //敵1のx座標
	float enemyY; //敵1のy座標

	float speed; //敵のスピード
	float downSpeed;
	bool isActive; //敵が生きているかどうか
	int enemyHandle; //敵1の画像

	bool isMovingRight;; //敵の進行方向
	bool isJump; //ジャンプフラグ(仮)
	EDGE edge;  //敵の当たり判定に必要な変数
	bool isInPipe; //敵が土管の中にいるかどうか
	float pipeY; //土管のy座標の位置

}ENEMY2;

typedef struct
{
	float enemyX; //敵3のx座標
	float enemyY; //敵3のy座標

	float speed; //敵のスピード
	float downSpeed;
	bool isActive; //敵が生きているかどうか
	int enemyHandle; //敵1の画像

	bool isMovingRight;; //敵の進行方向
	bool isJump; //ジャンプフラグ(仮)
	EDGE edge;  //敵の当たり判定に必要な変数
	bool isInPipe; //敵が土管の中にいるかどうか
	float pipeY; //土管のy座標の位置

}ENEMY3;

typedef struct
{
	float enemyX; //敵3のx座標
	float enemyY; //敵3のy座標

	float speed; //敵のスピード
	float downSpeed;
	bool isActive; //敵が生きているかどうか
	int enemyHandle; //敵1の画像

	bool isMovingRight;; //敵の進行方向
	bool isJump; //ジャンプフラグ(仮)
	EDGE edge;  //敵の当たり判定に必要な変数
	bool isInPipe; //敵が土管の中にいるかどうか
	float pipeY; //土管のy座標の位置

}ENEMY4;

typedef struct
{
	float enemyX; //敵3のx座標
	float enemyY; //敵3のy座標

	float speed; //敵のスピード
	float downSpeed;
	bool isActive; //敵が生きているかどうか
	int enemyHandle; //敵1の画像

	bool isMovingRight;; //敵の進行方向
	bool isJump; //ジャンプフラグ(仮)
	EDGE edge;  //敵の当たり判定に必要な変数
	bool isInPipe; //敵が土管の中にいるかどうか
	float pipeY; //土管のy座標の位置

}ENEMY5;

typedef struct
{
	float enemyX; //敵3のx座標
	float enemyY; //敵3のy座標

	float speed; //敵のスピード
	float downSpeed;
	bool isActive; //敵が生きているかどうか
	int enemyHandle; //敵1の画像

	bool isMovingRight;; //敵の進行方向
	bool isJump; //ジャンプフラグ(仮)
	EDGE edge;  //敵の当たり判定に必要な変数
	bool isInPipe; //敵が土管の中にいるかどうか
	float pipeY; //土管のy座標の位置

}ENEMY6;

//パックンフラワーの構造体
typedef struct
{
	float enemyX;
	float enemyY;

	float speed;
	float downSpeed;
	int enemyHandle;
	int enemy2Handle;
	EDGE edge;
	bool isInPipe; //土管の中にいる状態
	float pipeY; //土管の位置
	int animationTimer; //アニメーションタイマー

}PIPEENEMY;
//マップの構造体
typedef struct
{
	int scroll; //スクロールする用の変数
	int scrollSpeed;


	//画像読み込みに必要な変数
	int blockHandle; 
	int ishiHandle;
	int yellowHandle;
	int dokanHandle;

}MAP;




typedef struct
{

	int BgHandle;
}BACKGROUND;


//時間の構造体
typedef struct
{
	int limitTime;
}TIME;

//残機の構造体
typedef struct
{
	int zankiCount; //残機に使う変数

	int ZankiHandle;

}ZANKI;

typedef struct
{
	float cursorX;
	float cursorY;
}CURSOR;

typedef struct
{

	int goalX, goalY; // ゴールの座標
	int goalHandle;   // ゴール画像のハンドル
	bool isReached;   // ゴールしたか
}GOAL;


//データ全体の構造体
typedef struct
{
	PLAYER player;
	MAP map;
	ENEMY enemy;
	ENEMY2 enemy2;
	ENEMY3 enemy3;
	ENEMY4 enemy4;
	ENEMY5 enemy5;
	ENEMY6 enemy6;
	PIPEENEMY pipeEnemy[2];
	TIME time;
	ZANKI zanki;
	CURSOR cursor;
	GOAL goal;
}DATA;

