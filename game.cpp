// ========================================================================
//    Name : main game (game.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "game.h"
#include "player.h"
#include "bg.h"
#include "bullet.h"
#include "enemy_bullet.h"
#include "enemy.h"
#include "enemy_spawner.h"
#include "Key_logger.h"
#include "Fade.h"
#include "Texture.h"
#include "Question.h"
#include "Result.h"
#include "scene.h"
#include "sprite.h"


#include "Audio.h"
#include "direct3d.h"
#include <sstream>

//“–‚½‚è”»’è
void hitJudgementBulletVsEnemy();
void hitJudgementPlayerVsEnemy();
void hitJudgementEnemyBulletVsPlayer();

void timerReset();
void lineAlphaShow();
void lineAlphaReset();

static int g_BgmId = -1;
static int g_GameCorrectSeId = -1;
static int g_GameWrongSeId = -1;
static int g_PlayerDestroySoundId = -1;

static int g_GameRedLineTexId = -1;
static int g_GameBlueLineTexId = -1;
static int g_GameYellowLineTexId = -1;
static int g_GameGreenLineTexId = -1;

static float g_GameRedLineAlpha = 0.0f;
static float g_GameBlueLineAlpha = 0.0f;
static float g_GameYellowLineAlpha = 0.0f;
static float g_GameGreenLineAlpha = 0.0f;

static int g_GameTitleKeyTexId = -1;
static float g_GameTitleKeyAlpha = 0.0f;


static int g_GameWrongAnwser = 0;
static bool g_GameStart = false;
static double g_GameCurrentPlayTime = 0.0;
static double g_GameEnemyGenTime = 0.0;
static double g_GameQeustionEnemyGenTime = 0.0;
static double g_GameDelayTimerBetweenQuestion = 0.0;
static bool g_GameQuestionExplain = false;
static bool g_GameResultFadeStart = true;
static bool g_GameQuestionShow = true;
static bool g_GameQuestionEnemyShow = true;
static bool g_GameQuestionEnemyPositionCheck = true;
static bool g_GameShowResult = false;


void Game_Initialize()
{
	srand((unsigned)time(nullptr));

	Bg_Initialize();

	Fade_Initialize();
	Player_Initialize({100.0f,450.0f - 64.0f});
	Bullet_Initialize();
	Enemy_Initialize();
	EnemySpawner_Initialize();
	EnemyBullet_Initialize();
	Question_Initialize();
	Result_Initialize();

	g_BgmId = LoadAudio("resource/sound/bgm/thinking time.wav");

	g_GameCorrectSeId = LoadAudio("resource/sound/se/correct.wav");
	g_GameWrongSeId = LoadAudio("resource/sound/se/wrong.wav");
	g_PlayerDestroySoundId = LoadAudio("resource/sound/se/destroy.wav");

	g_GameRedLineTexId = Texture_Load(L"resource/texture/red_line.png", TRUE);
	g_GameBlueLineTexId = Texture_Load(L"resource/texture/blue_line.png", TRUE);
	g_GameYellowLineTexId = Texture_Load(L"resource/texture/yellow_line.png", TRUE);
	g_GameGreenLineTexId = Texture_Load(L"resource/texture/green_line.png", TRUE);

	g_GameTitleKeyTexId = Texture_Load(L"resource/texture/title_key.png", TRUE);

	g_GameRedLineAlpha = 0.0f;
	g_GameBlueLineAlpha = 0.0f;
	g_GameYellowLineAlpha = 0.0f;
	g_GameGreenLineAlpha = 0.0f;

	g_GameTitleKeyAlpha = 0.0f;


	Fade_Start(1.0, false);
	g_GameStart = false;
	g_GameResultFadeStart = true;

	g_GameWrongAnwser = 0;
	g_GameCurrentPlayTime = 0.0;
	g_GameEnemyGenTime = 0.0;
	g_GameQeustionEnemyGenTime = 0.0;
	g_GameDelayTimerBetweenQuestion = 0.0;
	g_GameQuestionShow = true;
	g_GameQuestionEnemyShow = false;
	g_GameShowResult = false;
	g_GameQuestionEnemyPositionCheck = false;
}

void Game_Finalize()
{
	
	UnloadAudio(g_PlayerDestroySoundId);
	UnloadAudio(g_GameWrongSeId);
	UnloadAudio(g_GameCorrectSeId);
	UnloadAudio(g_BgmId);

	Result_Finalize();
	Question_Finalize();
	EnemyBullet_Finalize();
	EnemySpawner_Finalize();
	Enemy_Finalize();
	Bullet_Finalize();
	Player_Finalize();
	Fade_Finalize();

	Bg_Finalize();
}

