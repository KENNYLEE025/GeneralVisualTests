#pragma once

#include "Engine/Core/VertexUtils.hpp"

//-----------------------------------------------------------------------------
// Camera Size Configuration
constexpr float		WORLD_SIZE_X			= 400.f;
constexpr float		WORLD_SIZE_Y			= 200.f;

constexpr float		SCREEN_SIZE_X			= 1600.f;
constexpr float		SCREEN_SIZE_Y			= 800.f;
constexpr float		SCREEN_CENTER_X			= SCREEN_SIZE_X / 2.f;
constexpr float		SCREEN_CENTER_Y			= SCREEN_SIZE_Y / 2.f;

constexpr float		WORLD_CENTER_X			= WORLD_SIZE_X / 2.f;
constexpr float		WORLD_CENTER_Y			= WORLD_SIZE_Y / 2.f;

//-----------------------------------------------------------------------------
// Text Box Simulation Configuration
constexpr float		STARTING_TEXTBOX_MIN_X	= SCREEN_SIZE_X / 4.f;
constexpr float		STARTING_TEXTBOX_MAX_X	= SCREEN_SIZE_X * 3.f / 4.f;
constexpr float		STARTING_TEXTBOX_MIN_Y	= SCREEN_SIZE_Y / 4.f;
constexpr float		STARTING_TEXTBOX_MAX_Y	= SCREEN_SIZE_Y * 3.f / 4.f;

constexpr float		MIN_TEXTBOX_SIZE		= 50.f;
constexpr float		TEXTBOX_MOVE_SPEED		= 250.f;

//-----------------------------------------------------------------------------
// Heat Map Simulation Configuration
constexpr int		NUM_HEATMAP_DIMENSIONS_X = 100;
constexpr int		NUM_HEATMAP_DIMENSIONS_Y = 50;

constexpr int		DEFAULT_NUM_SOLIDS = 30;
constexpr int		DEFAULT_NUM_GOALS = 1;
constexpr int		DEFAULT_GOAL_TILE_COUNT = 100;
constexpr int		DEFAULT_SOLID_WORM_FUEL = 20;
constexpr int		DEFAULT_GOAL_WORM_FUEL = 70;

//-------------------------------------------------------------------------------------------
// Debug Draw Functions
void				DebugDrawRing(Vec2 const& center, float radius, float thickness, Rgba8 const& color);
void				DebugDrawLine(Vec2 const& start, Vec2 const& end, float thickness, Rgba8 const& color);