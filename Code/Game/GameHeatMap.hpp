#pragma once

#include "Game/Game.hpp"
#include "Engine/Core/TileHeatMap.hpp"

//-----------------------------------------------------------------------------------------------
class GameHeatMap : public Game
{
public:
	GameHeatMap();
	~GameHeatMap();

	void InitializeHeatMap();
	void InitializeHeatmapCamera();

	void Update(float deltaSeconds) override;
	
	void Render() const override;
	void RenderHeatMap() const;
	void RenderUI() const override;

protected:
	IntVec2 m_dimensions;
	TileHeatMap* m_heatMap;
	
private:
	Camera* m_gameCamera = nullptr;		// override camera for this simulation
	Vec2	m_cameraCenter = Vec2(0.f, 0.f);
	float	m_cameraScale = 0.f;

	int		m_numSolids = 10;
};