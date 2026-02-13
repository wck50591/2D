// ========================================================================
//    Name : check keyboard input (key_logger.h)
//
//                                                    Author : wai chunkit
//                                                    Date   : 2025/09/08
// ========================================================================
#ifndef KEY_LOGGER_H
#define KEY_LOGGER_H

#include "keyboard.h"

void KeyLogger_Initialize();

void KeyLogger_Update();

bool KeyLogger_IsPressed(Keyboard_Keys key);

bool KeyLogger_IsTrigger(Keyboard_Keys key);

bool KeyLogger_IsReleased(Keyboard_Keys key);

#endif