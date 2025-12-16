#pragma once

#include "Game/Game.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/SpriteAnimDefinition.hpp"

//-------------------------------------------------------------------------
class GameSpriteAnims : public Game
{
public:
	GameSpriteAnims();
	~GameSpriteAnims();

	void	InitializeAnimationDefinitions(float fps);
	void	InitializeTextures();

	void	Update(float deltaSeconds) override;
	void	UpdateFromInput(float deltaSeconds);

	void	Render() const override;
	void	RenderAnimations() const;
	void	RenderUI() const override;

	void	ResetFrameCounter();
	
	AABB2	GetAdjustedFrameBox(AABB2 const& box, Vec2 const& offset) const;

protected: 
	Texture*				m_texture				= nullptr;
	SpriteSheet*			m_spritesheet			= nullptr;

	SpriteAnimDefinition*	m_animationOnce			= nullptr;
	SpriteAnimDefinition*	m_animationLoop			= nullptr;
	SpriteAnimDefinition*	m_animationPingPong		= nullptr;
	
	float					m_nonLoopSeconds		= 0.f;
	float					m_loopSeconds			= 0.f;
	float					m_framesPerSecond		= 0.f;

private:
	const float				m_commonFPSValues[8]	= {1.f, 2.f, 5.f, 10.f, 24.f, 30.f, 60.f, 120.f};
	int						m_commonFPSIndex		= 4;
};