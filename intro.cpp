// ========================================================================
//    Name : intro screen (intro.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "intro.h"
#include "texture.h"
#include "sprite.h"
#include "scene.h"
#include "fade.h"
#include "Audio.h"

static int g_IntroBgTexId = -1;
static int g_IntroEyeOpenTexId = -1;
static int g_IntroEyeCloseTexId = -1;
static int g_IntroEyeTextTexId = -1;

static double g_IntroDelayTimer = 0.0;

static float g_IntroEyeOpenAlpha = 1.0f;
static float g_IntroEyeCloseAlpha = 0.0f;

static bool g_IntroFadeInStart = true;
static bool g_IntroEyeBlinkStart = false;
static bool g_IntroFadeOutStart = false;
static bool g_IntroSoundStart = true;

static int g_IntroSoundId = -1;

static double i = 0.0;

void Intro_Initialize()
{
	Fade_Initialize();

	g_IntroBgTexId = Texture_Load(L"resource/texture/intro_bg.png", TRUE);
	g_IntroEyeOpenTexId = Texture_Load(L"resource/texture/intro_eye_open.png", TRUE);
	g_IntroEyeCloseTexId = Texture_Load(L"resource/texture/intro_eye_close.png", TRUE);
	g_IntroEyeTextTexId = Texture_Load(L"resource/texture/intro_text.png", TRUE);

	g_IntroSoundId = LoadAudio("resource/sound/se/confirm.wav");

	g_IntroFadeInStart = true;
	g_IntroEyeBlinkStart = false;
	g_IntroFadeOutStart = false;

	g_IntroSoundStart = true;

	g_IntroDelayTimer = 0.0;

	g_IntroEyeOpenAlpha = 1.0f;
	g_IntroEyeCloseAlpha = 0.0f;
}

void Intro_Finalize()
{
	UnloadAudio(g_IntroSoundId);
	Fade_Finalize();
}

void Intro_Update(double elapsed_time)
{
	Fade_Update(elapsed_time);

	if (g_IntroFadeInStart) {
		Fade_Start(2.0, false);
		g_IntroFadeInStart = false;
		g_IntroEyeBlinkStart = true;
	}

	if (g_IntroEyeBlinkStart) {
		g_IntroDelayTimer += elapsed_time;
		if (g_IntroDelayTimer > 3.0) {
			double cal = fmod(g_IntroDelayTimer, 0.5);
			i += elapsed_time;
			if (cal >= 0.25) {
				g_IntroEyeOpenAlpha = 0.0f;
				g_IntroEyeCloseAlpha = 1.0f;
				if (g_IntroSoundStart) {
					PlayAudio(g_IntroSoundId, false);
					g_IntroSoundStart = false;
				}
			}
			else {
				g_IntroEyeOpenAlpha = 1.0f;
				g_IntroEyeCloseAlpha = 0.0f;
				g_IntroSoundStart = true;
			}
			if (g_IntroDelayTimer >= 4) {
				g_IntroEyeBlinkStart = false;
				g_IntroFadeOutStart = true;
			}
			
		}
		
	}

	if (g_IntroFadeOutStart) {

		Fade_Start(3.0, true);
		g_IntroFadeOutStart = false;
	}

	if (Fade_GetState() == FADE_STATE_FINISHED_OUT) {
		Scene_Change(SCENE_TITLE);
	}
}

void Intro_Draw()
{
	Sprite_Draw(g_IntroBgTexId,
		0.0f,0.0f,
		1600.0f, 900.0f, { 1.0f,1.0f,1.0f,1.0f });

	Sprite_Draw(g_IntroEyeOpenTexId,
		360.0f, 143.0f,
		899.0f, 319.0f, { 1.0f,1.0f,1.0f,g_IntroEyeOpenAlpha });

	Sprite_Draw(g_IntroEyeCloseTexId,
		360.0f, 295.0f,
		899.0f, 15.0f, { 1.0f,1.0f,1.0f,g_IntroEyeCloseAlpha });

	Sprite_Draw(g_IntroEyeTextTexId,
		624.0f, 585.0f,
		366.0f, 146.0f, { 1.0f,1.0f,1.0f,1.0f });

	Fade_Draw();
}
