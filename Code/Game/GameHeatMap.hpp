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
	void RenderUI() const override;

protected:
	TileHeatMap* m_heatmap = nullptr;
	IntVec2 m_dimensions;
	
private:
	Camera* m_gameCamera = nullptr;		// override camera for this simulation
	Vec2 m_cameraCenter = Vec2(0.f, 0.f);
	float m_cameraScale = 0.f;
};