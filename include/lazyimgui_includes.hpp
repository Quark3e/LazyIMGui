#pragma once
#ifndef HPP__LIB_INCLUDES_lazyimgui
#define HPP__LIB_INCLUDES_lazyimgui


#define NOMINMAX

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#ifdef _WIN32
#include <allegro5/allegro_windows.h>
#include <windowsx.h>
#endif

#include <imgui.h>
#include <imgui_stdlib.h>
#include <imgui_impl_allegro5.h>


#include <iostream>

#include <functional>
#include <filesystem>
#include <atomic>


#endif // HPP__LIB_INCLUDES_lazyimgui
