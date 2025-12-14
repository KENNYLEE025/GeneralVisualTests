#pragma once

#include "Game/Game.hpp"
#include "Engine/Renderer/BitmapFont.hpp"

class GameTextBox : public Game
{
public:
	GameTextBox();
	~GameTextBox();

	void Startup();
	void Shutdown();

	void Update(float deltaSeconds) override;
	void Render() const override;
	void RenderUI() const override;

protected:
	BitmapFont* m_font = nullptr;
	AABB2*		m_textBox = nullptr;
};