void Game_Update(double elapsed_time)
{
	
	if (!Question_SectionEnd() && g_GameResultFadeStart) {
		Fade_Half_Start(2.0, true, { 0.0f, 0.0f, 0.0f });
		Player_Destory();
		Question_Shown();
		Enemy_ClearAllEnemy();
		for (int ebi = 0; ebi < ENEMY_BULLET_MAX; ebi++) {
			EnemyBullet_Destory(ebi);
		}
		g_GameResultFadeStart = false;
		g_GameShowResult = true;
	}

	if (g_GameShowResult) {
		if (Fade_GetState() == FADE_STATE_FINISHED_HALF_OUT) {
			AudioFadeHalf(g_BgmId);
			Result_Update(elapsed_time);
		}

		if (Result_IsAllTextShown()) {
			g_GameTitleKeyAlpha = 1.0f;
			if (KeyLogger_IsTrigger(KK_ENTER)) {
				g_GameShowResult = false;
				g_GameStart = false;
				Scene_Change(SCENE_TITLE);
			}
		}
		
	}

	if (!g_GameStart && Fade_GetState() == FADE_STATE_FINISHED_IN) {
		PlayAudio(g_BgmId, true);
		g_GameStart = true;
	}


	if (!Question_OnQuestion()) {
		g_GameEnemyGenTime += elapsed_time;
		
		if (g_GameQuestionShow) {

			Question_Show();

			lineAlphaShow();

			g_GameQuestionShow = false;
			g_GameQuestionEnemyShow = true;
		}
		if (g_GameQuestionEnemyShow) {
			g_GameQeustionEnemyGenTime += elapsed_time;
			if (g_GameQeustionEnemyGenTime >= 3.0) {

				EnemySpawner_Create({ 1600.0f,50.0f}, ENEMY_TYPE_RED, g_GameCurrentPlayTime, 0.5, 1);
				EnemySpawner_Create({ 1600.0f,200.0f}, ENEMY_TYPE_BLUE, g_GameCurrentPlayTime, 0.5, 1);
				EnemySpawner_Create({ 1600.0f,350.0f}, ENEMY_TYPE_YELLOW, g_GameCurrentPlayTime, 0.5, 1);
				EnemySpawner_Create({ 1600.0f,500.0f}, ENEMY_TYPE_GREEN, g_GameCurrentPlayTime, 0.5, 1);
				

				g_GameQuestionEnemyPositionCheck = true;
				g_GameQuestionEnemyShow = false;
				g_GameQeustionEnemyGenTime = 0.0;
			}
		}

		if (g_GameQuestionEnemyPositionCheck) {
			for (int ei = 0; ei < ENEMY_MAX; ei++) {
				if (Enemy_IsEnable(ei) &&
					Enemy_TypeId(ei) == ENEMY_TYPE_RED &&
					Enemy_PositionX(ei) <= -ENEMY_WIDTH) {
					
					lineAlphaReset();
					PlayAudio(g_GameWrongSeId, false);
					Question_Wrong();
					g_GameWrongAnwser++;
					Question_StartQuestionTitleShowSound();
					g_GameQuestionShow = true;
					g_GameEnemyGenTime = 0.0;
					Question_Shown();
					Enemy_ClearAllEnemy();
					Question_Clear();
					timerReset();

					for (int ebi = 0; ebi < ENEMY_BULLET_MAX; ebi++) {
						EnemyBullet_Destory(ebi);
					}

					g_GameQuestionEnemyPositionCheck = false;
				}
			}
		}

		if (g_GameEnemyGenTime >= ( 3.0 - (g_GameWrongAnwser * 0.4))) {
			float y = (rand() % 300) + 100.0f;
			EnemySpawner_Create({ 1600.0f,y }, ENEMY_TYPE_PRUPLE, g_GameCurrentPlayTime, 1, 1);
			
			g_GameEnemyGenTime = 0.0;
		}
		
	}

	if (Question_QuestionIsEnd()) {
		timerReset();
	}

	Bg_Update(elapsed_time);
	EnemySpawner_Update(elapsed_time);
	Player_Update(elapsed_time);
	Bullet_Update(elapsed_time);
	Enemy_Update(elapsed_time);
	EnemyBullet_Update(elapsed_time);
	Question_Update(elapsed_time);
	Fade_Update(elapsed_time);

	hitJudgementEnemyBulletVsPlayer();
	hitJudgementBulletVsEnemy();
	hitJudgementPlayerVsEnemy();

	g_GameCurrentPlayTime += elapsed_time;
}

