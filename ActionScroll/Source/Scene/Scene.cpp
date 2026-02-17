#include "DxLib.h"
#include "../Data/Data.h"
#include "../Key/CheckKey.h"
#include "Scene.h"

int alpha = 0; //透明度

int InitScene(DATA* data)
{
    data->cursor.cursorX = 230;
    data->cursor.cursorY = 250;
  
    return 0;
}

//タイトル画面の描画
int DrawTitleScene(DATA* data)
{
    SetFontSize(60); //フォントサイズの設定

    DrawFormatString( 150, 100, GetColor(255, 255, 255), "Jumping Action"); //タイトルの描画

    //点滅処理用の変数
    static int BrinkCounter;

    //点滅用の変数に1を足す
    BrinkCounter++;

    if (BrinkCounter == 60)
    {
        BrinkCounter = 0;
    }

    if (BrinkCounter < 30)
    {
        SetFontSize(20); //フォントサイズを20に設定

        DrawFormatString(220, 300, GetColor(255, 255, 255), "press to Enter or A"); //タイトルの描画
    }
    return 0;
}

//カーソルの描画
int DrawCursor(DATA* data)
{
   
    float speed = 100; //カーソル移動量


    DrawString(data->cursor.cursorX, data->cursor.cursorY, ">", GetColor(255, 255, 255)); //カーソルの描画

    int pad = GetJoypadInputState(DX_INPUT_PAD1);

    //↓キーを押すまたはパッドで下にスティックをおろすと下にカーソルが移動する
    if (CheckDownKey(KEY_INPUT_DOWN) || pad & PAD_INPUT_DOWN)
    {
       // DrawString(g_startx, g_starty, " ", GetColor(255, 255, 255));

        DrawString(data->cursor.cursorX, data->cursor.cursorY += speed, "", GetColor(255, 255, 255)); //EXITの隣にカーソルを移動させるように調整
       
        if (data->cursor.cursorY > 350)
        {
            data->cursor.cursorY = 350;


        }
       
        
    }

    
    //↑キーを押すまたはパッドで上にスティックを上げると上にカーソルが移動する
    if (CheckDownKey(KEY_INPUT_UP) || pad & PAD_INPUT_UP)
    {
        DrawString(data->cursor.cursorX, data->cursor.cursorY -= speed, "", GetColor(255, 255, 255)); //STARTの隣にカーソルを移動させる用に調整


        if (data->cursor.cursorY < 250)
        {
            data->cursor.cursorY = 250;
           
          
        }
    }

    return 0;
}

//ゲームオーバーシーンの描画
int DrawGameOverScene(DATA* data)
{
   

    if (alpha < 255)
    {
        alpha += 5;
    }
   
    SetFontSize(60); //フォントサイズの設定

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
    DrawFormatString(170, 100, GetColor(255, 255, 255), "Game Over");
   
   
    SetFontSize(20);
   
  

  

    return 0;
}

//ゲームクリアシーンの描画
int DrawGameClearScene(DATA* data)
{
    SetFontSize(60);//フォントサイズの設定

    DrawFormatString(170, 100, GetColor(255, 255, 255), "Game Clear");

    return 0;
}

//0秒になった時に表示する画面
int DrawlimitTimeScene(DATA* data)
{

    SetFontSize(60);//フォントサイズの設定

     if (alpha < 255)
    {
        alpha += 5;
    }
     SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
    DrawFormatString(170, 100, GetColor(255, 255, 255), "時間切れ");
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, alpha); // ブレンドモード解除

    SetFontSize(20);
   
  

   

    return 0;
}

//ロード画面
int DrawLoadingScene(DATA* data)
{
    ClearDrawScreen(); //画面をクリア

    SetFontSize(30);//フォントサイズの設定

    //ロード画面のメッセージ
    DrawString(300, 330, "Now Loading...", GetColor(255, 255, 255));

    //進行状況を表すバー
    int barWidth = 300;
    int progress = (GetNowCount() / 10) % (barWidth);

    //進行状況バーを描画
    DrawBox(150, 250, 150 + barWidth, 270, GetColor(255, 255, 255), true); //背景
    DrawBox(150, 250, 150 + progress, 270, GetColor(0, 255, 0), true); //進行状況

    ScreenFlip(); //フリップ

    return 0;
}
