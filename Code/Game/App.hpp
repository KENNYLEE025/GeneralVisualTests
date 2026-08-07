#pragma once

#include "Game/Game.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"

//-----------------------------------------------------------------------------------------------
class Game;
class App;
class Camera;

//-----------------------------------------------------------------------------------------------
extern App*						g_app;
extern RandomNumberGenerator*	g_rng;

//-----------------------------------------------------------------------------------------------
extern bool						g_debugDraw;

//-----------------------------------------------------------------------------------------------
class App
{
public:
	App();
	~App();

	void		InitializeConfig();
	void		RunFrame();

	void		Update(float deltaSeconds);
	void		UpdateGamemodeFromKeyboard(float deltaSeconds);
	void		Render() const;

	void		SetIsQuitting();
	bool		IsQuitting() const;


	void		UpdateInputFromKeyboard(float deltaSeconds);

public:
	Game*		m_game = nullptr;
	Camera*		m_worldCamera = nullptr;

	GameMode	m_gamemode = GAMEMODE_IMGUI;

	bool		m_isQuitting = false;
	bool		m_isPaused = false;
	bool		m_isSlowMo = false;	
	bool		m_pauseAfterNextUpdate = false;

	float		m_timeLastFrame = 0.f;
	float		m_timer = 0.f;

	bool		m_isImGuiEnabled = false;
};