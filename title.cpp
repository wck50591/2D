// ========================================================================
//    Name : game title (title.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "title.h"
#include "bg.h"
#include "texture.h"
#include "sprite.h"
#include "key_logger.h"
#include "scene.h"
#include "fade.h"
#include "Audio.h"

static int g_TitleTextTexId = -1;
static int g_TitlePressTestTexId = -1;
static bool g_TitleFadeStart = false;
static bool g_TilteAudioFade = true;
static int g_TitleBgmId = -1;
static int g_TitlePressSeId = -1;
static float g_TitleAgnle = 0.0f;
static float g_TitleDisX = 0.0f;
static float g_TitleDisY = 0.0f;

constexpr float DIS_MUL_NUM = 10.0f;
constexpr float DIS_ANGLE = 10.0f;

constexpr int SCREEN_WIDTH = 1600;
constexpr int SCREEN_HEIGHT = 900;

constexpr float TITLE_DX = SCREEN_WIDTH * 0.1f;
constexpr float TITLE_DY = SCREEN_HEIGHT * 0.1f;
constexpr float TITLE_DW = 1330.0f;
constexpr float TITLE_DH = 558.0f;

void Title_Initialize()
{
	Bg_Initialize();
	Fade_Initialize();

	g_TitleFadeStart = false;
	g_TilteAudioFade = true;
	g_TitleAgnle = 0.0f;
	g_TitleDisX = 0.0f;
	g_TitleDisY = 0.0f;
	g_TitleTextTexId = Texture_Load(L"resource/texture/gameTitle.png",TRUE);
	g_TitlePressTestTexId = Texture_Load(L"resource/texture/press_enter.png", TRUE);
	g_TitleBgmId = LoadAudio("resource/sound/bgm/a normal day.wav");
	g_TitlePressSeId = LoadAudio("resource/sound/se/confirm.wav");
	PlayAudio(g_TitleBgmId, true);
}

void Title_Finalize()
{
	UnloadAudio(g_TitlePressSeId);
	UnloadAudio(g_TitleBgmId);
	Fade_Finalize();
	Bg_Finalize();
}

void Title_Update(double elapsed_time)
{
	Bg_Update(elapsed_time);
	Fade_Update(elapsed_time);

	//title
	g_TitleDisX = cosf(g_TitleAgnle) * DIS_MUL_NUM;
	g_TitleDisY = sinf(g_TitleAgnle) * DIS_MUL_NUM;

	g_TitleAgnle += (float)(DIS_ANGLE * elapsed_time);

	if (!g_TitleFadeStart && KeyLogger_IsTrigger(KK_ENTER)) {
		Fade_Start(1.0, true);
		PlayAudio(g_TitlePressSeId, false);
		g_TitleFadeStart = true;
		g_TilteAudioFade = false;
	}
	if (!g_TilteAudioFade) {
		AudioFade(g_TitleBgmId);
	}
	if (Fade_GetState() == FADE_STATE_FINISHED_OUT) {
		g_TitleFadeStart = false;
		g_TilteAudioFade = true;
		Scene_Change(SCENE_GAME);
	}
}

void Title_Draw()
{
	Bg_Draw();
	Sprite_Draw(g_TitlePressTestTexId, 520.0f, 700.0f);
	Sprite_Draw_dis(
		g_TitleTextTexId,
		TITLE_DX, TITLE_DY, TITLE_DW, TITLE_DH, g_TitleDisX, g_TitleDisY);
	Fade_Draw();
}
