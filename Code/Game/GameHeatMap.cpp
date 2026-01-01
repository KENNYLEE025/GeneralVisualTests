#include "Game/GameHeatMap.hpp"

#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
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
	std::vector<int> tileIndexNumbers;		// Used for solid RNG generation
	
	// Populate 
	TileHeatMap* solidMap = new TileHeatMap(m_dimensions);
	m_heatMap = new TileHeatMap(m_dimensions);
	m_heatMap->PopulateDistanceField(*solidMap, IntVec2(4, 4));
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
void GameHeatMap::Update([[maybe_unused]] float deltaSeconds)
{

}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::Render() const
{
	// Game Camera
	g_engine->m_renderer->BeginCamera(*m_gameCamera);
	RenderHeatMap();
	g_engine->m_renderer->EndCamera(*m_gameCamera);

	// UI Camera
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderHeatMap() const
{
	std::vector<Vertex> heatMapVerts;
	AABB2 totalBounds(0.f, 0.f, static_cast<float>(m_dimensions.x), static_cast<float>(m_dimensions.y));
	
	// Check on which side of the dimensions is the longest and then use that as max value for heatmap rendering
	float nonSolidTileMaxValue;
	if (m_dimensions.x > m_dimensions.y)
	{
		nonSolidTileMaxValue = static_cast<float>(m_dimensions.x);
	}
	else
	{
		nonSolidTileMaxValue = static_cast<float>(m_dimensions.y);
	}

	m_heatMap->AddVertsForDebugDraw(heatMapVerts, totalBounds, FloatRange(0.f, nonSolidTileMaxValue), Rgba8::BLACK, Rgba8::WHITE, MAX_HEATMAP_VALUE, Rgba8::RED);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)heatMapVerts.size(), heatMapVerts.data());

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
