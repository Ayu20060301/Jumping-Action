#pragma once

#define FRAME_RATE 60 //フレームレート

//状態代替用の構造体
typedef struct
{
	int (*inputFrame)(DATA*);
	int (*runFrame)(DATA*);
	int (*drawFrame)(DATA*);
}FRAME;

int GameLoop(void); //ループ処理
int Init(DATA*); //初期化処理
int Input(DATA*); //入力処理
int Update(DATA*); //処理内容
int Draw(DATA*); //描画処理
int Delete(DATA*); //画像メモリを削除する関数
int DeleteSound(DATA*); //画像メモリを削除する関数

int StartFrame(void);

int WaitFrame(int);
