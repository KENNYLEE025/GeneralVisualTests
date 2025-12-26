#pragma once

//-----------------------------------------------------------------------------------------------
// TODO: Add EventSystem for adding strings to list 

#include "Game/Game.hpp"
#include "Engine/Renderer/BitmapFont.hpp"

//-----------------------------------------------------------------------------------------------
class GameTextBox : public Game
{
public:
	GameTextBox();
	~GameTextBox();

	void InitializeTextures();
	void InitializeTextBox();

	void Startup();
	void Shutdown();

	void Update(float deltaSeconds) override;
	void UpdateTextBoxPositionFromInput(float deltaSeconds);
	void UpdateGameMode();

	void Render() const override;
	void RenderUI() const override;
	void RenderMovableTextBox() const;
	void RenderMovablePoints() const;
	void RenderTextBoxDebug() const;

	bool IsTextBoxTooSmall(float bottomLeftSideAxis, float topRightSideAxis);

protected:
	BitmapFont* m_font = nullptr;
	AABB2*		m_textBox = nullptr;
	Vec2		m_textAlignment = Vec2(0.f, 1.f);

private:
	Vec2 m_bottomLeftTextBoxCorner = Vec2(0.f, 0.f);
	Vec2 m_topRightTextBoxCorner = Vec2(0.f, 0.f);

	std::string m_text;

	TextBoxMode m_mode = SHRINK_TO_FIT;
};