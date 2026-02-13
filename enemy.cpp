// ========================================================================
//    Name : enemy (enemy.cpp)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#include "enemy.h"

#include <DirectXMath.h>
using namespace DirectX;

#include "Texture.h"
#include "sprite.h"
#include "collision.h"
#include "Score.h"
#include "enemy_bullet.h"
#include "bullet.h"
#include "question.h"

struct EnemyType
{
	int texId;

	XMFLOAT2 velocity;
	Circle collision;

	int hp;

	int anwser;
};

struct Enemy
{
	int typeId;
	XMFLOAT2 position;
	XMFLOAT2 velocity;
	float offsetY;
	double lifeTime;
	bool isEnable;

	int hp;
	bool isDamege;
};

static Enemy g_Enemys[ENEMY_MAX] = {};
static bool g_EnemyOffscreen = false;

static EnemyType g_EnemyTypes[]{
	{-1, { -150.0f, 0.0f } , {{32.0f,32.0f}, 32.0f}, 1, 1},
	{-1, { -150.0f, 0.0f } , {{32.0f,32.0f}, 32.0f}, 1, 2},
	{-1, { -150.0f, 0.0f } , {{32.0f,32.0f}, 32.0f}, 1, 3},
	{-1, { -150.0f, 0.0f } , {{32.0f,32.0f}, 32.0f}, 1, 4},
	{-1, { -300.0f, 0.0f } , {{32.0f,32.0f}, 32.0f}, 1, 0}
};
static double g_EnemyBulletShootTimer = 0.0;

void Enemy_Initialize()
{
	for (Enemy& e : g_Enemys) {
		e.isEnable = false;
	}

	g_EnemyTypes[0].texId = Texture_Load(L"resource/texture/enemy_red.png", TRUE);
	g_EnemyTypes[1].texId = Texture_Load(L"resource/texture/enemy_blue.png", TRUE);
	g_EnemyTypes[2].texId = Texture_Load(L"resource/texture/enemy_yellow.png", TRUE);
	g_EnemyTypes[3].texId = Texture_Load(L"resource/texture/enemy_green.png", TRUE);
	g_EnemyTypes[4].texId = Texture_Load(L"resource/texture/enemy2.png", TRUE);

	g_EnemyBulletShootTimer = 0.0;

	g_EnemyOffscreen = false;
}

void Enemy_Finalize()
{
}

void Enemy_Update(double elapsed_time)
{
	for (Enemy& e : g_Enemys) {

		if (!e.isEnable) {
			continue;
		}


		switch (e.typeId) {

		case ENEMY_TYPE_RED:
		case ENEMY_TYPE_BLUE:
		case ENEMY_TYPE_YELLOW:
		case ENEMY_TYPE_GREEN:

			XMVECTOR position = XMLoadFloat2(&e.position);
			XMVECTOR velocity = XMLoadFloat2(&e.velocity);

			position += velocity * (float)elapsed_time;

			XMStoreFloat2(&e.position, position);
			XMStoreFloat2(&e.velocity, velocity);

			if (e.lifeTime < 1) {
				break;
			}

			/*g_EnemyBulletShootTimer += elapsed_time;
			if (g_EnemyBulletShootTimer > 1.0) {
				EnemyBullet_Create({ e.position.x,e.position.y + 16.0f });
				g_EnemyBulletShootTimer = 0.0;
			}*/

			break;

		case ENEMY_TYPE_PRUPLE:

			e.position.x += e.velocity.x * (float)elapsed_time;
			e.position.y = e.offsetY + sinf((float)e.lifeTime * 3.0f) * 120.0f;
			
			g_EnemyBulletShootTimer += elapsed_time;
			if (g_EnemyBulletShootTimer > 2.0) {
				EnemyBullet_Create({ e.position.x,e.position.y + 16.0f });
				g_EnemyBulletShootTimer = 0.0;
			}
			break;
		}
		
		e.lifeTime += elapsed_time;

		if (e.position.x < -100.0f) {
			e.isEnable = false;
		}
	}
}

void Enemy_Draw()
{
	int i = 0;

	for (Enemy& e : g_Enemys) {

		i++;

		if (!e.isEnable) {
			continue;
		}


		Sprite_Draw(g_EnemyTypes[e.typeId].texId, e.position.x, e.position.y, ENEMY_WIDTH, ENEMY_HEIGHT,
			e.isDamege ? XMFLOAT4{0.5f, 0.5f, 0.0f, 1.0f} : XMFLOAT4{1.0f, 1.0f, 1.0f, 1.0f});

		e.isDamege = false;

#if defined(DEBUG) || defined(_DEBUG)
		Collision_DebugDraw(Enemy_GetCollision(i-1));
#endif

	}
}

void Enemy_Create(EnemyTypeID id, const DirectX::XMFLOAT2& position)
{
	for (Enemy& e : g_Enemys) {

		if (e.isEnable) {
			continue;
		}

		e.isEnable = true;
		e.typeId = id;
		e.offsetY = position.y;
		e.position = position;
		e.velocity = g_EnemyTypes[e.typeId].velocity;
		e.lifeTime = 0.0;
		e.hp = g_EnemyTypes[e.typeId].hp;
		e.isDamege = false;
		break;
	}
}

bool Enemy_IsEnable(int index)
{
	return g_Enemys[index].isEnable;
}

Circle Enemy_GetCollision(int index)
{
	int id = g_Enemys[index].typeId;

	float cx = g_Enemys[index].position.x + g_EnemyTypes[id].collision.center.x;
	float cy = g_Enemys[index].position.y + g_EnemyTypes[id].collision.center.y;

	return { {cx,cy}, g_EnemyTypes[id].collision.radius};
}

void Enemy_Destory(int index)
{
	g_Enemys[index].isEnable = false;
}

void Enemy_Damege(int index)
{
	g_Enemys[index].hp--;
	g_Enemys[index].isDamege = true;

}
int Enemy_CheckHP(int index) {

	if (g_Enemys[index].hp <= 0) {

		Enemy_Destory(index);
		return 0;
	}
	return 1;
}
bool Enemy_OffScreen() {
	return g_EnemyOffscreen;
}

int Enemy_TypesAnwser(int index) {
	return g_EnemyTypes[g_Enemys[index].typeId].anwser;
}
int Enemy_TypeId(int index) {
	return g_Enemys[index].typeId;
}
float Enemy_PositionX(int index) {
	return g_Enemys[index].position.x;
}

void Enemy_ClearAllEnemy()
{
	for (int ei = 0; ei < ENEMY_MAX; ei++) {
		Enemy_Destory(ei);
	}
}
