#pragma once

#include "Game/Game.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/Texture.hpp"

//-------------------------------------------------------------------------
class GameTextures : public Game
{
public:
	GameTextures();
	~GameTextures();

	void InitializeTextures();

	void Update(float deltaSeconds) override;
	void UpdateTexture(float deltaSeconds);

	void Render() const override;
	void RenderTextures() const;
	void RenderUI() const override;

	IntVec2 GetCoordsFromIndex(int index) const;
	int GetIndexFromCoords(IntVec2 coords) const;
	bool IsCoordsInBounds(IntVec2 coords);

protected:
	Texture* m_texture = nullptr;
	SpriteSheet* m_spriteSheet = nullptr;

private:
	int m_spriteIndex = 0;
};