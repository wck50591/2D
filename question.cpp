// ========================================================================
//    Name : question (question.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "question.h"
#include "sprite.h"
#include "texture.h"
#include "direct3d.h"
#include <d2d1.h>
#include "Key_logger.h"

#include <cmath>
#include <iostream>
#include <sstream>

#include "Audio.h"

static int g_QuestionShowed[QUESTION_MAX] = {};


static double cnt = 0.0;
static double max = 0.0;
static double explainTime = 0.0;
static double titleHoldTimer = 0.0;
static double endTextHoldTimer = 0.0;

static int currentQuestion = 0;
static int correctQuestion = 0;
static double g_QuestionTotalPlayTime = 0.0;

static bool g_QuestionShown = true;
static bool g_QuestionShowExplain = false;
static bool g_QuestionEnable = true;
static int g_QuestionBGTexId = -1;
static int g_QuestionWrongTexId = -1;
static int g_QuestionCorrectTexId = -1;
static int g_QuestionTitleTexId = -1;
static int g_QuestionEndTextTexId = -1;

static int g_QuestionShowSoundId = -1;
static int g_QuestionGameEndSoundId = -1;

static float g_QuestionWrongAlpha = 0.0f;
static float g_QuestionRightAlpha = 0.0f;

static float g_QuestionTitleStartX = 1600.0f;
static float g_QuestionEndTextStartY = -500.0f;

static int g_QuestionHowToPlayTexId = -1;
static float g_QuestionHowToPlayAlpha = 0.0f;

static int g_QuestionConfirmKeyTexId = -1;
static float g_QuestionConfirmKeyAlpha = 0.0f;

static bool g_QuestionTitleShow = false;
static bool g_QuestionTitleRun = true;
static bool g_QuestionWrongAnwser = false;
static bool g_QuestionRightAnwser = false;
static bool g_QuestionEnd = false;
static bool g_QeustionExplainTimeCountStart = false;

static bool g_QuestionGameEndTextShow = false;
static bool g_QuestionTitleShowSoundStart = true;
static bool g_QuestionGameEndSoundStart = true;

static bool g_QuestionShowHowToPlay = true;


void Question_Initialize()
{
	

	cnt = 0.0;
	max = 0.0;
	explainTime = 0.0;
	titleHoldTimer = 0.0;
	endTextHoldTimer = 0.0;
	currentQuestion = 0;
	correctQuestion = 0;
	g_QuestionTotalPlayTime = 0.0;

	g_QuestionShown = true;
	g_QuestionEnable = true;
	g_QuestionShowExplain = false;

	g_QuestionBGTexId = Texture_Load(L"resource/texture/question_bg.png", TRUE);
	g_QuestionWrongTexId = Texture_Load(L"resource/texture/wrong.png", TRUE);
	g_QuestionCorrectTexId = Texture_Load(L"resource/texture/right.png", TRUE);
	g_QuestionTitleTexId = Texture_Load(L"resource/texture/questionTitle.png", TRUE);
	g_QuestionEndTextTexId = Texture_Load(L"resource/texture/questionEnd.png", TRUE);

	g_QuestionShowSoundId = LoadAudio("resource/sound/se/show.wav");
	g_QuestionGameEndSoundId = LoadAudio("resource/sound/se/end.wav");

	g_QuestionHowToPlayTexId = Texture_Load(L"resource/texture/how_to_play.png", TRUE);
	g_QuestionHowToPlayAlpha = 0.0f;

	g_QuestionConfirmKeyTexId = Texture_Load(L"resource/texture/confirm_key.png", TRUE);
	g_QuestionConfirmKeyAlpha = 0.0f;

	g_QuestionTitleRun = true;
	g_QuestionTitleShow = false;

	g_QuestionGameEndTextShow = false;

	g_QuestionWrongAnwser = false;
	g_QuestionRightAnwser = false;

	g_QuestionWrongAlpha = 0.0f;
	g_QuestionRightAlpha = 0.0f;

	g_QuestionTitleStartX = 1600.0f;
	g_QuestionEndTextStartY = -500.0f;

	g_QuestionEnd = false;
	g_QeustionExplainTimeCountStart = false;

	g_QuestionTitleShowSoundStart = true;
	g_QuestionGameEndSoundStart = true;

	g_QuestionShowHowToPlay = true;
}

void Question_Finalize()
{
	UnloadAudio(g_QuestionGameEndSoundId);
	UnloadAudio(g_QuestionShowSoundId);
}

