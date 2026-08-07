#include "Game/Game.hpp"

#include "Game/GameHeatMap.hpp"
#include "Game/GameImGUI.hpp"
#include "Game/GameNoise3D.hpp"
#include "Game/GameNoise2D.hpp"
#include "Game/GameSpriteAnims.hpp"
#include "Game/GameTextures.hpp"
#include "Game/GameTextBox.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"

#include <vector>

//-------------------------------------------------------------------------
Game::Game()
{
	InitializeCameras();
}

//-------------------------------------------------------------------------
Game::~Game()
{
	ShutdownCameras();
}

//-------------------------------------------------------------------------
Game* Game::CreateNewGameOfType(GameMode type)
{
	Game* newGame = nullptr;
	switch (type)
	{
	case GAMEMODE_SPRITE_ANIMS: newGame = new GameSpriteAnims();	break;
	case GAMEMODE_TEXTURES:		newGame = new GameTextures();		break;
	case GAMEMODE_TEXTBOX:		newGame = new GameTextBox();		break;
	case GAMEMODE_HEATMAP:		newGame = new GameHeatMap();		break;
	case GAMEMODE_NOISE2D:		newGame = new GameNoise2D();		break;
	case GAMEMODE_NOISE3D:		newGame = new GameNoise3D();		break;
	case GAMEMODE_IMGUI:		newGame = new GameImGUI();			break;
	default: newGame = new GameSpriteAnims();
	}

	return newGame;
}

//-------------------------------------------------------------------------
void Game::InitializeCameras()
{
	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//-------------------------------------------------------------------------
void Game::ShutdownCameras()
{
	delete m_screenCamera;
	m_screenCamera = nullptr;

	delete m_playerViewCamera;
	m_playerViewCamera = nullptr;
}

//-------------------------------------------------------------------------
void Game::Startup()
{

}

//-------------------------------------------------------------------------
void Game::Shutdown()
{

}

//-------------------------------------------------------------------------
void Game::Update([[maybe_unused]] float deltaSeconds)
{

}

//-------------------------------------------------------------------------
void Game::Render() const
{

}

void Game::RenderUI() const
{

}
