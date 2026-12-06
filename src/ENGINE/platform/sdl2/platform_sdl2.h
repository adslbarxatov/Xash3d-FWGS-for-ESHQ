/***
platform_sdl2.h - SDL backend internal header
Copyright (C) 2015-2018 a1batross

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details
***/

#pragma once
#ifndef KEYWRAPPER_H
#define KEYWRAPPER_H
#ifdef  XASH_SDL

// [FWGS, 01.06.25]
#include "platform.h"

// [FWGS, 06.12.26] phone vibrator via SDL haptic (VIBRATOR_SERVICE), Android only, see platform/sdl*/vibrate_sdl*.c
#if XASH_ANDROID
	#define XASH_DEVICE_HAPTIC	1
#endif

// window management [FWGS, 01.03.26]
void VID_RestoreScreenResolution (window_mode_t window_mode);
void VID_SaveWindowSize (int width, int height);

//
// in_sdl.c
//
void SDLash_InitCursors (void);
void SDLash_FreeCursors (void);

//
// joy_sdl.c [FWGS, 06.12.26]
//
#include <SDL.h>	// ESHQ: без этого тип не определяется
void SDLash_HandleGameControllerEvent (SDL_Event *ev);
qboolean SDLash_GamepadVibrate (float time, int low_freq, int high_freq);

//
// vibrate_sdl2.c [FWGS, 06.12.26]
//
#ifdef XASH_DEVICE_HAPTIC
	void SDLash_InitHaptic (void);
	void SDLash_ShutdownHaptic (void);
#else
	static inline void SDLash_InitHaptic (void) {}
	static inline void SDLash_ShutdownHaptic (void) {}
#endif

//
// sensor_sdl2.c [FWGS, 01.05.26]
//
void SDLash_InitSensors (void);
void SDLash_ShutdownSensors (void);
qboolean SDLash_GyroIsAvailable (void);

#if SDL_VERSION_ATLEAST( 2, 0, 14 )
	void SDLash_SensorUpdate (SDL_SensorEvent sensor);
#endif

#endif

#endif
