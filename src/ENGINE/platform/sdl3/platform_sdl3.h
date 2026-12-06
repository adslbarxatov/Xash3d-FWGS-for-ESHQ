/***
platform_sdl3.h - SDL3 platform definitions
Copyright (C) 2025 Er2off
Copyright (C) 2025 Alibek Omarov

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details
***/

// ESHQ: ограничение компиляции
#if (XASH_SDL >= 3)

#ifndef PLATFORM_SDL3_H
#define PLATFORM_SDL3_H

#include <SDL3/SDL.h>
#include "platform/platform.h"

// [FWGS, 06.12.26] phone vibrator via SDL haptic (VIBRATOR_SERVICE), Android only, see platform/sdl*/vibrate_sdl*.c
#if XASH_ANDROID
	#define XASH_DEVICE_HAPTIC	1
#endif

// [FWGS, 01.03.26]
#define Con_PrintSDLError( func ) \
	Con_Printf( S_ERROR "%s: %s: %s\n", __func__, func, SDL_GetError( ));

// [FWGS, 01.10.26] window management
void VID_SaveWindowSize (int width, int height);

//
// in_sdl3.c
//
void SDLash_InitCursors (void);
void SDLash_FreeCursors (void);

//
// joy_sdl3.c [FWGS, 06.12.26]
//
void SDLash_HandleGamepadEvent (const SDL_Event *ev);
qboolean SDLash_GamepadVibrate (float time, int low_freq, int high_freq);

//
// vibrate_sdl3.c [FWGS, 06.12.26]
//
#ifdef XASH_DEVICE_HAPTIC
	void SDLash_InitHaptic (void);
	void SDLash_ShutdownHaptic (void);
#else
	static inline void SDLash_InitHaptic (void) {}
	static inline void SDLash_ShutdownHaptic (void) {}
#endif

//
// sensor_sdl3.c [FWGS, 01.08.26]
//
void SDLash_InitSensors (void);
void SDLash_ShutdownSensors (void);
qboolean SDLash_GyroIsAvailable (void);
void SDLash_SensorUpdate (SDL_SensorEvent sensor);

#endif

// ESHQ: ограничение компиляции
#endif
