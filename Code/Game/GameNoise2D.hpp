#pragma once

#include "Game/Game.hpp"
#include "Engine/Math/AABB2.hpp"

//-------------------------------------------------------------------------
class GameNoise2D : public Game
{
public:
	GameNoise2D();
	~GameNoise2D();

	void InitializeNoiseGraph();

	void Update(float deltaSeconds) override;
	void Update_ImGUI();

	void Render() const override;
	void RenderUI() const override;
	void Render_ImGUI() const;

	void ResetDefaultValues();

public:
	int		m_octaves = 4;				// Number of noise octaves (detail layers)
	int		m_frequency = 6;			// Base frequency (terrain scale)
	float	m_persistence = 0.5f;		// Persistence (how much each octave contributes)
	int		m_lacunarity = 2;			// Lacunarity (frequency multiplier per octave)


private:
	AABB2 m_noiseGraphBox;


};