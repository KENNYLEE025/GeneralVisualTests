#include "Game/GameHeatMap.hpp"

#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-----------------------------------------------------------------------------------------------
GameHeatMap::GameHeatMap()
{
	g_engine->m_input->SetCursorMode(CursorMode::POINTER);
	m_canReloadMap = false;
	InitializeHeatMapMode();
	InitializeHeatMaps();
	SetTileSelector();
	Game::InitializeCameras();
	InitializeHeatmapCamera();	
}

//-----------------------------------------------------------------------------------------------
GameHeatMap::~GameHeatMap()
{
	m_solidTiles.clear();
	m_goalTiles.clear();

	delete m_heatMap;
	m_heatMap = nullptr;
	
	delete m_solidMap;
	m_solidMap = nullptr;

	delete m_gameCamera;
	m_gameCamera = nullptr;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::InitializeHeatMapMode()
{
	m_goalGenerationType	= ONE_GOAL;
	m_solidGenerationType	= SPLATTERED_SOLIDS_GENERATION;
	m_numSolids				= DEFAULT_NUM_SOLIDS;
	m_solidWormFuel			= DEFAULT_SOLID_WORM_FUEL;
	m_goalWormFuel			= DEFAULT_GOAL_WORM_FUEL;
}
	
//-----------------------------------------------------------------------------------------------
std::vector<IntVec2> GameHeatMap::GenerateWorms(std::vector<IntVec2> tileIndex, int maxWormFuel, WormType wormType)
{
	std::vector<IntVec2> wormPositionList;

	for (int index = 0; index < (int)tileIndex.size(); index++)
	{
		IntVec2 currentPosition = tileIndex[index];
		for (int fuelCount = 0; fuelCount < maxWormFuel; fuelCount++)
		{
			bool hasMoved = false;
			for (int attemptCount = 0; attemptCount < 4; attemptCount++)
			{
				IntVec2 nextDirection;
			
				int directionGenerator = g_rng->RollRandomIntInRange(0, 3);
				switch (directionGenerator)
				{
				case 0: nextDirection = IntVec2(1, 0);	break;	// East direction
				case 1: nextDirection = IntVec2(-1, 0); break;	// West direction
				case 2: nextDirection = IntVec2(0, 1);	break;	// North direction
				case 3: nextDirection = IntVec2(0, -1); break;	// South direction
				}

				IntVec2 adjacentPosition = currentPosition + nextDirection;
				
				if (!m_heatMap->IsTileInBounds(adjacentPosition))
				{
					continue;
				}
				if (!m_solidMap->IsTileInBounds(adjacentPosition))
				{
					continue;
				}
				
				int adjacentTileIndex = m_heatMap->GetIndexFromCoords(adjacentPosition);

				if (wormType == GOAL && m_solidMap->GetHeatValue(adjacentTileIndex) == SOLID_TILE)
				{
					continue;
				}

				wormPositionList.push_back(adjacentPosition);
				currentPosition = adjacentPosition;
				hasMoved = true;
			}

			if (!hasMoved)
			{
				break;
			}
		}
	}

	return wormPositionList;
}

//-----------------------------------------------------------------------------------------------
std::vector<IntVec2> GameHeatMap::GenerateSplatteredGoalTileIndex(TileHeatMap* heatMap, std::vector<int> tileIndexes)
{
	std::vector<IntVec2> goalTileIndex;
	for (int goalCount = 0; goalCount < m_goalTileCount; goalCount++)
	{
		int tileListIndex = g_rng->RollRandomIntInRange(0, (int)tileIndexes.size() - 1);
		int chosenTileIndex = tileIndexes[tileListIndex];

		IntVec2 solidTileCoord = heatMap->GetCoordsFromIndex(chosenTileIndex);

		goalTileIndex.push_back(solidTileCoord);
		tileIndexes.erase(tileIndexes.begin() + tileListIndex);
	}

	return goalTileIndex;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::InitializeHeatMaps()
{
	// -- Creation of heatmaps and dimensions
	m_dimensions.x = NUM_HEATMAP_DIMENSIONS_X;
	m_dimensions.y = NUM_HEATMAP_DIMENSIONS_Y;
	int totalIndexes = m_dimensions.x * m_dimensions.y;
	
	m_heatMap = new TileHeatMap(m_dimensions);
	m_solidMap = new TileHeatMap(m_dimensions);
	
	// Initialize Solid Map
	m_solidMap->SetAllValues(0.f);
	
	// Store all indices into a integer vector 
	std::vector<int> nonSolidTileIndexes;
	for (int index = 0; index < totalIndexes; index++)
	{
		nonSolidTileIndexes.push_back(index);
	}

	std::vector<IntVec2> goalTileIndex;
	std::vector<IntVec2> solidTileIndex;

	// Create solid tiles
	switch (m_solidGenerationType)
	{
	case NO_SOLIDS_GENERATION:
	{
		break;
	}
	case SPLATTERED_SOLIDS_GENERATION:
	{
		solidTileIndex = GenerateScatteredSolids(nonSolidTileIndexes, m_numSolids);
		break;
	}
	case WORM_SOLIDS_GENERATION:
	{
		int solidWormFuel = DEFAULT_SOLID_WORM_FUEL;
		solidTileIndex = GenerateScatteredSolids(nonSolidTileIndexes, m_numSolids);

		std::vector<IntVec2> wormPositions = GenerateWorms(solidTileIndex, solidWormFuel, WormType::SOLID);
		for (IntVec2 wormCoords : wormPositions)
		{
			int index = m_solidMap->GetIndexFromCoords(wormCoords);

			if (m_solidMap->GetHeatValue(index) != SOLID_TILE)
			{
				m_solidMap->SetHeatValue(wormCoords, SOLID_TILE);
				solidTileIndex.push_back(wormCoords);
			}
		}

		break;
	}
	default:
	{
		m_solidGenerationType = NO_SOLIDS_GENERATION;
		break;
	}
	}

	m_solidTiles = solidTileIndex;

	// Create heatmaps based on number of goal tiles
	switch (m_goalGenerationType)
	{
	case ONE_GOAL:
	{
		m_goalTileCount = 1;
		goalTileIndex = GenerateSplatteredGoalTileIndex(m_heatMap, nonSolidTileIndexes);
		break;
	}
	case SPLATTERED:
	{
		m_goalTileCount = DEFAULT_GOAL_TILE_COUNT;
		goalTileIndex = GenerateSplatteredGoalTileIndex(m_heatMap, nonSolidTileIndexes);
		break;
	}
	case WORM:
	{
		m_goalTileCount = DEFAULT_GOAL_TILE_COUNT;
		int const maxWormFuel = DEFAULT_GOAL_WORM_FUEL;
		goalTileIndex = GenerateSplatteredGoalTileIndex(m_heatMap, nonSolidTileIndexes);
		std::vector<IntVec2> wormPositions = GenerateWorms(goalTileIndex, maxWormFuel, WormType::GOAL);

		for (IntVec2 wormCoords : wormPositions)
		{
			m_solidMap->SetHeatValue(wormCoords, SOLID_TILE);
			goalTileIndex.push_back(wormCoords);
		}

		break;
	}
	default:
	{
		m_goalGenerationType = ONE_GOAL;
		m_goalTileCount = 1;
	}
	}

	m_goalTiles = goalTileIndex;

	// Populate distance field
	m_heatMap->PopulateDistanceField(*m_solidMap, goalTileIndex);
	m_maxHeatMapRange = m_heatMap->GetHeatMapMaxNonSolidValue();	// Default: At least one tile will have the end color based on the heatmap
}

//---------------------------------------------------------------------------------------------- -
std::vector<IntVec2> GameHeatMap::GenerateScatteredSolids(std::vector<int>& nonSolidTileIndexes, int maxNumSolids)
{
	std::vector<IntVec2> solidCoords;
	for (int solidCount = 0; solidCount < maxNumSolids; solidCount++)
	{
		int randomIndex = g_rng->RollRandomIntInRange(0, (int)nonSolidTileIndexes.size() - 1);
		IntVec2 selectedCoords = m_heatMap->GetCoordsFromIndex(randomIndex);
		m_solidMap->SetHeatValue(selectedCoords, SOLID_TILE);
		solidCoords.push_back(selectedCoords);
		nonSolidTileIndexes.erase(nonSolidTileIndexes.begin() + randomIndex);
	}

	return solidCoords;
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
void GameHeatMap::SetTileSelector()
{
	int tileCenterX = NUM_HEATMAP_DIMENSIONS_X / 2;
	int tileCenterY = NUM_HEATMAP_DIMENSIONS_Y / 2;
	m_tileSelection = IntVec2(tileCenterX, tileCenterY);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::Update(float deltaSeconds)
{
	UpdateHeatMapRange(deltaSeconds);

	MoveReferenceTile(deltaSeconds);
	ToggleSolidGenerationType(deltaSeconds);	
	ToggleGoalGenerationType(deltaSeconds);
	ModifyHeatMapFromInput(deltaSeconds);

	RefreshHeatMapFromKeyboard(deltaSeconds);
	ReloadHeatMapCheck();
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::ReloadHeatMapCheck()
{
	if (m_canReloadMap)
	{
		delete m_heatMap;
		m_heatMap = nullptr;

		InitializeHeatMaps();
		m_canReloadMap = false;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::MoveReferenceTile([[maybe_unused]] float deltaSeconds)
{
	IntVec2 direction = IntVec2(0, 0);
	if (g_engine->m_input->WasKeyJustPressed('A'))
	{
		direction = IntVec2(-1, 0);
	}
	if (g_engine->m_input->WasKeyJustPressed('D'))
	{
		direction = IntVec2(1, 0);
	}
	if (g_engine->m_input->WasKeyJustPressed('W'))
	{
		direction = IntVec2(0, 1);
	}
	if (g_engine->m_input->WasKeyJustPressed('S'))
	{
		direction = IntVec2(0, -1);
	}
	m_tileSelection += direction;
}

//-----------------------------------------------------------------------------------------------
std::vector<IntVec2> GameHeatMap::GetDefaultTiles() const
{
	std::vector<IntVec2> defaultTiles;

	for (int tileIndex = 0; tileIndex < m_dimensions.x * m_dimensions.y; tileIndex++)
	{
		IntVec2 currentTile = m_solidMap->GetCoordsFromIndex(tileIndex);
		
		bool isSolid = false;
		for (IntVec2 const& solidTile : m_solidTiles)
		{
			if (currentTile == solidTile)
			{
				isSolid = true;
				break;
			}
		}

		bool isGoal = false;
		for (IntVec2 const& goalTile : m_goalTiles)
		{
			if (currentTile == goalTile)
			{
				isGoal = true;
				break;
			}
		}

		if (!isSolid && !isGoal)
		{
			defaultTiles.push_back(currentTile);
		}
	}

	return defaultTiles;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::ModifyHeatMapFromInput([[maybe_unused]] float deltaSeconds)
{	
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_MINUS))
	{
		ModifyHeatMapSolidTileCount(-1);
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_PLUS))
	{
		ModifyHeatMapSolidTileCount(1);
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::UpdateHeatMapRange([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_UPARROW))
	{
		m_maxHeatMapRange++;
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_DOWNARROW) && m_maxHeatMapRange > 1)
	{
		m_maxHeatMapRange--;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RefreshHeatMapFromKeyboard([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F3))
	{
		m_canReloadMap = true;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::ToggleGoalGenerationType([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F1))
	{
		m_goalGenerationType = static_cast<GoalTilesType>((m_goalGenerationType + NUM_GOALS_TYPE + 1) % NUM_GOALS_TYPE);
		m_canReloadMap = true;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::ModifyHeatMapSolidTileCount(int amount)
{
	if ((int)m_solidTiles.size() + amount < 0)
	{
		return;
	}

	int absoluteAmount = abs(amount);

	for (int i = 0; i < absoluteAmount; i++)
	{
		if (amount < 0)
		{
			IntVec2 removedSolidTile = m_solidTiles.back();
			m_solidTiles.pop_back();
			m_solidMap->SetHeatValue(removedSolidTile, 0.f);
		}
		else
		{
			std::vector<IntVec2> defaultTiles = GetDefaultTiles();
			if (defaultTiles.empty())
			{
				return;
			}

			int randomIndex = g_rng->RollRandomIntInRange(0, (int)defaultTiles.size() - 1);
			IntVec2 const chosenTile = defaultTiles[randomIndex];
			m_solidTiles.push_back(chosenTile);
			m_solidMap->SetHeatValue(chosenTile, SOLID_TILE);
		}
	}

	RegenerateHeatMapFromTiles();
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::ModifyHeatMapGoalTileCount(int amount)
{
	if ((int)m_goalTiles.size() - amount <= 0)
	{
		return;
	}

	for (int i = 0; i < amount; i++)
	{
		m_goalTiles.pop_back();
	}

	RegenerateHeatMapFromTiles();
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RegenerateHeatMapFromTiles()
{
	// Reset maps
	m_solidMap->SetAllValues(0.f);
	m_heatMap->SetAllValues(SOLID_TILE);

	// Reapply solids
	for (IntVec2 const& solid : m_solidTiles)
	{
		m_solidMap->SetHeatValue(solid, SOLID_TILE);
	}

	// Recompute distance field
	m_heatMap->PopulateDistanceField(*m_solidMap, m_goalTiles);

	m_maxHeatMapRange = m_heatMap->GetHeatMapMaxNonSolidValue();
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::ToggleSolidGenerationType([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F2))
	{
		m_solidGenerationType = static_cast<SolidGenerationType>((m_solidGenerationType + NUM_SOLID_GENERATIONS + 1) % NUM_SOLID_GENERATIONS);
		m_canReloadMap = true;
	}
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::Render() const
{
	// Game Camera
	g_engine->m_renderer->BeginCamera(*m_gameCamera);
	RenderHeatMap();
	RenderTileSelection();
	g_engine->m_renderer->EndCamera(*m_gameCamera);

	// UI Camera
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderInfo();
	RenderTileInfoUI();
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderHeatMap() const
{
	std::vector<Vertex> heatMapVerts;
	AABB2 totalBounds(0.f, 0.f, static_cast<float>(m_dimensions.x), static_cast<float>(m_dimensions.y));	 
	
	float const maxRange = static_cast<float>(m_maxHeatMapRange);

	// Start and end colors are swapped to demonstrate multiple goal tiles and their distance from start tiles
	m_heatMap->AddVertsForDebugDraw(heatMapVerts, totalBounds, FloatRange(0.f, maxRange), m_heatMapGoalColor, m_heatMapStartColor, SOLID_TILE, m_solidColor);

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
	AddVertsForTextTriangles2D(uiTextVerts, "F3 to Randomize Heat Map", Vec2(20.f, 710.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "Up/Down to Increase/Decrease Heat Map Range", Vec2(20.f, 680.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "F1 to Toggle Goal Generation Type", Vec2(20.f, 650.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "F2 to Toggle Solid Generation Type", Vec2(20.f, 620.f), fontSize, Rgba8(0, 255, 0, 127));
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderInfo() const
{
	std::string solidGenType;
	switch (m_solidGenerationType)
	{
	case NO_SOLIDS_GENERATION:			solidGenType = "NO SOLIDS";		break;
	case SPLATTERED_SOLIDS_GENERATION:	solidGenType = "SPLATTERED";	break;
	case WORM_SOLIDS_GENERATION:		solidGenType = "WORM";			break;
	}

	std::string goalGenType;
	switch (m_goalGenerationType)
	{
	case ONE_GOAL:		goalGenType = "ONE GOAL";	break;
	case SPLATTERED:	goalGenType = "SPLATTERED"; break;
	case WORM:			goalGenType = "WORM";		break;
	}

	std::vector<Vertex> infoVerts;
	int const heatMapRange = (int)m_maxHeatMapRange;
	float const fontSize = 20.f;
	AddVertsForTextTriangles2D(infoVerts, Stringf("Heat Map Range - Start to Goal: %i", heatMapRange), Vec2(10.f, 70.f), fontSize, Rgba8::WHITE);
	AddVertsForTextTriangles2D(infoVerts, "Solid Generation Type: " + solidGenType, Vec2(10.f, 40.f), fontSize, Rgba8::WHITE);
	AddVertsForTextTriangles2D(infoVerts, "Goal Generation Type: " + goalGenType, Vec2(10.f, 10.f), fontSize, Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)infoVerts.size(), infoVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderTileSelection() const
{
	Rgba8 const invertedColor = m_heatMapGoalColor.InvertColor();
	
	std::vector<Vertex> tileSelectionVerts;

	float const xBottomLeftSelectionBox		= RangeMapClamped(static_cast<float>(m_tileSelection.x), 0.f, static_cast<float>(m_dimensions.x), 0.f, NUM_HEATMAP_DIMENSIONS_X);
	float const yBottomLeftSelectionBox		= RangeMapClamped(static_cast<float>(m_tileSelection.y), 0.f, static_cast<float>(m_dimensions.y), 0.f, NUM_HEATMAP_DIMENSIONS_Y);
	float const xTopRightSelectionBox		= RangeMapClamped(static_cast<float>(m_tileSelection.x + 1.f), 0.f, static_cast<float>(m_dimensions.x), 0.f, NUM_HEATMAP_DIMENSIONS_X);
	float const yTopRightSelectionBox		= RangeMapClamped(static_cast<float>(m_tileSelection.y + 1.f), 0.f, static_cast<float>(m_dimensions.y), 0.f, NUM_HEATMAP_DIMENSIONS_Y);

	AABB2 const tileBox = AABB2(xBottomLeftSelectionBox, yBottomLeftSelectionBox, xTopRightSelectionBox, yTopRightSelectionBox);
	AddVertsForAABB2D(tileSelectionVerts, tileBox, invertedColor);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)tileSelectionVerts.size(), tileSelectionVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::RenderTileInfoUI() const
{
	const float fontSize = 20.f;
	const int index = m_solidMap->GetIndexFromCoords(m_tileSelection);
	if (index < 0 || index >= m_dimensions.x * m_dimensions.y)
	{
		ERROR_AND_DIE(Stringf("Cannot render tile info for Tile: %i, %i", m_tileSelection.x, m_tileSelection.y));
		return;
	}

	const float heatValue = m_heatMap->GetHeatValue(index);

	std::vector<Vertex> tileInfoUIVerts;
	AddVertsForTextTriangles2D(tileInfoUIVerts, Stringf("Tile Coords: (%i, %i)", m_tileSelection.x, m_tileSelection.y), Vec2(10.f, 130.f), fontSize, Rgba8::WHITE);
	AddVertsForTextTriangles2D(tileInfoUIVerts, Stringf("Tile Value: %.0f", heatValue), Vec2(10.f, 100.f), fontSize, Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)tileInfoUIVerts.size(), tileInfoUIVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::SetNumGoalTiles(GoalTilesType numGoaltTiles)
{
	m_goalGenerationType = numGoaltTiles;
}

//-----------------------------------------------------------------------------------------------
void GameHeatMap::SetSolidGenerationType(SolidGenerationType solidGenerationType)
{
	m_solidGenerationType = solidGenerationType;
}

//-----------------------------------------------------------------------------------------------
GoalTilesType GameHeatMap::GetNumGoalTiles() const
{
	return m_goalGenerationType;
}

//-----------------------------------------------------------------------------------------------
SolidGenerationType GameHeatMap::GetSolidGenerationType() const
{
	return m_solidGenerationType;
}