void Question_Update(double elapsed_time)
{
	
	if (!g_QuestionEnable) {
		return;
	}

	if (Question_CurrentQuestion() + 1 > QUESTION_MAX) {
		g_QuestionTotalPlayTime = cnt;
		g_QuestionTitleShow = false;
		g_QuestionGameEndTextShow = true;
		
	}
	else {
		cnt += elapsed_time;
	}

	if (g_QuestionGameEndTextShow) {

		if (g_QuestionGameEndSoundStart) {
			PlayAudio(g_QuestionGameEndSoundId, false);
			g_QuestionGameEndSoundStart = false;
		}

		if (g_QuestionEndTextStartY <= 200.0f) {
			g_QuestionEndTextStartY += 30.0f;
		}

		if (g_QuestionEndTextStartY >= 200.0f) {
			endTextHoldTimer += elapsed_time;
		}

		if (endTextHoldTimer >= 2.0) {
			g_QuestionGameEndTextShow = false;
			g_QuestionEnable = false;
		}
	}

	if (g_QuestionShowHowToPlay) {

		g_QuestionHowToPlayAlpha = 1.0f;
		g_QuestionConfirmKeyAlpha = 1.0f;

		if (KeyLogger_IsTrigger(KK_ENTER)) {
			g_QuestionHowToPlayAlpha = 0.0f;
			g_QuestionConfirmKeyAlpha = 0.0f;
			Question_Finished();
			g_QuestionShowHowToPlay = false;
			g_QuestionTitleShow = true;
		}
	}

	if (g_QuestionTitleShow) {
		if (g_QuestionTitleShowSoundStart) {
			PlayAudio(g_QuestionShowSoundId, false);
			g_QuestionTitleShowSoundStart = false;
		}
		if (g_QuestionTitleRun) {
			g_QuestionTitleStartX -= 30.0f;
		}

		if (g_QuestionTitleStartX <= 550.0f) {
			titleHoldTimer += elapsed_time;
			g_QuestionTitleRun = false;
		}

		if (titleHoldTimer >= 1.0) {
			g_QuestionTitleRun = true;
			
		}
		if (g_QuestionTitleStartX <= -500.0f) {
			g_QuestionTitleShow = false;
			g_QuestionShown = false;
		}
	}
	

	if (g_QuestionWrongAnwser) {
		double cal = fmod(cnt, 0.5);
		max += elapsed_time;
		if (cal >= 0.25) {
			g_QuestionWrongAlpha = 0.0f;
		}
		else {
			g_QuestionWrongAlpha = 1.0f;
		}
		if (max > 1.5) {
			g_QuestionWrongAlpha = 0.0f;
			g_QuestionWrongAnwser = false;
			max = 0.0;
			g_QuestionShowExplain = true;
		}
	}
	
	if (g_QuestionRightAnwser) {
		double cal = fmod(cnt, 0.5);
		max += elapsed_time;
		if (cal >= 0.25) {
			g_QuestionRightAlpha = 0.0f;
		}
		else {
			g_QuestionRightAlpha = 1.0f;
		}
		if (max > 1.5) {
			g_QuestionRightAlpha = 0.0f;
			g_QuestionRightAnwser = false;
			max = 0.0;
			g_QuestionShowExplain = true;
		}
	}

	if (g_QuestionShowExplain) {
		Question_Explain();
		g_QuestionShowExplain = false;
		g_QeustionExplainTimeCountStart = true;
	}

	if (g_QeustionExplainTimeCountStart) {
		explainTime += elapsed_time;
		if (explainTime >= 4.0) {
			g_QuestionEnd = true;
			g_QeustionExplainTimeCountStart = false;
			g_QuestionTitleShow = true;
			g_QuestionTitleStartX = 1600.0f;
			titleHoldTimer = 0.0;
			explainTime = 0.0;
			Question_Clear();
			Question_NextQuestion();
		}
	}
	
}

void Question_Draw()
{
	if (!g_QuestionEnable) {
		return;
	}

	Sprite_Draw(g_QuestionBGTexId,
		0, Direct3D_GetBackBufferHeight() - 350.0f,
		1600.0f, 350.0f, { 1.0f,1.0f,1.0f,0.7f });

	Sprite_Draw(g_QuestionWrongTexId,
		Direct3D_GetBackBufferWidth() * 0.5f - 250.0f,
		Direct3D_GetBackBufferHeight() * 0.5f - 250.0f,
		500.0f, 500.0f, { 1.0f,1.0f,1.0f,g_QuestionWrongAlpha });

	Sprite_Draw(g_QuestionCorrectTexId,
		Direct3D_GetBackBufferWidth() * 0.5f - 250.0f,
		Direct3D_GetBackBufferHeight() * 0.5f - 250.0f,
		500.0f, 500.0f, { 1.0f,1.0f,1.0f,g_QuestionRightAlpha });

	Sprite_Draw(g_QuestionTitleTexId,
		g_QuestionTitleStartX,
		Direct3D_GetBackBufferHeight() * 0.5f - 300.0f,
		500.0f, 500.0f, { 1.0f,1.0f,1.0f,1.0f });

	Sprite_Draw(g_QuestionEndTextTexId,
		Direct3D_GetBackBufferWidth() * 0.5f - 250.0f,
		g_QuestionEndTextStartY,
		500.0f, 500.0f, { 1.0f,1.0f,1.0f,1.0f });

	Sprite_Draw(g_QuestionHowToPlayTexId,
		50.0f, 50.0f,
		1500.0f, 700.0f, { 1.0f,1.0f,1.0f,g_QuestionHowToPlayAlpha });

	Sprite_Draw(g_QuestionConfirmKeyTexId,
		520.0f, 780.0f,
		500.0f, 75.0f, { 1.0f,1.0f,1.0f,g_QuestionConfirmKeyAlpha });

	Direct3D_DrawAllText();
}

