#include "Game/GameNoise2D.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"

//-------------------------------------------------------------------------
GameNoise2D::GameNoise2D()
{
	Game::InitializeCameras();
}

//-------------------------------------------------------------------------
GameNoise2D::~GameNoise2D()
{
}

//-------------------------------------------------------------------------
void GameNoise2D::InitializeNoiseGraph()
{
	m_noiseGraphBox = AABB2(m_screenCamera->GetOrthoTopRight() * 0.25f, m_screenCamera->GetOrthoTopRight() * 0.75f);
}

//-------------------------------------------------------------------------
void GameNoise2D::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);

}

//-------------------------------------------------------------------------
void GameNoise2D::Update_ImGUI()
{
}

//-------------------------------------------------------------------------
void GameNoise2D::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-------------------------------------------------------------------------
void GameNoise2D::RenderUI() const
{
}

//-------------------------------------------------------------------------
void GameNoise2D::Render_ImGUI() const
{
	
}

void GameNoise2D::ResetDefaultValues()
{
	m_octaves = 4;
	m_frequency = 6;
	m_persistence = 0.5f;
	m_lacunarity = 2;
}
