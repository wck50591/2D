// ========================================================================
//    Name : show score (score.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "Score.h"
#include "direct3d.h"
#include "Texture.h"
#include "sprite.h"
#include <algorithm>

static Score g_Scores[SCORE_MAX];
static float g_ScoresX[SCORE_MAX] = {950.0f, 950.0f, 950.0f};
static float g_ScoresY[SCORE_MAX] = {220.0f, 280.0f, 530.0f};
static int g_ScoresDigit[SCORE_MAX] = {5,5,5};

static constexpr int SCORE_FONT_WIDTH = 39;
static constexpr int SCORE_FONT_HEIGHT = 51;

static int g_ScoreAddSpeed = 100;

void Score_Initialize()
{

	int cnt = 0;
	for (Score& s : g_Scores) {
		s.score = 0;
		s.viewScore = 0;
		s.counterStop = 1;
		s.x = g_ScoresX[cnt];
		s.y = g_ScoresY[cnt];
		s.digit = g_ScoresDigit[cnt];
		s.alpha = 0.0f;
		s.texId = Texture_Load(L"resource/texture/scoreText.png", TRUE);

		for (int i = 0; i < s.digit; i++) {
			s.counterStop *= 10;
		}
		s.counterStop--;
		cnt++;
	}
}

void Score_Finalize()
{

}

void Score_Update()
{
	for (Score& s : g_Scores) {
		s.viewScore = std::min(s.viewScore + g_ScoreAddSpeed, s.score);
	}
}

void Score_Draw()
{
	for (const Score& s : g_Scores) {

		unsigned int temp = std::min(s.viewScore, s.counterStop);

		for (int i = 0; i < s.digit; i++) {

			int n = temp % 10;

			float x = s.x + (s.digit - 1 - i) * SCORE_FONT_WIDTH;

			Sprite_Draw(s.texId,
				x, s.y,
				SCORE_FONT_WIDTH * n, 0,
				SCORE_FONT_WIDTH, SCORE_FONT_HEIGHT,
				{ 0.3f,0.5f,0.1f , s.alpha });

			temp /= 10;
		}
	}
}

void Score_AddScore(int cnt, int score)
{
	g_Scores[cnt].viewScore = g_Scores[cnt].score;
	g_Scores[cnt].score += score;
}

void Score_Reset()
{
	for (Score& s : g_Scores) {
		s.score = 0;
	}
}

void Score_ShowScore(int cnt) {
	g_Scores[cnt].alpha = 1.0f;
}

void Score_ChangeAddSpeed(int speed) {
	g_ScoreAddSpeed = speed;
}