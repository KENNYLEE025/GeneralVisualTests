#pragma once

#include "Game/GameCommon.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Renderer/Camera.hpp"

//-----------------------------------------------------------------------------------------------
class App;
class Entity;
class Debris;

//-----------------------------------------------------------------------------------------------
enum GameStates
{
	ATTRACTION_STATE,
	INGAME_STATE,
	GAME_STATE_SIZE
};

//-----------------------------------------------------------------------------------------------
class Game
{
public:
	Game();
	~Game();

	void			Update(float deltaSeconds);
	void			Render() const;

public:
	Camera*			m_playerViewCamera									= nullptr;
	Camera*			m_screenCamera										= nullptr;

	Game*			m_game												= nullptr;
	GameStates		m_gameState											= ATTRACTION_STATE;

	bool			m_tempPauseInput									= false;

	SoundID			m_menuMusicLoop										= MISSING_SOUND_ID;
	SoundID			m_gameMusicLoop										= MISSING_SOUND_ID;

	SoundPlaybackID m_musicChannel										= MISSING_SOUND_ID;

protected:
	void			UpdateAttractMode(float deltaSeconds);
	void			RenderAttractMode() const;

	void			RenderUI() const;

private:
	void			InitializeSounds();
	void			InitializeCameras();

	void			ShutdownAudio();
	void			ShutdownCameras();
};