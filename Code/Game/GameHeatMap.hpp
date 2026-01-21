#pragma once

#include "Game/Game.hpp"
#include "Engine/Core/TileHeatMap.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
enum SolidGenerationType
{
	NO_SOLIDS_GENERATION,
	SPLATTERED_SOLIDS_GENERATION,
	WORM_SOLIDS_GENERATION,
	NUM_SOLID_GENERATIONS
};

//-----------------------------------------------------------------------------------------------
enum GoalTilesType
{
	ONE_GOAL,
	SPLATTERED,
	WORM,
	NUM_GOALS_TYPE
};

//-----------------------------------------------------------------------------------------------
enum WormType
{
	SOLID,
	GOAL,
	NUM_WORM_TYPE
};

//-----------------------------------------------------------------------------------------------
class GameHeatMap : public Game
{
public:
	GameHeatMap();
	~GameHeatMap();

	//---------------------------------------------------------------------------------------
	// Heat Map Construction
	void					InitializeHeatMaps();
	void					InitializeHeatmapCamera();
	void					SetTileSelector();

	std::vector<IntVec2>	GenerateSplatteredGoalTileIndex(TileHeatMap* m_heatMap, std::vector<int> tileIndexes);

	void					Update(float deltaSeconds) override;
	void					UpdateHeatMapRange(float deltaSeconds);

	//---------------------------------------------------------------------------------------
	// Enum state changes - Solid + Goal
	void					ToggleSolidGenerationType(float deltaSeconds);
	void					ToggleGoalGenerationType(float deltaSeconds);

	//---------------------------------------------------------------------------------------
	// HeatMap Modifications
	void					ModifyHeatMapSolidTileCount(int amount);
	void					ModifyHeatMapGoalTileCount(int amount);
	void					RegenerateHeatMapFromTiles();
	void					RefreshHeatMapFromKeyboard(float deltaSeconds);
	void					ModifyHeatMapFromInput(float deltaSeconds);
	void					ReloadHeatMapCheck();
	void					MoveReferenceTile(float deltaSeconds);

	std::vector<IntVec2>	GetDefaultTiles() const;

	//---------------------------------------------------------------------------------------
	// Render Functions
	void					Render() const override;
	void					RenderHeatMap() const;
	void					RenderUI() const override;
	void					RenderInfo() const;
	void					RenderTileSelection() const;
	void					RenderTileInfoUI() const;

protected:
	
	//---------------------------------------------------------------------------------------
	// Private Variables' Helper functions
	void					SetNumGoalTiles(GoalTilesType numStartTiles);
	void					SetSolidGenerationType(SolidGenerationType solidGenerationType);

	GoalTilesType			GetNumGoalTiles() const;
	SolidGenerationType		GetSolidGenerationType() const;

	//---------------------------------------------------------------------------------------
	// Solid Value Generation
	std::vector<IntVec2>	GenerateWorms(std::vector<IntVec2> startTileIndex, int maxWormFuel, WormType wormType);
	std::vector<IntVec2>	GenerateScatteredSolids(std::vector<int>& tileIndexes, int numSolids);

private:
	void					InitializeHeatMapMode();

protected:
	TileHeatMap* m_heatMap;		
	TileHeatMap* m_solidMap;

	IntVec2 m_dimensions;
	int		m_goalTileCount		= DEFAULT_GOAL_TILE_COUNT;
	int		m_numSolids			= DEFAULT_NUM_SOLIDS;
	int		m_solidWormFuel		= DEFAULT_SOLID_WORM_FUEL;
	int		m_goalWormFuel		= DEFAULT_GOAL_WORM_FUEL;
	
	Rgba8	m_heatMapStartColor = Rgba8::BLACK;
	Rgba8	m_heatMapGoalColor	= Rgba8::GREEN;
	Rgba8	m_solidColor		= Rgba8(32, 32, 32, 255);
	
	int		m_maxHeatMapRange	= 0;

private:
	Camera* m_gameCamera		= nullptr;		// override camera for this simulation
	Vec2	m_cameraCenter		= Vec2(0.f, 0.f);
	float	m_cameraScale		= 0.f;
	bool	m_canReloadMap		= false;

	float	m_inputTimer		= 0.f;

	SolidGenerationType		m_solidGenerationType	= NO_SOLIDS_GENERATION;
	GoalTilesType			m_goalGenerationType	= ONE_GOAL;

	std::vector<IntVec2> m_solidTiles;
	std::vector<IntVec2> m_goalTiles;
	
	IntVec2 m_tileSelection;
};