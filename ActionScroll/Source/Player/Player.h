#pragma once

#include "../Data/Data.h"


//プレイヤーのポジション
#define PLAYER_POS_X 32 * 2 //xの初期座標
#define PLAYER_POS_Y (SCREEN_HEIGHT - 32 * 2) //yの初期座標

//プレイヤーのスピード
#define PLAYER_MOVE 5.0f



//ジャンプ力
#define JUMP_POWER 9.0f

#define MAX_FRAME 2
#define ANIMATION_SPEED 5 //アニメーションのスピード

//プレイヤーの初期化処理
int InitPlayer(DATA*);
//入力処理
int InputPlayer(DATA*);
//プレイヤーの処理内容
int UpdatePlayer(DATA*); 
//プレイヤーの4辺の更新
int UpdatePlayerEdge(DATA*);
//プレイヤーと敵の衝突判定
int CheckHit(DATA*);

int CheckHit2(DATA*);

//移動処理
float Walk(DATA*);
//ジャンプ
float Jump(DATA*);
//落下
float Fall(DATA*);
//接地判定
int Ground(DATA*);
//プレイヤーの描画処理 
int DrawPlayer(DATA*); 
//メモリの削除
int DeletePlayer(DATA*);

int DeletePlayerSound(DATA*);
//プレイヤーの横移動
float MovePlayerHorizontal(DATA*, float);
//プレイヤーの縦移動
float MovePlayerVertical(DATA*, float);
//横スクロール
int GetPlayerMapHorizontal(DATA*);