int Question_PickNumber()
{
	return rand();
}

void Question_Show()
{
	Direct3D_AddText(QUESTION_TITLE_NAME,
		QUESTION_TITLE_X, QUESTION_TITLE_Y,
		QUESTION_TITLE_W, QUESTION_TITLE_H,
		QUESTION_TITLE_FONTSIZE, WHITE);

	Direct3D_AddText(questionList[currentQuestion].c_str(),
		g_Questions[currentQuestion].x, g_Questions[currentQuestion].y,
		g_Questions[currentQuestion].w, g_Questions[currentQuestion].h,
		g_Questions[currentQuestion].fontSize, WHITE);

	Direct3D_AddText(choice1List[currentQuestion].c_str(),
		g_Choices1[currentQuestion].x, g_Choices1[currentQuestion].y,
		g_Choices1[currentQuestion].w, g_Choices1[currentQuestion].h,
		g_Choices1[currentQuestion].fontSize, RED);
	Direct3D_AddText(choice2List[currentQuestion].c_str(),
		g_Choices2[currentQuestion].x, g_Choices2[currentQuestion].y,
		g_Choices2[currentQuestion].w, g_Choices2[currentQuestion].h,
		g_Choices2[currentQuestion].fontSize, BLUE);
	Direct3D_AddText(choice3List[currentQuestion].c_str(),
		g_Choices3[currentQuestion].x, g_Choices3[currentQuestion].y,
		g_Choices3[currentQuestion].w, g_Choices3[currentQuestion].h,
		g_Choices3[currentQuestion].fontSize, YELLOW);
	Direct3D_AddText(choice4List[currentQuestion].c_str(),
		g_Choices4[currentQuestion].x, g_Choices4[currentQuestion].y,
		g_Choices4[currentQuestion].w, g_Choices4[currentQuestion].h,
		g_Choices4[currentQuestion].fontSize, GREEN);
	
}

void Question_Explain()
{
	Direct3D_AddText(EXPLAINATION_NAME,
		EXPLAINATION_X, EXPLAINATION_Y,
		EXPLAINATION_W, EXPLAINATION_H,
		EXPLAINATION_FONTSIZE, WHITE);

	Direct3D_AddText(ExplainList[currentQuestion].c_str(),
		g_Expains[currentQuestion].x, g_Expains[currentQuestion].y,
		g_Expains[currentQuestion].w, g_Expains[currentQuestion].h,
		g_Expains[currentQuestion].fontSize, WHITE);

	Direct3D_AddText(SourceList[currentQuestion].c_str(),
		g_Source[currentQuestion].x, g_Source[currentQuestion].y,
		g_Source[currentQuestion].w, g_Source[currentQuestion].h,
		g_Source[currentQuestion].fontSize, WHITE);
	
}

void Question_Clear()
{
	Direct3D_ClearAllText();
}

bool Question_CheckAnswer(int question, int answer)
{
	if (answer == anwserList[question]) {
		return true;
	}
	return false;
}

int Question_CurrentQuestion()
{
	return currentQuestion;
}

bool Question_OnQuestion()
{
	return g_QuestionShown;
}

bool Question_OnExplaination()
{
	return g_QuestionShowExplain;
}

void Question_Shown() {

	g_QuestionShown = true;
}
void Question_Finished() {

	g_QuestionShown = false;
}
void Question_Wrong() {

	g_QuestionWrongAnwser = true;
}
void Question_Correct() {

	g_QuestionRightAnwser = true;
}
void Question_EndExplain() {
	g_QuestionShowExplain = false;
}
void Question_NextQuestion() {
	currentQuestion++;
}
void Question_AddCorrectQuestion() {
	correctQuestion++;
}
bool Question_QuestionIsEnd() {
	return g_QuestionEnd;
}
void Question_QuestionStart() {
	g_QuestionEnd = false;
}
bool Question_SectionEnd() {
	return g_QuestionEnable;
}
bool Question_ShowGameEndText() {
	return g_QuestionEnable;
}
int Question_GetCorrectQuestion() {
	return correctQuestion;
}
int Question_GetTotalPlayTime() {
	return (int)g_QuestionTotalPlayTime;
}
void Question_SetGameEnd() {
	g_QuestionGameEndTextShow = true;
}
void Question_SetTotalPlayTime() {
	g_QuestionTotalPlayTime = cnt;
}
void Question_StartQuestionTitleShowSound() {
	g_QuestionTitleShowSoundStart = true;
}
