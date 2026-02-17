#include "DxLib.h"
#include "Time.h"

int lastTime = 0;

//初期化処理
int InitTime(DATA* data)
{
    data->time.limitTime = 201; //200秒からスタート
    return 0;
}

//処理内容
int UpdateTime(DATA* data)
{   
    int currentTime = GetNowCount(); //現在の経過時間

    if (currentTime - lastTime >= 1000)
    {

        data->time.limitTime--; //制限時間を減らす
        lastTime = currentTime; //時間を更新
    }

    return 0;
}

//時間の描画
int DrawTime(DATA* data)
{
    SetFontSize(30); //フォントサイズの設定

    DrawFormatString(0, 0, GetColor(255, 255, 255), "残り時間 : %d秒", data->time.limitTime);
    return 0;
}
