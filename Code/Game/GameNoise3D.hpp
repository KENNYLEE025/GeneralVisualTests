#pragma once

#include "Game/Game.hpp"
#include "Game/Player.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"

#include <vector>

constexpr int HALF_TOTAL_BOXES_IN_X = 50;
constexpr int HALF_TOTAL_BOXES_IN_Y = 50;
constexpr int MIN_HEIGHT_Z = 1;
constexpr int MAX_HEIGHT_Z = 5;

class GameNoise3D : public Game
{
public:
	GameNoise3D();
	~GameNoise3D();

	void Startup();
	void Shutdown();

	void CreateVisualNoiseNodes();
	void InitializeGrid();
	void CreatePerlinNoiseBlocks();

	float GenerateNoise_Perlin(float x, float y);
	float GetDotProductGridGradient(int ix, int iy, float fx, float fy);
	Vec2 GetRandomGradientVector(int ix, int iy);

	void Update(float deltaSeconds) override;
	void Update_DebugKeyboard();
	void Update_ImGUI();

	void Render() const override;
	void RenderUI() const override;
	void RenderNodes() const;
	void RenderGrid() const;
	void RenderBlocks() const;

private:
	float GetZValueForNode(Vec2 const& value) const;

public:
	Game*	m_owner;
	Player* m_player;

	std::vector<Vertex> m_nodeVerts;
	std::vector<Vec3>	m_nodeCenters;

	std::vector<Vertex> m_blockVerts;
	std::vector<Vertex> m_gridVerts;

	bool m_canRenderGrid = true;
	bool m_canRenderNodes = true;
	bool m_canRenderBlocks = true;

	bool m_canOpenImGUI = false;

	Texture* m_texture = nullptr;
	SpriteSheet* m_spriteSheet = nullptr;
};