void Game_Draw()
{
	Bg_Draw();

	Sprite_Draw(g_GameRedLineTexId,
		0, 50.0f,
		1600.0f, 64.0f, { 1.0f,1.0f,1.0f,g_GameRedLineAlpha });
	Sprite_Draw(g_GameBlueLineTexId,
		0, 200.0f,
		1600.0f, 64.0f, { 1.0f,1.0f,1.0f,g_GameBlueLineAlpha });
	Sprite_Draw(g_GameYellowLineTexId,
		0, 350.0f,
		1600.0f, 64.0f, { 1.0f,1.0f,1.0f,g_GameYellowLineAlpha });
	Sprite_Draw(g_GameGreenLineTexId,
		0, 500.0f,
		1600.0f, 64.0f, { 1.0f,1.0f,1.0f,g_GameGreenLineAlpha });

	Enemy_Draw();
	EnemyBullet_Draw();
	Bullet_Draw();
	Player_Draw();
	Question_Draw();
	Fade_Draw();
	Result_Draw();

	Sprite_Draw(g_GameTitleKeyTexId,
		1190.0f, 840.0f,
		400.0f, 50.0f, { 1.0f,1.0f,1.0f,g_GameTitleKeyAlpha });
}

void hitJudgementBulletVsEnemy()
{
	for (int bi = 0; bi < BULLET_MAX; bi++) {
		
		if (!Bullet_IsEnable(bi)) {
			continue;
		}

		for (int ei = 0; ei < ENEMY_MAX; ei++) {

			if (!Enemy_IsEnable(ei)) {
				continue;
			}

			if (Collision_IsOverlapCircle(
				Bullet_GetCollision(bi),
				Enemy_GetCollision(ei))) {

				//
				// ƒqƒbƒg
				Bullet_Destory(bi);
				Enemy_Damege(ei);

				
			}

			if (Enemy_CheckHP(ei) == 0) {

				if (Enemy_TypesAnwser(ei) == 0) {
					PlayAudio(g_PlayerDestroySoundId, false);
					return;
				}

				lineAlphaReset();

				for (int ebi = 0; ebi < ENEMY_BULLET_MAX; ebi++) {
					EnemyBullet_Destory(ebi);
				}

				if (Question_CurrentQuestion() == 9) {
					PlayAudio(g_GameCorrectSeId, false);
					Question_Correct();
					Question_AddCorrectQuestion();
				}
				else {
					if (Question_CheckAnswer(Question_CurrentQuestion(),
						Enemy_TypesAnwser(ei))) {

						PlayAudio(g_GameCorrectSeId, false);
						Question_Correct();
						Question_AddCorrectQuestion();
					}
					else {
						PlayAudio(g_GameWrongSeId, false);
						Question_Wrong();
						g_GameWrongAnwser++;
					}
				}
				Question_StartQuestionTitleShowSound();
				g_GameQuestionShow = true;
				g_GameEnemyGenTime = 0.0;
				Question_Shown();
				Enemy_ClearAllEnemy();
				Question_Clear();
				timerReset();
			}
			
		}
	}
}

void hitJudgementPlayerVsEnemy()
{
	if (!Player_IsEnable()) {
		return;
	}

	if (!Player_CollisionIsEnable()) {
		return;
	}

	for (int ei = 0; ei < ENEMY_MAX; ei++) {
		if (!Enemy_IsEnable(ei)) {
			continue;
		}

		if (Collision_IsOverlapCircle(
			Player_GetCollision(),
			Enemy_GetCollision(ei))) {

			//
			// ƒqƒbƒg
			Player_Destory();
			PlayAudio(g_PlayerDestroySoundId, false);
			Enemy_Destory(ei);
			Question_SetTotalPlayTime();
			Question_SetGameEnd();
			Question_Clear();
		}
	}
}

void hitJudgementEnemyBulletVsPlayer()
{
	if (!Player_IsEnable()) {
		return;
	}

	for (int ebi = 0; ebi < ENEMY_BULLET_MAX; ebi++) {

		if (Collision_IsOverlapCircle(
			Player_GetCollision(),
			EnemyBullet_GetCollision(ebi))) {

			//
			// ƒqƒbƒg
			if (!Player_CollisionIsEnable()) {
				Player_SkillCharge();
			}
			else {
				Player_Destory();
				PlayAudio(g_PlayerDestroySoundId, false);
				Question_SetTotalPlayTime();
				EnemyBullet_Destory(ebi);
				Question_SetGameEnd();
				Question_Clear();
			}
		}
	}
}
void timerReset() {
	g_GameDelayTimerBetweenQuestion = 0.0;
}

void lineAlphaShow() {
	g_GameRedLineAlpha = 0.2f;
	g_GameBlueLineAlpha = 0.2f;
	g_GameYellowLineAlpha = 0.2f;
	g_GameGreenLineAlpha = 0.2f;
}

void lineAlphaReset() {
	g_GameRedLineAlpha = 0.0f;
	g_GameBlueLineAlpha = 0.0f;
	g_GameYellowLineAlpha = 0.0f;
	g_GameGreenLineAlpha = 0.0f;
}