// ========================================================================
//    Name : enemy (enemy.h)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#ifndef ENEMY_H
#define ENEMY_H

#include <DirectXMath.h>
#include "collision.h"

static constexpr unsigned int ENEMY_MAX = 256;

static constexpr float ENEMY_WIDTH = 64.0f;
static constexpr float ENEMY_HEIGHT = 64.0f;

void Enemy_Initialize();

void Enemy_Finalize();

void Enemy_Update(double elapsed_time);

void Enemy_Draw();

enum EnemyTypeID : int {
	ENEMY_TYPE_RED,
	ENEMY_TYPE_BLUE,
	ENEMY_TYPE_YELLOW,
	ENEMY_TYPE_GREEN,
	ENEMY_TYPE_PRUPLE,
	ENEMY_TYPE_MAX
};

void Enemy_Create(EnemyTypeID id, const DirectX::XMFLOAT2& position);

bool Enemy_IsEnable(int index);
Circle Enemy_GetCollision(int index);

void Enemy_Destory(int index);

void Enemy_Damege(int index);

int Enemy_CheckHP(int index);

bool Enemy_OffScreen();
int Enemy_TypesAnwser(int index);
int Enemy_TypeId(int index);
float Enemy_PositionX(int index);

void Enemy_ClearAllEnemy();
#endif // !ENEMY_H
