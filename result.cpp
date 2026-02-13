// ========================================================================
//    Name : game result (result.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "result.h"
#include "score.h"
#include "sprite.h"
#include "texture.h"
#include "question.h"
#include "direct3d.h"
#include "key_logger.h"

static bool g_ResultStart = false;

static int g_ResultBGTexId = -1;
static int g_ResultQuestionTextTexId = -1;
static int g_ResultXTexId = -1;
static int g_ResultSkipKeyTexId = -1;

static float g_ResultBGAlpha = 0.0f;
static float g_ResultSkipKeyAlpha = 0.0f;

static int g_ResultTextNumber = 0;
static int g_ResultScoreNumber = 0;
static double textTime = 0.0;
static double ResultTime = 0.0;

static bool textShown = false;
static bool scoreShown = false;
static bool textAllShown = false;
static bool calScore = true;
static bool g_ResultShowBG = true;

static int g_ResultTotalScore = 0;
static int g_ResultScore[RESULT_MAX-1];

void Result_Initialize()
{

	Score_Initialize();
	g_ResultStart = true;

	g_ResultBGTexId = Texture_Load(L"resource/texture/result_bg.png", TRUE);
	g_ResultQuestionTextTexId = Texture_Load(L"resource/texture/result_bg.png", TRUE);
	g_ResultSkipKeyTexId = Texture_Load(L"resource/texture/skip_key.png", TRUE);

	g_ResultTextNumber = 0;
	g_ResultScoreNumber = 0;
	textTime = 0.0;
	ResultTime = 0.0;
	g_ResultTotalScore = 0;
	g_ResultBGAlpha = 0.0f;
	g_ResultSkipKeyAlpha = 0.0f;

	textShown = false;
	scoreShown = false;
	textAllShown = false;
	g_ResultShowBG = true;

	calScore = true;

	g_ResultScore[RESULT_MAX-1] = {};
}

void Result_Finalize()
{

	Score_Finalize();

	Direct3D_ClearAllText();
}

void Result_Update(double elapsed_time)
{
	
	if (textAllShown) {

		return;
	}

	textTime += elapsed_time;
	if (g_ResultShowBG) {
		Result_ShowBG();
		g_ResultSkipKeyAlpha = 1.0f;
		g_ResultShowBG = false;
	}

	if (!g_ResultShowBG) {
		if (KeyLogger_IsTrigger(KK_F)) {
			textTime = 1.0;
			if (scoreShown) {
				ResultTime = 1.0;
				Score_ChangeAddSpeed(30000);
			}
		}
	}

	if (textTime >= 1.0 ) {
		Result_ShowText(g_ResultTextNumber);
		g_ResultTextNumber++;
		textTime = 0.0;
		if (g_ResultTextNumber == 3 || 
			g_ResultTextNumber == 5 ||
			g_ResultTextNumber == 6) 
		{
			scoreShown = true;
			textTime = -3.0;
			
			if (scoreShown) {
				Score_ShowScore(g_ResultScoreNumber);
				if (g_ResultScoreNumber == 0) {
					Score_AddScore(g_ResultScoreNumber, Question_GetTotalPlayTime() * 100);
				}
				if (g_ResultScoreNumber == 1) {
					Score_AddScore(g_ResultScoreNumber, Question_GetCorrectQuestion() * 1000);
				}
				if (g_ResultScoreNumber == 2) {
					Score_AddScore(g_ResultScoreNumber, (Question_GetCorrectQuestion() * 1000) + (Question_GetTotalPlayTime() * 100));
					g_ResultTotalScore = (Question_GetCorrectQuestion() * 1000) + (Question_GetTotalPlayTime() * 100);
				}
				g_ResultScoreNumber++;
				scoreShown = false;
			}
		}
	}

	if (g_ResultTextNumber < RESULT_TEXT_MAX ) {
		textShown = false;
	}
	else {
		g_ResultSkipKeyAlpha = 0.0f;
		textAllShown = true;
	}


	Score_Update();
}

void Result_Draw()
{
	Sprite_Draw(g_ResultBGTexId,
		Direct3D_GetBackBufferWidth() * 0.5f - 400.0f,
		Direct3D_GetBackBufferHeight() * 0.5f - 400.0f,
		800.0f, 800.0f, { 1.0f,1.0f,1.0f,g_ResultBGAlpha });

	

	Sprite_Draw(g_ResultSkipKeyTexId,
		1190.0f, 840.0f,
		400.0f, 50.0f, { 1.0f,1.0f,1.0f,g_ResultSkipKeyAlpha });

	Direct3D_DrawAllText();

	Score_Draw();
}

void Result_ShowBG()
{
	g_ResultBGAlpha = 1.0f;
}
void Result_ShowText(int number)
{
	std::wstring text;
	text += g_ResultTexts[number].name;
	if (number == 2) {
		text = std::to_wstring(Question_GetTotalPlayTime());
		text += L"s";
	}
	if (number == 4) {
		text = std::to_wstring(Question_GetCorrectQuestion());
		text += L"問";
	}
	if (number == 7) {
		if (g_ResultTotalScore < 9000) {
			text = L"^ω^）";
		}else if (g_ResultTotalScore >= 9000 &&
			g_ResultTotalScore < 12000) {
			text = L"まあまあ|ω·）";
		}else if (g_ResultTotalScore >= 12000 && 
			g_ResultTotalScore < 18000) {
			text = L"へえー、すごいじゃあん(·∀·)";
			g_ResultTexts[number].fontSize = 50.0f;
		}
		else if (g_ResultTotalScore >= 18000 &&
			g_ResultTotalScore < 23000) {
			text = L"運がいいね(゜▼゜＊）";
		}
		else if (g_ResultTotalScore >= 23000) {
			text = L"(꒪ꇴ꒪ (꒪ꇴ꒪ (꒪ꇴ꒪ ;)ｴｴｴｯ?";
		}
		
	}
	Direct3D_AddText(text,
		g_ResultTexts[number].x,
		g_ResultTexts[number].y,
		g_ResultTexts[number].w,
		g_ResultTexts[number].h,
		g_ResultTexts[number].fontSize, RESULTTEXT);

	text = L"";
}
void Result_CalculateScore() {
	g_ResultScore[0] = Question_GetTotalPlayTime() * 100;
	g_ResultScore[1] = Question_GetCorrectQuestion() * 1000;
}
bool Result_IsStart() {
	return g_ResultStart;
}
void Result_End() {
	g_ResultStart = false;
}
bool Result_IsAllTextShown() {
	return textAllShown;
}