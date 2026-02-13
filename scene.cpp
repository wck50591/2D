// ========================================================================
//    Name : scene control (scene.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "scene.h"
#include "intro.h"
#include "title.h"
#include "game.h"

static Scene g_Scene = SCENE_INTRO;
static Scene g_SceneNext = g_Scene;

void Scene_Initialize()
{
	switch (g_Scene)
	{
	case SCENE_INTRO:
		Intro_Initialize();
		break;
	case SCENE_TITLE:
		Title_Initialize();
		break;
	case SCENE_GAME:
		Game_Initialize();
		break;
	}
}

void Scene_Finalize()
{
	switch (g_Scene)
	{
	case SCENE_INTRO:
		Intro_Finalize();
		break;
	case SCENE_TITLE:
		Title_Finalize();
		break;
	case SCENE_GAME:
		Game_Finalize();
		break;
	}
}

void Scene_Update(double elapsed_time)
{
	switch (g_Scene)
	{
	case SCENE_INTRO:
		Intro_Update(elapsed_time);
		break;
	case SCENE_TITLE:
		Title_Update(elapsed_time);
		break;
	case SCENE_GAME:
		Game_Update(elapsed_time);
		break;
	}
}

void Scene_Draw()
{
	switch (g_Scene)
	{
	case SCENE_INTRO:
		Intro_Draw();
		break;
	case SCENE_TITLE:
		Title_Draw();
		break;
	case SCENE_GAME:
		Game_Draw();
		break;
	}
}

void Scene_Refresh()
{
	if (g_Scene != g_SceneNext) {
		//現在のシーンの後片付け
		Scene_Finalize();

		g_Scene = g_SceneNext;

		//次のシーンの初期化
		
		Scene_Initialize();
	}
}

void Scene_Change(Scene scene)
{
	g_SceneNext = scene;
}
