#pragma once

#include "Game/Game.hpp"
#include "Engine/Core/TileHeatMap.hpp"

enum GenerationType
{
	SPLATTER,
	WORM,
	NUM_GENERATION_TYPES
};

//-----------------------------------------------------------------------------------------------
class GameHeatMap : public Game
{
public:
	GameHeatMap();
	~GameHeatMap();

	void InitializeHeatMaps();
	void InitializeHeatmapCamera();

	void Update(float deltaSeconds) override;
	void UpdateHeatMapRange(float deltaSeconds);
	void RefreshHeatMapFromKeyboard(float deltaSeconds);

	void Render() const override;
	void RenderHeatMap() const;
	void RenderUI() const override;
	void RenderInfo() const;

protected:
	TileHeatMap* m_heatMap;
	TileHeatMap* m_solidMap;

	IntVec2 m_dimensions;
	int		m_numSolids			= 100;
	Rgba8	m_heatMapStartColor = Rgba8::GREEN;
	Rgba8	m_heatMapEndColor	= Rgba8::BLACK;
	int		m_maxHeatMapRange	= 0;

private:
	Camera* m_gameCamera		= nullptr;		// override camera for this simulation
	Vec2	m_cameraCenter		= Vec2(0.f, 0.f);
	float	m_cameraScale		= 0.f;
	bool	m_canReloadMap		= false;
};