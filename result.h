// ========================================================================
//    Name : game result (result.h)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#ifndef RESULT_H
#define RESULT_H

#include <string>

static constexpr int RESULT_TEXT_MAX = 8;
static constexpr int RESULT_MAX = 2;
struct ResultText {
	const std::wstring name;
	float x, y, w, h;
	float fontSize;
};

static ResultText g_ResultTexts[]{
	{L"åãâ ",700.0f, 90.0f, 500.0f, 300.0f, 80.0f},
	{L"ê∂ë∂éûä‘",450.0f, 220.0f, 500.0f, 300.0f, 50.0f},
	{L"a",700.0f, 225.0f, 500.0f, 300.0f, 40.0f},
	{L"ê≥â",450.0f, 280.0f, 500.0f, 300.0f, 50.0f},
	{L"a",700.0f, 290.0f, 500.0f, 300.0f, 40.0f},
	{L"ëçì_",450.0f, 520.0f, 500.0f, 300.0f, 70.0f},
	{L"ï]âø",700.0f, 600.0f, 500.0f, 300.0f, 80.0f},
	{L"a",450.0f, 710.0f, 1000.0f, 300.0f, 60.0f},
};

void Result_Initialize();
void Result_Finalize();
void Result_Update(double elapsed_time);
void Result_Draw();

void Result_ShowBG();
void Result_ShowText(int number);
void Result_CalculateScore();
bool Result_IsStart();
void Result_End();
bool Result_IsAllTextShown();

#endif //RESULT_H