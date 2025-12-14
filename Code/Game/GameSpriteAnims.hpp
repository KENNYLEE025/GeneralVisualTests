#pragma once

#include "Game/Game.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/SpriteAnimDefinition.hpp"

class GameSpriteAnims : public Game
{
public:
	GameSpriteAnims();
	~GameSpriteAnims();

	void InitializeAnimationDefinitions();

	void InitializeTextures();

	void Update(float deltaSeconds) override;
	void UpdateFromInput(float deltaSeconds);

	void Render() const override;
	void RenderAnimations() const;
	void RenderUI() const override;

protected: 
	Texture*		m_texture		= nullptr;
	SpriteSheet*	m_spritesheet	= nullptr;

	SpriteAnimDefinition* m_animationOnce = nullptr;
	SpriteAnimDefinition* m_animationLoop = nullptr;
	SpriteAnimDefinition* m_animationPingPong = nullptr;
	
	float			m_nonLoopSeconds = 0.f;
	float			m_loopSeconds = 0.f;
};


