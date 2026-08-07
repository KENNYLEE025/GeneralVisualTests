#include "Game/App.hpp"

#include "Game/Game.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"

//-------------------------------------------------------------------------
App*					g_app = nullptr;
RandomNumberGenerator*	g_rng = new RandomNumberGenerator;
bool					g_debugDraw = false;

//-------------------------------------------------------------------------
App::App()
{
	EngineConfig config;
	config.m_windowConfig.m_clientAspect = 2.f;
	config.m_windowConfig.m_windowTitle = "General Visual Sandbox";
	config.m_imguiConfig.m_isEnabled = true;

	g_engine = new Engine(config);
	m_game = m_game->CreateNewGameOfType(m_gamemode);
	m_game->Startup();
}

//-------------------------------------------------------------------------
App::~App()
{
	delete m_game;
	m_game = nullptr;

	delete g_engine;
	g_engine = nullptr;
}

//-------------------------------------------------------------------------
void App::SetIsQuitting()
{
	m_isQuitting = true;
}

//-------------------------------------------------------------------------
void App::InitializeConfig()
{
}

//-------------------------------------------------------------------------
void App::RunFrame()
{
	float timeNow = (float)GetCurrentTimeSeconds();
	float deltaSeconds = timeNow - m_timeLastFrame;
	deltaSeconds = GetClamped(deltaSeconds, timeNow - m_timeLastFrame, 0.1f);
	m_timeLastFrame = timeNow;

	if (m_isPaused)
	{
		deltaSeconds = 0.f;	
	}

	if (m_isSlowMo)
	{ 
		deltaSeconds *= 0.1f;		
	}

	if (m_pauseAfterNextUpdate)
	{
		m_isPaused = true;
		m_pauseAfterNextUpdate = false;
	}
	
	g_engine->BeginFrame();
	Update(deltaSeconds);
	Render();
	g_engine->EndFrame();
}

//-------------------------------------------------------------------------
bool App::IsQuitting() const
{
	return m_isQuitting;
}

//-------------------------------------------------------------------------
void App::Update(float deltaSeconds)
{
	UpdateInputFromKeyboard(deltaSeconds);
	if (g_engine->m_console->GetMode() == OPEN_FULL)	return;		//TODO: Frozen Update if dev console is open
	m_game->Update(deltaSeconds);
}

//-------------------------------------------------------------------------
void App::UpdateGamemodeFromKeyboard([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F6))
	{
		m_gamemode = static_cast<GameMode>((m_gamemode + NUM_GAMEMODES - 1) % NUM_GAMEMODES);
		if (m_game)
		{
			m_game->Shutdown();
			delete m_game;
			m_game = nullptr;

			m_game = m_game->CreateNewGameOfType(m_gamemode);
			m_game->Startup();
		}
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F7))
	{
		m_gamemode = static_cast<GameMode>((m_gamemode + NUM_GAMEMODES + 1) % NUM_GAMEMODES);
		if (m_game)
		{
			m_game->Shutdown();
			delete m_game;
			m_game = nullptr;

			m_game = m_game->CreateNewGameOfType(m_gamemode);
			m_game->Startup();
		}
	}
}

//-------------------------------------------------------------------------
void App::Render() const
{
	Rgba8 clearColor{ 0 , 0 , 0, 255 };				
	g_engine->m_renderer->ClearScreen(clearColor);
	m_game->Render();

	if (g_engine->m_console->GetMode() == OPEN_FULL)
	{
		AABB2 cameraScreen = AABB2(Vec2::ZERO, m_game->m_screenCamera->GetOrthoTopRight());
		g_engine->m_console->Render(cameraScreen);
	}
}

//-------------------------------------------------------------------------
void App::UpdateInputFromKeyboard(float deltaSeconds)
{
	m_isSlowMo = g_engine->m_input->IsKeyDown('T');

	if (g_engine->m_input->WasKeyJustPressed('P'))			
	{
		m_isPaused = !m_isPaused;
	}
	if (g_engine->m_input->WasKeyJustPressed('O'))			
	{ 
		m_isPaused = false;
		m_pauseAfterNextUpdate = true;
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F8))			
	{
		delete m_game;
		m_game = nullptr;
		m_game = m_game->CreateNewGameOfType(GAMEMODE_SPRITE_ANIMS);
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC) && !m_isImGuiEnabled)
	{
		g_app->SetIsQuitting();
	}

	UpdateGamemodeFromKeyboard(deltaSeconds);
}