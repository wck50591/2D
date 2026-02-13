// ========================================================================
//    Name : question (question.h)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#ifndef QUESTION_H
#define QUESTION_H
#include <string>
#include <d2d1.h>

static constexpr int QUESTION_MAX = 10;

static const std::wstring QUESTION_TITLE_NAME = L"問題";
static constexpr float QUESTION_TITLE_X = 55.0f;
static constexpr float QUESTION_TITLE_Y = 560.0f;
static constexpr float QUESTION_TITLE_W = 200.0f;
static constexpr float QUESTION_TITLE_H = 100.0f;
static constexpr float QUESTION_TITLE_FONTSIZE = 60.0f;

static const std::wstring EXPLAINATION_NAME = L"解説";
static constexpr float EXPLAINATION_X = 55.0f;
static constexpr float EXPLAINATION_Y = 560.0f;
static constexpr float EXPLAINATION_W = 200.0f;
static constexpr float EXPLAINATION_H = 100.0f;
static constexpr float EXPLAINATION_FONTSIZE = 60.0f;

static const std::wstring questionList[] = {
	L"HAL東京の校長室は何階？",
	L"10進数の[111]の2進数は？",
	L"富士山の高さは？",
	L"三色団子の団子の順番は？",
	L"日本一番大きい花火玉の直径？",
	L"人類が月に降り立った際に残された最初の言葉？",
	L"日本一番古い木造建築(創建年)？",
	L"世界一お金持ち？(2025年まで)",
	L"日本の都道府県の面積一番大きい？",
	L"このゲームどう思う？",
};

static const std::wstring choice1List[] = {
	L"3階",
	L"1000 1000",
	L"4192m",
	L"白、ピンク、緑",
	L"約3尺",
	L"これは【人間】にとっては小さな一歩だが、\n【人類】にとっては偉大な跳躍だ。",
	L"京都-清水寺",
	L"Tesla\nイーロン・マスク\n(Elon Musk)",
	L"福島県",
	L"面白い",
};

static const std::wstring choice2List[] = {
	L"30階",
	L"0011 1010",
	L"5280m",
	L"ピンク、白、緑",
	L"約4尺",
	L"これは【人類】にとっては小さな一歩だが、\n【人間】にとっては偉大な跳躍だ。",
	L"東京-浅草寺",
	L"Facebook\nマーク・ザッカーバーグ\n(Mark Zuckerberg)",
	L"岩手県",
	L"簡単",
};
static const std::wstring choice3List[] = {
	L"50階",
	L"0110 1100",
	L"3776m",
	L"白、緑、ピンク",
	L"約5尺",
	L"これは【人類】にとっては小さな一歩だが、\n【人類】にとっては偉大な跳躍だ。",
	L"奈良-飛鳥寺",
	L"Microsoft\nビル・ゲイツ\n(Bill Gates)",
	L"北海道",
	L"つまんない",
};
static const std::wstring choice4List[] = {
	L"いない",
	L"0110 1111",
	L"2983m",
	L"緑、ピンク、白",
	L"約6尺",
	L"これは【人間】にとっては小さな一歩だが、\n【人間】にとっては偉大な跳躍だ。",
	L"大阪-四天王寺",
	L"Amazon\nジェフ・ベゾス\n(Jeff Bezos)",
	L"長野県",
	L"クソゲー",
};

static const std::wstring ExplainList[] = {
	L"正解：30階\nとある偉い人の後ろにあるらしい_(:3」 ∠)_",
	L"正解：0110 1111\n一番下の桁は１ですので、奇数です。ヽ(‘ ∇‘ )ノ",
	L"正解：3776m\n高い高い(*ﾟ▽ﾟ)ﾉ",
	L"正解：ピンク、白、緑\n順番はいろいろな解説があるらしい。\n団子がおいしい(*´ω｀*)",
	L"正解：約4尺\nたまや〜(^Д^)",
	L"正解：これは【人間】にとっては小さな一歩だが、\n【人類】にとっては偉大な跳躍だ。\n人類はすごいね！(^▽^)o",
	L"正解：大阪-四天王寺（593年）\n古いね(∵`)",
	L"正解：Tesla\nイーロン・マスク\n(Elon Musk) ($342 B)\n少しくれませんか(ﾟ∀ﾟ )",
	L"正解：北海道\n行ったことがある？|ω·）",
	L"正解：全部\nプレイしてくれて、ありがとう(≧∇≦*)",
};

