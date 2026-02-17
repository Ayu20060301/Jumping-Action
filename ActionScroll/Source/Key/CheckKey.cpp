#include <DxLib.h>
#include "CheckKey.h"

//キー入力のバッファー
int keyDownBufa[256];
int keyUpBufa[256];

//キーを押したときだけ1を返す
int CheckDownKey(int keyCode)
{
	//返す結果
	int result = 0;
	//キー状態
	int keyState = CheckHitKey(keyCode);
	//キーが押されたとき
	if (keyDownBufa[keyCode] == 0 && keyState == 1)
	{
		result = 1;
	}
	//キーバッファーの更新
	keyDownBufa[keyCode] = keyState;
	return result;
}
//キーを離したときだけ1を返す
int CheckUpKey(int keyCode)
{
	//返す結果
	int result = 0;

	//キー状態
	int keyState = CheckHitKey(keyCode);
	//キーが離されたとき
	if (keyUpBufa[keyCode] == 1 && keyState == 0)
	{
		result = 1;
	}
	//キーバッファーの更新
	keyUpBufa[keyCode] = keyState;

	return result;
}