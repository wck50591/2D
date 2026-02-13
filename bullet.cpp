// ========================================================================
//    Name : player bullet (bullet.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "bullet.h"

#include <DirectXMath.h>
using namespace DirectX;

#include "direct3d.h"
#include "Texture.h"
#include "sprite.h"
#include "collision.h"

struct Bullet 
{
	XMFLOAT2 position;
	XMFLOAT2 velocity;
	double lifeTime;
	bool isEnable;
	Circle collision;
};

static Bullet g_Bullets[BULLET_MAX] = {};
static int g_BulletTexId = -1;

void Bullet_Initialize()
{
	for (Bullet& b : g_Bullets) {
		b.isEnable = false;
	}

	g_BulletTexId = Texture_Load(L"resource/texture/bullet.png", TRUE);
}

void Bullet_Finalize()
{
}

void Bullet_Update(double elapsed_time)
{
	for (Bullet& b : g_Bullets) {
		
		if (!b.isEnable) {
			continue;
		}

		XMVECTOR position = XMLoadFloat2(&b.position);
		XMVECTOR velocity = XMLoadFloat2(&b.velocity);
		
		position += velocity * (float)elapsed_time;
		
		XMStoreFloat2(&b.position, position);
		XMStoreFloat2(&b.velocity, velocity);

		b.lifeTime += elapsed_time;

		if (b.lifeTime >= 5.0f) {
			b.isEnable = false;
		}

		if (b.position.x > Direct3D_GetBackBufferWidth()) {
			b.isEnable = false;
		}
	}
}

void Bullet_Draw()
{
	int i = 0;

	for (Bullet& b : g_Bullets) {
		
		i++;

		if (!b.isEnable) {
			continue;
		}

		Sprite_Draw(g_BulletTexId, b.position.x, b.position.y, 32.0f, 32.0f);

#if defined(DEBUG) || defined(_DEBUG)
		Collision_DebugDraw(Bullet_GetCollision(i - 1));
#endif
	}
}

void Bullet_Create(const XMFLOAT2& position)
{
	for (Bullet& b : g_Bullets) {

		if (b.isEnable) {
			continue;
		}

		b.isEnable = true;
		b.lifeTime = 0.0;
		b.position = position;
		b.velocity = {800.0f, 0.0f};
		b.collision = { { 16.0f, 16.0f }, 16.0f };

		break;
	}
}

bool Bullet_IsEnable(int index)
{
	return g_Bullets[index].isEnable;
}

Circle Bullet_GetCollision(int index)
{
	float cx = g_Bullets[index].collision.center.x + g_Bullets[index].position.x;
	float cy = g_Bullets[index].collision.center.y + g_Bullets[index].position.y;
	return { { cx, cy }, g_Bullets[index].collision.radius};
}

void Bullet_Destory(int index)
{
	g_Bullets[index].isEnable = false;
}
