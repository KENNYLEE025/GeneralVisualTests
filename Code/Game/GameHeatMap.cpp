#include "Game/GameHeatMap.hpp"

#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-----------------------------------------------------------------------------------------------
GameHeatMap::GameHeatMap()
{
	InitializeHeatMap();
	Game::InitializeCameras();
	InitializeHeatmapCamera();	
}

//-----------------------------------------------------------------------------------------------
GameHeatMap::~GameHeatMap()
{
	delete m_gameCamera;
	m_gameCamera = nullptr;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::InitializeHeatMap()
{
	m_dimensions.x = NUM_HEATMAP_DIMENSIONS_X;
	m_dimensions.y = NUM_HEATMAP_DIMENSIONS_Y;
	m_heatmap = new TileHeatMap(m_dimensions);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::InitializeHeatmapCamera()
{
	m_gameCamera = new Camera();
	float screenSizeX = static_cast<float>(NUM_HEATMAP_DIMENSIONS_X);
	float screenSizeY = static_cast<float>(NUM_HEATMAP_DIMENSIONS_Y);
	m_gameCamera->SetOrthoView(Vec2(0.f, 0.f), Vec2(screenSizeX, screenSizeY));
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::Update(float deltaSeconds)
{

}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::Render() const
{
	// Game Camera
	g_engine->m_renderer->BeginCamera(*m_gameCamera);

	g_engine->m_renderer->EndCamera(*m_gameCamera);

	// UI Camera
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game Heat Map", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

//-----------------------------------------------------------------------------------------------
//void GameHeatMap::AdjustCamera()
//{
//}
