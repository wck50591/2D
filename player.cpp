// ========================================================================
//    Name : player (player.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "player.h"
#include "bullet.h"
#include "DirectXMath.h"
using namespace DirectX;

#include "sprite.h"
#include "texture.h"
#include "collision.h"

#include "key_logger.h"
#include "direct3d.h"

#include "Audio.h"

#include "debug_text.h"
#include <sstream>

static XMFLOAT2 g_PlayerPosition = {};
static XMFLOAT2 g_PlayerVelocity = {};
static int g_PlayerTexId = -1;
static constexpr Circle g_PlayerCollision = { {32.0f, 32.0f}, 32.0f };
static bool g_PlayerCollisionEnable = true;
static bool g_PlayerEnable = true;
static int g_BulletShotSoundId = -1;

static double g_PlayerCollisionTimer = 1.0;
static double g_PlayerSkillCounter = 0.0;

void Player_Initialize(const XMFLOAT2& position)
{
	g_PlayerEnable = true;
	g_PlayerCollisionEnable = true;
	g_PlayerPosition = position;
	g_PlayerVelocity = { 0.0f, 0.0f };
	g_PlayerTexId = Texture_Load(L"resource/texture/player.png",TRUE);

	g_BulletShotSoundId = LoadAudio("resource/sound/se/shoot.wav");
	

	g_PlayerCollisionTimer = 1.0;
}

void Player_Finalize()
{

	UnloadAudio(g_BulletShotSoundId);
}

void Player_Update(double elapsed_time)
{
	if (!g_PlayerEnable) {
		return;
	}

	XMVECTOR position = XMLoadFloat2(&g_PlayerPosition);
	XMVECTOR velocity = XMLoadFloat2(&g_PlayerVelocity);

	XMVECTOR direction = {};

	//
	if (KeyLogger_IsPressed(KK_W)) {
		direction += {0.0f, -1.0f};
	}
	if (KeyLogger_IsPressed(KK_A)) {
		direction += {-1.0f, 0.0f};
	}
	if (KeyLogger_IsPressed(KK_S)) {
		direction += {0.0f, 1.0f};
	}
	if (KeyLogger_IsPressed(KK_D)) {
		direction += {1.0f, 0.0f};
	}

	direction = XMVector2Normalize(direction);

	//fix player in game screen
	if (g_PlayerPosition.x <= 0.0f) {
		velocity = { 0.0f, g_PlayerVelocity.y };
		position = { 0.0f, g_PlayerPosition.y };
	}
	if (g_PlayerPosition.y <= 0.0f) {
		velocity = { g_PlayerVelocity.x, 0.0f };
		position = { g_PlayerPosition.x, 0.0f };
	}
	if (g_PlayerPosition.x >= Direct3D_GetBackBufferWidth() - 64.0f) {
		velocity = { 0.0f, g_PlayerVelocity.y };
		position = { (float)Direct3D_GetBackBufferWidth() - 64.0f, g_PlayerPosition.y };
	}
	if (g_PlayerPosition.y >= 600.0f - 64.0f) {
		velocity = { g_PlayerVelocity.x, 0.0f };
		position = { g_PlayerPosition.x, 600.0f - 64.0f };
	}

	velocity += direction * 6000000.0f / 2500.0f * (float)elapsed_time;
	position += velocity * (float)elapsed_time;
	velocity += -velocity * 4.0f * (float)elapsed_time;

	XMStoreFloat2(&g_PlayerPosition, position);
	XMStoreFloat2(&g_PlayerVelocity, velocity);

	if (KeyLogger_IsTrigger(KK_SPACE)) {
		Bullet_Create({g_PlayerPosition.x,g_PlayerPosition.y + 16.0f});
		PlayAudio(g_BulletShotSoundId);
	}

}

void Player_Draw()
{
	if (!g_PlayerEnable) {
		return;
	}

	Sprite_Draw(g_PlayerTexId, 
		g_PlayerPosition.x, g_PlayerPosition.y,
		64.0f, 64.0f);

#if defined(DEBUG) || defined(_DEBUG)

	if (!g_PlayerCollisionEnable) {
		return;
	}
	Collision_DebugDraw(Player_GetCollision());

#endif
	
}

bool Player_IsEnable()
{
	return g_PlayerEnable;
}

Circle Player_GetCollision()
{
	float cx = g_PlayerPosition.x + g_PlayerCollision.center.x;
	float cy = g_PlayerPosition.y + g_PlayerCollision.center.y;

	return { { cx, cy }, g_PlayerCollision.radius };
}

void Player_Destory()
{
	g_PlayerEnable = false;
	
}

bool Player_CollisionIsEnable()
{
	return g_PlayerCollisionEnable;
}

void Player_SkillCharge()
{
	if (g_PlayerSkillCounter >= 10.0) {
		g_PlayerSkillCounter = 10.0;
	}
	else {
		g_PlayerSkillCounter += 0.2;
	}
}
