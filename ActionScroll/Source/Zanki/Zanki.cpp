#include "DxLib.h"
#include "Zanki.h"

//残機の初期化処理
int InitZanki(DATA* data)
{
	data->zanki.zankiCount = 3; 
	data->zanki.ZankiHandle = LoadGraph("Source/Resource/player1D_0.png");

	return 0;
}

//残機の処理内容
int UpdateZanki(DATA* data)
{
	data->zanki.zankiCount--; //残機を減らす

	return 0;
}

//残機の描画
int DrawZanki(DATA* data)
{
	DrawGraph(50, 30, data->zanki.ZankiHandle, true);

	DrawFormatString(90, 30, GetColor(255, 255, 255), "×　%d",data->zanki.zankiCount);

	//残機が残り1になったら赤色に切り替わる
	if (data->zanki.zankiCount == 1)
	{
		DrawFormatString(90, 30, GetColor(255, 0, 0), "×　%d", data->zanki.zankiCount);
	}
	return 0;
}

//画像ファイルの削除
int DeleteZanki(DATA* data)
{
	DeleteGraph(data->zanki.ZankiHandle);
	return 0;
}
