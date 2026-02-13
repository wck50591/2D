// ========================================================================
//    Name : main (main.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include <SDKDDKVer.h>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include "game_window.h"
#include "direct3d.h"
#include "shader.h"
#include "sprite.h"
#include "Texture.h"
#include "sprite_anim.h"
#include "fade.h"
#include "collision.h"
#include "debug_text.h"
#include <sstream>
#include "system_timer.h"

#include "Audio.h"
#include "key_logger.h"
#include "mouse.h"

#include "scene.h"

#include <d2d1.h>
#include <dwrite.h>

int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int nCmdShow)
{
	(void)CoInitializeEx(nullptr, COINIT_MULTITHREADED);

	//DPIスケーリング
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

	HWND hWnd = GameWindow_Create(hInstance);

	SystemTimer_Initialize();
	KeyLogger_Initialize();
	Mouse_Initialize(hWnd);
	InitAudio();

	Direct3D_Initialize(hWnd);

	Shader_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	Texture_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	Sprite_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	SpriteAnim_Initialize();
	//Fade_Initialize();
	Scene_Initialize();
	Mouse_SetVisible(false);


#if defined(DEBUG) || defined(_DEBUG)
	hal::DebugText dt(Direct3D_GetDevice(), Direct3D_GetContext(),
		L"consolab_ascii_512.png",
		Direct3D_GetBackBufferWidth(), Direct3D_GetBackBufferHeight(),
		0.0f, 0.0f, // offset
		0, 0,
		0.0f, 16.0f);

	Collision_DebugInitialize(Direct3D_GetDevice(), Direct3D_GetContext());
#endif


	ShowWindow(hWnd, nCmdShow);

	//ShowWindow(hWnd, SHOW_FULLSCREEN);
	UpdateWindow(hWnd);

	// fps,フレーム計測用
	double exec_last_time = SystemTimer_GetTime();
	double fps_last_time = exec_last_time;
	double current_time = 0.0;
	ULONG frame_count = 0;
	double fps = 0.0;

	/* メッセージ & ゲームループ */
	MSG msg = {};

	do {
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) { // ウィンドウメッセージが来ていたら 
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else { // ゲームの処理 

			//fps計測
			current_time = SystemTimer_GetTime(); //システム時刻を取得
			double elapsed_time = current_time - fps_last_time; // fps計測用の経過時間を計算

			if (elapsed_time >= 1.0) // 1秒ごとの計算
			{
				fps = frame_count / elapsed_time;
				fps_last_time = current_time;
				frame_count = 0;
			}

			// 1/60秒ごとに
			elapsed_time = current_time - exec_last_time;
			if (elapsed_time >= (1.0 / 60.0)) {
				//if (true) {
				exec_last_time = current_time;

				//ゲームび更新
				KeyLogger_Update();

				Scene_Update(elapsed_time);
				SpriteAnim_Update(elapsed_time);
				//Fade_Update(elapsed_time);

				//ゲームの絵画	
				Direct3D_Clear();

				
				Sprite_Begin();
				
				Scene_Draw();
				//Fade_Draw();

#if defined(DEBUG) || defined(_DEBUG)
				std::stringstream ss;
				ss << "fps : " << fps << std::endl;
				dt.SetText(ss.str().c_str());

				dt.Draw();
				dt.Clear();
#endif
				//Direct3D_DrawText(L"Hello Direct3D + DirectWrite!", 50, 50, 600, 200, D2D1::ColorF(D2D1::ColorF::Yellow));

				

				Direct3D_Present();

				Scene_Refresh();

				frame_count++;
			}
		}

	} while (msg.message != WM_QUIT);

#if defined(DEBUG) || defined(_DEBUG)
	Collision_DebugFinalize();
#endif

	Scene_Finalize();

	//Fade_Finalize();
	SpriteAnim_Finalize();
	Sprite_Finalize();
	Texture_Finalize();
	Shader_Finalize();
	Direct3D_Finalize();

	UninitAudio();
	Mouse_Finalize();

	return (int)msg.wParam;
}

