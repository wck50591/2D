
// ========================================================================
//    Name : background (bg.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================


#include "bg.h"
#include "Texture.h"
#include "sprite.h"

static int g_Bg01TexId = -1;
static int g_Bg02TexId = -1;
static int g_Bg03TexId = -1;
static int g_Bg04TexId = -1;
static double g_AccumulatedTime = 0.0;
static constexpr float SCROLL_SPEED_01 = 100.0f;
static constexpr float SCROLL_SPEED_02 = 200.0f;
static constexpr float SCROLL_SPEED_03 = 400.0f;
static constexpr float SCROLL_SPEED_04 = 600.0f;
static float g_Offset01X = 0.0f;
static float g_Offset02X = 0.0f;
static float g_Offset03X = 0.0f;
static float g_Offset04X = 0.0f;

void Bg_Initialize()
{
	g_Bg01TexId = Texture_Load(L"resource/texture/bg_sun.png",TRUE);
	g_Bg02TexId = Texture_Load(L"resource/texture/bg.png", TRUE);
	g_Bg03TexId = Texture_Load(L"resource/texture/bg_2.png", TRUE);
	g_Bg04TexId = Texture_Load(L"resource/texture/bg_front.png", TRUE);
}

void Bg_Finalize()
{
}

void Bg_Update(double elapsed_time)
{
	g_AccumulatedTime += elapsed_time;

	g_Offset01X = (float)g_AccumulatedTime * SCROLL_SPEED_01;
	g_Offset02X = (float)g_AccumulatedTime * SCROLL_SPEED_02;
	g_Offset03X = (float)g_AccumulatedTime * SCROLL_SPEED_03;
	g_Offset04X = (float)g_AccumulatedTime * SCROLL_SPEED_04;
}

void Bg_Draw()
{
	Sprite_Draw(g_Bg01TexId, 0.0f, 0.0f, (int)g_Offset01X, 0, 1600, 900);
	Sprite_Draw(g_Bg02TexId, 0.0f, 0.0f, (int)g_Offset02X, 0, 1600, 900);
	Sprite_Draw(g_Bg03TexId, 0.0f, 0.0f, (int)g_Offset03X, 0, 1600, 900, { 1.0f, 1.0f, 1.0f, 0.8f });
	Sprite_Draw(g_Bg04TexId, 0.0f, 0.0f, (int)g_Offset04X, 0, 1600, 900);
}
