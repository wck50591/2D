// ========================================================================
//    Name : enemy bullet (enemy_bullet.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "enemy_bullet.h"

#include <DirectXMath.h>
using namespace DirectX;

#include "direct3d.h"
#include "Texture.h"
#include "sprite.h"
#include "collision.h"

struct EnemyBullet
{
	XMFLOAT2 position;
	XMFLOAT2 velocity;
	double lifeTime;
	bool isEnable;
	Circle collision;
};

static EnemyBullet g_EnemyBullets[ENEMY_BULLET_MAX] = {};
static int g_EnemyBulletTexId = -1;

void EnemyBullet_Initialize()
{
	for (EnemyBullet& eb : g_EnemyBullets) {
		eb.isEnable = false;
	}

	g_EnemyBulletTexId = Texture_Load(L"resource/texture/enemy_bullet.png", TRUE);
}

void EnemyBullet_Finalize()
{
}

void EnemyBullet_Update(double elapsed_time)
{
	for (EnemyBullet& eb : g_EnemyBullets) {

		if (!eb.isEnable) {
			continue;
		}

		XMVECTOR position = XMLoadFloat2(&eb.position);
		XMVECTOR velocity = XMLoadFloat2(&eb.velocity);

		position += velocity * (float)elapsed_time;

		XMStoreFloat2(&eb.position, position);
		XMStoreFloat2(&eb.velocity, velocity);

		eb.lifeTime += elapsed_time;

		if (eb.lifeTime >= 5.0f) {
			eb.isEnable = false;
		}

		if (eb.position.x < 0) {
			eb.isEnable = false;
		}
	}
}

void EnemyBullet_Draw()
{
	int i = 0;

	for (EnemyBullet& eb : g_EnemyBullets) {

		i++;

		if (!eb.isEnable) {
			continue;
		}

		Sprite_Draw(g_EnemyBulletTexId, eb.position.x, eb.position.y, 32.0f, 32.0f);

#if defined(DEBUG) || defined(_DEBUG)
		Collision_DebugDraw(EnemyBullet_GetCollision(i - 1));
#endif
	}
}

void EnemyBullet_Create(const DirectX::XMFLOAT2& position)
{
	for (EnemyBullet& eb : g_EnemyBullets) {

		if (eb.isEnable) {
			continue;
		}

		eb.isEnable = true;
		eb.lifeTime = 0.0;
		eb.position = position;
		eb.velocity = { -400.0f, 0.0f };
		eb.collision = { { 16.0f, 16.0f }, 16.0f };

		break;
	}
}

bool EnemyBullet_IsEnable(int index)
{
	return g_EnemyBullets[index].isEnable;
}

Circle EnemyBullet_GetCollision(int index)
{
	float cx = g_EnemyBullets[index].collision.center.x + g_EnemyBullets[index].position.x;
	float cy = g_EnemyBullets[index].collision.center.y + g_EnemyBullets[index].position.y;
	return { { cx, cy }, g_EnemyBullets[index].collision.radius };
}

void EnemyBullet_Destory(int index)
{
	g_EnemyBullets[index].isEnable = false;
	g_EnemyBullets[index].position = {-100.0f, -100.0f};
}