static const std::wstring SourceList[] = {
	L"参考：HAL東京二番目の人から",
	L"参考：自分",
	L"参考：ウィキペディア",
	L"参考：日本菓子専門学校",
	L"参考：ウィキペディア",
	L"参考：ウィキペディア",
	L"参考：ウィキペディア",
	L"参考：Forbes フォーブス",
	L"参考：ウィキペディア",
	L"参考：自分",
};

static const int anwserList[] = {
	2,
	4,
	3,
	2,
	2,
	1,
	4,
	1,
	3,
	1,
};

struct QuestionTitle {
	const std::wstring name;
};

struct Question {
	float x, y, w, h;
	float fontSize;
};

struct Choice {
	float x, y, w, h;
	float fontSize;
};

struct Explain {
	float x, y, w, h;
	float fontSize;
};

struct Source {
	float x, y, w, h;
	float fontSize;
};

static Question g_Questions[]{
	{220.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{200.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{400.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{200.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{100.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{200.0f, 640.0f, 1600.0f, 300.0f, 60.0f},
	{100.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{100.0f, 640.0f, 1600.0f, 300.0f, 100.0f},
	{150.0f, 640.0f, 1600.0f, 300.0f, 80.0f},
	{400.0f, 640.0f, 1600.0f, 300.0f, 80.0f},
};

static Choice g_Choices1[]{
	{100.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{70.0f, 710.0f, 1600.0f, 300.0f, 40.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{100.0f, 750.0f, 600.0f, 300.0f, 40.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{100.0f, 780.0f, 600.0f, 300.0f, 80.0f},
};

static Choice g_Choices2[]{
	{450.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{450.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{450.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{500.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{500.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{850.0f, 710.0f, 1600.0f, 300.0f, 40.0f},
	{500.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{450.0f, 750.0f, 600.0f, 300.0f, 40.0f},
	{450.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{450.0f, 780.0f, 600.0f, 300.0f, 80.0f},
};

static Choice g_Choices3[]{
	{900.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{800.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{800.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{850.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{850.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{70.0f, 800.0f, 1600.0f, 300.0f, 40.0f},
	{850.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{850.0f, 750.0f, 600.0f, 300.0f, 40.0f},
	{850.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{750.0f, 780.0f, 600.0f, 300.0f, 80.0f},
};

static Choice g_Choices4[]{
	{1300.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{850.0f, 800.0f, 1600.0f, 300.0f, 40.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 50.0f},
	{1200.0f, 750.0f, 600.0f, 300.0f, 40.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 80.0f},
	{1200.0f, 780.0f, 600.0f, 300.0f, 80.0f},
};

static Question g_Expains[]{
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
	{50.0f, 650.0f, 1600.0f, 300.0f, 60.0f},
};

static Question g_Source[]{
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
	{1150.0f, 850.0f, 500.0f, 300.0f, 30.0f},
};

void Question_Initialize();
void Question_Finalize();

void Question_Update(double elapsed_time);
void Question_Draw();

int Question_PickNumber();
void Question_Show();
void Question_Explain();
void Question_Clear();

bool Question_CheckAnswer(int question, int answer);
int Question_CurrentQuestion();
bool Question_OnQuestion();
bool Question_OnExplaination();
void Question_Shown();
void Question_Finished();

void Question_Wrong();
void Question_Correct();
void Question_EndExplain();
void Question_NextQuestion();
void Question_AddCorrectQuestion();
bool Question_QuestionIsEnd();
void Question_QuestionStart();
bool Question_SectionEnd();

int Question_GetCorrectQuestion();
int Question_GetTotalPlayTime();
void Question_SetGameEnd();
void Question_SetTotalPlayTime();
void Question_StartQuestionTitleShowSound();

#endif // !Question_H