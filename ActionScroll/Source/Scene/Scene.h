#pragma once

#ifndef SCENE_H
#define SCENE_H

#include "../Data/Data.h"


//ÉVÅ[ÉìÇÃéÌóﬁ
enum SCENE
{

	TITLE,
	GAME,
	GAMEOVER,
	GAMECLEAR,
	LIMIT_TIME,
	LOADING
};


int InitScene(DATA*);
int DrawTitleScene(DATA*);
int DrawCursor(DATA*);
int DrawGameOverScene(DATA*);
int DrawGameClearScene(DATA*);
int DrawlimitTimeScene(DATA*);
int DrawLoadingScene(DATA*);


#endif