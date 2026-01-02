#include "Game/GameHeatMap.hpp"

#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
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
	delete m_heatMap;
	m_heatMap = nullptr;
	
	delete m_gameCamera;
	m_gameCamera = nullptr;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::InitializeHeatMap()
{
	m_dimensions.x = NUM_HEATMAP_DIMENSIONS_X;
	m_dimensions.y = NUM_HEATMAP_DIMENSIONS_Y;
	int totalIndexes = m_dimensions.x * m_dimensions.y;
	m_heatMap = new TileHeatMap(m_dimensions);

	// Case I : Number of solids is greater than x * y dimensions
	if (m_numSolids > totalIndexes)
	{
		ERROR_AND_DIE("Number of solid tiles must be less than or equal to the dimensions of the tiles");
	}

	
	std::vector<int> tileIndexes;
	for (int index = 0; index < totalIndexes; index++)
	{
		tileIndexes.push_back(index);
	}

	std::vector<IntVec2> solidTileIndex;
	for (int solidCount = 0; solidCount < m_numSolids; solidCount++)
	{
		int solidIndex = g_rng->RollRandomIntInRange(0, (int)tileIndexes.size() - 1);
		IntVec2 solidTileCoord = m_heatMap->GetCoordsFromIndex(solidIndex);
		solidTileIndex.push_back(solidTileCoord);
		tileIndexes.erase(tileIndexes.begin() + solidIndex);
	}

	// Populate distance field
	TileHeatMap* solidMap = new TileHeatMap(m_dimensions);
	m_heatMap = new TileHeatMap(m_dimensions);
	m_heatMap->PopulateDistanceField(*solidMap, solidTileIndex);
	m_heatMapRange = m_heatMap->GetHeatMapMaxNonSolidValue();	// Default: At least one tile will have the end color based on the heatmap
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
	RefreshHeatMapFromKeyboard(deltaSeconds);	// Only if F9 is pressed
	UpdateHeatMapRange(deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::UpdateHeatMapRange([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_UPARROW))
	{
		m_heatMapRange++;
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_DOWNARROW))
	{
		if (m_heatMapRange <= 1)
		{
			return;
		}

		m_heatMapRange--;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RefreshHeatMapFromKeyboard([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F9))
	{
		delete m_heatMap;
		m_heatMap = nullptr;

		InitializeHeatMap();
	}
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
	RenderInfo();
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderHeatMap() const
{
	std::vector<Vertex> heatMapVerts;
	AABB2 totalBounds(0.f, 0.f, static_cast<float>(m_dimensions.x), static_cast<float>(m_dimensions.y));	 
	
	m_heatMap->AddVertsForDebugDraw(heatMapVerts, totalBounds, FloatRange(0.f, static_cast<float>(m_heatMapRange)), m_heatMapStartColor, m_heatMapEndColor, MAX_HEATMAP_VALUE, Rgba8::BLUE);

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
	AddVertsForTextTriangles2D(uiTextVerts, "F9 to Randomize Heat Map", Vec2(20.f, 710.f), fontSize, Rgba8(0, 255, 0, 127));
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderInfo() const
{
	std::vector<Vertex> infoVerts;
	int const heatMapRange = (int)m_heatMapRange;
	float const fontSize = 20.f;
	AddVertsForTextTriangles2D(infoVerts, Stringf("Heat Map Range - Start to Finish: %i", heatMapRange), Vec2(10.f, 10.f), fontSize, Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)infoVerts.size(), infoVerts.data());
}
