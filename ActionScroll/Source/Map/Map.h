#pragma once

#define MAP_WIDTH 150　//マップの幅
#define MAP_HEIGHT 20 //マップの高さ

//画面内に表示されるブロックの数
#define MAP_DRAW_WIDTH 20
//スクロールを行う基準の数
#define SCROLL_MAX  10


#define MAP_NUM 3 //マップの数

//ブロックとの接触判定
enum HitResult
{
	None = 0, //接触なし
	Left, //左辺に当たった
	Right, //右辺に当たった
	Top,  //上辺に当たった
	Bottom, //下辺に当たった
	Error = -1 //エラーコード
};




//関数プロトタイプ
int InitMap(DATA*); //初期化処理
int DrawMap(DATA*); //描画処理
int DrawGoalPole(DATA*);
int DeleteMap(DATA*); //画像ファイルの削除
int GoalCheck(DATA*);
//マップチップの値の取得
int GetChipParam(float, float);

//マップと対象の横の当たり判定
HitResult CheckMapHitHoriZontal(EDGE, float);
//マップと対象の縦の当たり判定
HitResult CheckMapHitVertical(EDGE, float);



//---敵---




