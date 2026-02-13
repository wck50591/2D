// ========================================================================
//    Name : enemy bullet (enemy_bullet.h)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#ifndef ENEMY_BULLET_H
#define ENEMY_BULLET_H

#include <DirectXMath.h>
#include "collision.h"

static constexpr unsigned int ENEMY_BULLET_MAX = 1024;

void EnemyBullet_Initialize();
void EnemyBullet_Finalize();

void EnemyBullet_Update(double elapsed_time);
void EnemyBullet_Draw();

void EnemyBullet_Create(const DirectX::XMFLOAT2& position);

bool EnemyBullet_IsEnable(int index);
Circle EnemyBullet_GetCollision(int index);

void EnemyBullet_Destory(int index);
#endif // !EnemyBullet_H
