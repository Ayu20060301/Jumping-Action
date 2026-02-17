//ヘッダー
#include "DxLib.h"
#include "GameSetting/GameSetting.h"
#include "Data/Data.h"
#include "Frame/Frame.h"

//エントリーポイント
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	ChangeWindowMode(false); //Windowの起動

	SetGraphMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_COLOR_DEPTH); //解像度の設定

	if (DxLib_Init() == -1)//DxLibの初期化
	{
		return -1;
	}
			
	

	SetDrawScreen(DX_SCREEN_BACK); //裏画面にする

		//ゲームループ
		GameLoop();

	DxLib_End(); //DxLibの終了

	return 0;
}