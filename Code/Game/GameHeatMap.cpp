#include "Game/GameHeatMap.hpp"

#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-----------------------------------------------------------------------------------------------
GameHeatMap::GameHeatMap()
{
	m_canReloadMap = false;
	InitializeHeatMaps();
	Game::InitializeCameras();
	InitializeHeatmapCamera();	
}

//-----------------------------------------------------------------------------------------------
GameHeatMap::~GameHeatMap()
{
	delete m_heatMap;
	m_heatMap = nullptr;
	
	delete m_solidMap;
	m_solidMap = nullptr;

	delete m_gameCamera;
	m_gameCamera = nullptr;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::InitializeHeatMaps()
{
	m_dimensions.x = NUM_HEATMAP_DIMENSIONS_X;
	m_dimensions.y = NUM_HEATMAP_DIMENSIONS_Y;
	int totalIndexes = m_dimensions.x * m_dimensions.y;
	
	m_heatMap = new TileHeatMap(m_dimensions);
	m_solidMap = new TileHeatMap(m_dimensions);

	// Case I : Number of solids is greater than x * y dimensions
	if (m_numSolids > totalIndexes)
	{
		ERROR_AND_DIE("Number of solid tiles must be less than or equal to the dimensions of the tiles");
	}
	
	// Initialize Solid Map
	m_solidMap->SetAllValues(0.f);
	
	// Store all indices into a integer vector 
	std::vector<int> tileIndexes;
	for (int index = 0; index < totalIndexes; index++)
	{
		tileIndexes.push_back(index);
	}

	// Pick random start indices
	std::vector<IntVec2> startTileIndex;
	for (int startCount = 0; startCount < m_numSolids; startCount++)
	{
		int tileListIndex = g_rng->RollRandomIntInRange(0, (int)tileIndexes.size() - 1);
		int chosenTileIndex = tileIndexes[tileListIndex];

		IntVec2 solidTileCoord = m_heatMap->GetCoordsFromIndex(chosenTileIndex);
		startTileIndex.push_back(solidTileCoord);
		
		m_solidMap->SetHeatValue(solidTileCoord, MAX_HEATMAP_VALUE);
		tileIndexes.erase(tileIndexes.begin() + tileListIndex);
	}

	// Populate distance field
	m_heatMap = new TileHeatMap(m_dimensions);
	m_heatMap->PopulateDistanceField(*m_solidMap, startTileIndex);
	m_maxHeatMapRange = m_heatMap->GetHeatMapMaxNonSolidValue();	// Default: At least one tile will have the end color based on the heatmap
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
	UpdateHeatMapRange(deltaSeconds);
	RefreshHeatMapFromKeyboard(deltaSeconds);	// Only if F9 is pressed

	if (m_canReloadMap)
	{
		delete m_heatMap;
		m_heatMap = nullptr;

		InitializeHeatMaps();
		m_canReloadMap = false;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::UpdateHeatMapRange([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_UPARROW))
	{
		m_maxHeatMapRange++;
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_DOWNARROW))
	{
		if (m_maxHeatMapRange <= 1)
		{
			return;
		}

		m_maxHeatMapRange--;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RefreshHeatMapFromKeyboard([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_F9))
	{
		m_canReloadMap = true;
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
	
	float const maxRange = static_cast<float>(m_maxHeatMapRange);
	m_heatMap->AddVertsForDebugDraw(heatMapVerts, totalBounds, FloatRange(0.f, maxRange), m_heatMapStartColor, m_heatMapEndColor, MAX_HEATMAP_VALUE, Rgba8::BLUE);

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
	int const heatMapRange = (int)m_maxHeatMapRange;
	float const fontSize = 20.f;
	AddVertsForTextTriangles2D(infoVerts, Stringf("Heat Map Range - Start to Finish: %i", heatMapRange), Vec2(10.f, 10.f), fontSize, Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)infoVerts.size(), infoVerts.data());
}
