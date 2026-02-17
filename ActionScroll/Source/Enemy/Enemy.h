#pragma once

#include "../Data/Data.h"

//Enemy1のポジション
#define ENEMY_POS_X   300 
#define ENEMY_POS_Y  (SCREEN_HEIGHT - 32 * 2) 

#define ENEMY_JUMP 9.0f //敵のジャンプ

//Enemyのスピード
#define ENEMY_MOVE  4.0f

int InitEnemy(DATA*); //敵の初期化処理
int UpdateEnemy(DATA*); //敵の処理内容
int UpdateEnemyEdge(DATA*); //敵の4辺の更新
int DrawEnemy(DATA*); //敵の描画
int DeleteEnemy(DATA*); //画像メモリの削除
float EnemyWalk(DATA*); //敵の移動処理 

float MoveEnemyHorizontal(DATA*, float); //敵の横移動

