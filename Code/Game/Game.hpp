#pragma once

#include "Game/GameCommon.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Renderer/Camera.hpp"

//-----------------------------------------------------------------------------------------------
class App;


//-----------------------------------------------------------------------------------------------
enum GameMode
{
	GAMEMODE_SPRITE_ANIMS,
	GAMEMODE_TEXTURES,
	GAMEMODE_TEXTBOX,
	GAMEMODE_HEATMAP,
	GAMEMODE_NOISE2D,
	GAMEMODE_NOISE3D,
	GAMEMODE_IMGUI,
	NUM_GAMEMODES
};

//-----------------------------------------------------------------------------------------------
class Game
{
public:
	Game();
	~Game();

	Game*			CreateNewGameOfType(GameMode type);

	virtual void	Update(float deltaSeconds);
	virtual void	Render() const;
	virtual void	RenderUI() const;


	void			Startup();
	void			Shutdown();

public:
	Camera*			m_playerViewCamera									= nullptr;
	Camera*			m_screenCamera										= nullptr;

	Game*			m_game												= nullptr;

	bool			m_tempPauseInput									= false;

protected:
	void			InitializeCameras();
	void			ShutdownCameras();
};