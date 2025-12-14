#include "Game/Game.hpp"

#include "Game/App.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-------------------------------------------------------------------------
Game::Game()
{
	InitializeSounds();
	InitializeCameras();
	m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop);
}

//-------------------------------------------------------------------------
Game::~Game()
{
	ShutdownAudio();
	ShutdownCameras();
}

//-------------------------------------------------------------------------
void Game::InitializeCameras()
{
	m_screenCamera = new Camera();
	m_screenCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
}

//-------------------------------------------------------------------------
void Game::InitializeSounds()
{
	m_menuMusicLoop				= g_engine->m_audio->CreateOrGetSound("Data/Audio/menuLoop.mp3");
	m_gameMusicLoop				= g_engine->m_audio->CreateOrGetSound("Data/Audio/gameLoop.mp3");
}

//-------------------------------------------------------------------------
void Game::ShutdownAudio()
{
	if (m_musicChannel != MISSING_SOUND_ID)
	{
		g_engine->m_audio->StopSound(m_musicChannel);
	}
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
void Game::Update(float deltaSeconds)
{
	if (m_gameState == ATTRACTION_STATE)
	{
		UpdateAttractMode(deltaSeconds);
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_engine->m_audio->StopSound(m_musicChannel);
		m_musicChannel = g_engine->m_audio->StartSound(m_menuMusicLoop, true, 0.5f, 0.f, 1.0f, false);
		m_gameState = ATTRACTION_STATE;
	}
	
	m_tempPauseInput = false;
}

//-------------------------------------------------------------------------
void Game::UpdateAttractMode([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed(' ') || g_engine->m_input->wasKeyJustPressed('N'))
	{
		m_tempPauseInput = true;
		
		g_engine->m_audio->StopSound(m_musicChannel);
		m_musicChannel = g_engine->m_audio->StartSound(m_gameMusicLoop, true, 0.5f, 0.f, 1.0f, false);

		Vec2 worldCenter(WORLD_CENTER_X, WORLD_CENTER_Y);
		m_tempPauseInput = true;
		m_gameState = INGAME_STATE;
		return;
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		g_app->m_isQuitting = true;
	}
}

//-------------------------------------------------------------------------
void Game::Render() const
{
	if (m_gameState == ATTRACTION_STATE)
	{
		RenderAttractMode();
		return;
	}

	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-------------------------------------------------------------------------
void Game::RenderUI() const
{
	std::vector<Vertex> m_attractionTextVerts;
	AddVertsForTextTriangles2D(m_attractionTextVerts, Stringf("This is the game screen for Protogame2D"), Vec2(550.f, 700.f), 32.f, Rgba8(255, 255, 255, 128));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press ESC to go to attract state", Vec2(352.f, 98.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press ESC to go to attract state", Vec2(350.f, 100.f), 32.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "SMU Guildhall - C35 Fall 2025", Vec2(10.f, 20.f), 16.f, Rgba8(255, 255, 255, 255));
	g_engine->m_renderer->DrawVertexArray((int)m_attractionTextVerts.size(), m_attractionTextVerts.data());
}

//-------------------------------------------------------------------------
void Game::RenderAttractMode() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	std::vector<Vertex> m_attractionTextVerts;
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Attract screen for Protogame2D", Vec2(504.f, 596.f), 32.f, Rgba8(127, 127, 0, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Attract screen for Protogame2D", Vec2(500.f, 600.f), 32.f, Rgba8(255, 255, 0, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Created by Kenny Lee", Vec2(10.f, 40.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "SMU Guildhall - C35 Fall 2025", Vec2(10.f, 20.f), 16.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press START or SPACEBAR to enter game state", Vec2(352.f, 198.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press START or SPACEBAR to enter game state", Vec2(350.f, 200.f), 32.f, Rgba8(255, 255, 255, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press ESC to close game state", Vec2(352.f, 98.f), 32.f, Rgba8(127, 127, 127, 255));
	AddVertsForTextTriangles2D(m_attractionTextVerts, "Press ESC to close game state", Vec2(350.f, 100.f), 32.f, Rgba8(255, 255, 255, 255));
	g_engine->m_renderer->DrawVertexArray((int)m_attractionTextVerts.size(), m_attractionTextVerts.data());

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}
