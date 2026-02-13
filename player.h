// ========================================================================
//    Name : player (player.h)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#ifndef PLAYER_H
#define PLAYER_H

#include "DirectXMath.h"
#include "collision.h"

void Player_Initialize(const DirectX::XMFLOAT2& position);
void Player_Finalize();

void Player_Update(double elapsed_time);
void Player_Draw();

bool Player_IsEnable();
Circle Player_GetCollision();
void Player_Destory();

bool Player_CollisionIsEnable();
void Player_SkillCharge();

#endif // !PLAYER_H
