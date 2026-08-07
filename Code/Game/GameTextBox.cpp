#include "Game/GameTextBox.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
GameTextBox::GameTextBox()
{
	Game::InitializeCameras();
	InitializeTextures();
	InitializeTextBox();
	g_engine->m_input->SetCursorMode(CursorMode::POINTER);

}

//-----------------------------------------------------------------------------------------------
void GameTextBox::InitializeTextBox()
{
	m_bottomLeftTextBoxCorner = Vec2(SCREEN_CENTER_X - 100.f, SCREEN_CENTER_Y - 100.f);
	m_topRightTextBoxCorner = Vec2(SCREEN_CENTER_X + 100.f, SCREEN_CENTER_Y + 100.f);
	
	m_mode = SHRINK_TO_FIT;
	m_textAlignment = Vec2(0.f, 1.f);
	m_text = "This is a test";
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::InitializeTextures()
{
	m_font = g_engine->m_renderer->CreateOrGetBitmapFont("Data/Fonts/SquirrelFixedFont");
}

//-----------------------------------------------------------------------------------------------
GameTextBox::~GameTextBox()
{
	delete m_font;
	m_font = nullptr;
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::Update(float deltaSeconds)
{
	UpdateTextBoxPositionFromInput(deltaSeconds);
	UpdateGameMode();
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::UpdateTextBoxPositionFromInput([[maybe_unused]] float deltaSeconds)
{
	// WASD - Bottom Left Point of Textbox to be moved
	bool canBottomLeftPointMoveUp		= g_engine->m_input->IsKeyDown('W') && !IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.y, m_topRightTextBoxCorner.y);
	bool canBottomLeftPointMoveRight	= g_engine->m_input->IsKeyDown('D') && !IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.x, m_topRightTextBoxCorner.x);
	bool canBottomLeftPointMoveLeft		= g_engine->m_input->IsKeyDown('A');
	bool canBottomLeftPointMoveDown		= g_engine->m_input->IsKeyDown('S');

	if (canBottomLeftPointMoveLeft)		m_bottomLeftTextBoxCorner.x -= TEXTBOX_MOVE_SPEED * deltaSeconds;
	if (canBottomLeftPointMoveRight)	m_bottomLeftTextBoxCorner.x += TEXTBOX_MOVE_SPEED * deltaSeconds;
	if (canBottomLeftPointMoveUp)		m_bottomLeftTextBoxCorner.y += TEXTBOX_MOVE_SPEED * deltaSeconds;
	if (canBottomLeftPointMoveDown)		m_bottomLeftTextBoxCorner.y -= TEXTBOX_MOVE_SPEED * deltaSeconds;

	// IJKL - Top Right Point of Textbox to be moved
	bool canTopRightPointMoveUp			= g_engine->m_input->IsKeyDown('I');
	bool canTopRightPointMoveRight		= g_engine->m_input->IsKeyDown('L');
	bool canTopRightPointMoveLeft		= g_engine->m_input->IsKeyDown('J') && !IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.x, m_topRightTextBoxCorner.x);
	bool canTopRightPointMoveDown		= g_engine->m_input->IsKeyDown('K') && !IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.y, m_topRightTextBoxCorner.y);

	if (canTopRightPointMoveLeft)		m_topRightTextBoxCorner.x -= TEXTBOX_MOVE_SPEED * deltaSeconds;
	if (canTopRightPointMoveRight)		m_topRightTextBoxCorner.x += TEXTBOX_MOVE_SPEED * deltaSeconds;
	if (canTopRightPointMoveUp)			m_topRightTextBoxCorner.y += TEXTBOX_MOVE_SPEED * deltaSeconds;
	if (canTopRightPointMoveDown)		m_topRightTextBoxCorner.y -= TEXTBOX_MOVE_SPEED * deltaSeconds;

	// Left / Right Mouse Button - Bottom Left / Top Right of Textbox to be moved
	if (g_engine->m_input->IsKeyDown(KEYCODE_LEFT_MOUSE_BUTTON))
	{
		AABB2 screenBox = AABB2(m_screenCamera->GetOrthoBottomLeft(), m_screenCamera->GetOrthoTopRight());
		Vec2 mousePos = g_engine->m_window->GetNormalizedMouseUV();
		m_bottomLeftTextBoxCorner = screenBox.GetPointAtUV(mousePos);

		if (IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.x, m_topRightTextBoxCorner.x))
		{
			m_bottomLeftTextBoxCorner.x = m_topRightTextBoxCorner.x - MIN_TEXTBOX_SIZE;
		}
		if (IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.y, m_topRightTextBoxCorner.y))
		{
			m_bottomLeftTextBoxCorner.y = m_topRightTextBoxCorner.y - MIN_TEXTBOX_SIZE;
		}
	}
	if (g_engine->m_input->IsKeyDown(KEYCODE_RIGHT_MOUSE_BUTTON))
	{
		AABB2 screenBox = AABB2(m_screenCamera->GetOrthoBottomLeft(), m_screenCamera->GetOrthoTopRight());
		Vec2 mousePos = g_engine->m_window->GetNormalizedMouseUV();
		m_topRightTextBoxCorner = screenBox.GetPointAtUV(mousePos);

		if (IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.x, m_topRightTextBoxCorner.x))
		{
			m_topRightTextBoxCorner.x = m_bottomLeftTextBoxCorner.x + MIN_TEXTBOX_SIZE;
		}
		if (IsTextBoxTooSmall(m_bottomLeftTextBoxCorner.y, m_topRightTextBoxCorner.y))
		{
			m_topRightTextBoxCorner.y = m_bottomLeftTextBoxCorner.y + MIN_TEXTBOX_SIZE;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::UpdateGameMode()
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_RIGHTARROW))
	{
		m_mode = static_cast<TextBoxMode>((m_mode + NUM_TEXTBOX_MODES + 1) % NUM_TEXTBOX_MODES);
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_LEFTARROW))
	{
		m_mode = static_cast<TextBoxMode>((m_mode + NUM_TEXTBOX_MODES - 1) % NUM_TEXTBOX_MODES);
	}
}

//-----------------------------------------------------------------------------------------------
bool GameTextBox::IsTextBoxTooSmall(float bottomLeftSideAxis, float topRightSideAxis)
{
	return topRightSideAxis - bottomLeftSideAxis <= MIN_TEXTBOX_SIZE;
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	RenderMovableTextBox();
	RenderMovablePoints();
	RenderTextBoxDebug();
	RenderUI();

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::RenderMovablePoints() const 
{
	std::vector<Vertex> textBoxPointVerts;
	float pointRadius = 3.f;
	Rgba8 pointColor = Rgba8::ORANGE;

	AddVertsForDisc2D(textBoxPointVerts, m_bottomLeftTextBoxCorner, pointRadius, pointColor);
	AddVertsForDisc2D(textBoxPointVerts, m_topRightTextBoxCorner, pointRadius, pointColor);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)textBoxPointVerts.size(), textBoxPointVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::RenderTextBoxDebug() const
{
	std::vector<Vertex> debugVerts;
	float fontSize = 20.f;
	std::string modeName;

	switch (m_mode)
	{
	case SHRINK_TO_FIT:		modeName = "SHRINK TO FIT";		break;
	case OVERRUN:			modeName = "OVERRUN";			break;
	}

	AddVertsForTextTriangles2D(debugVerts, "Mode: " +  modeName, Vec2(20.f, 20.f), fontSize, Rgba8(255, 255, 255, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)debugVerts.size(), debugVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::RenderMovableTextBox() const
{
	if (!m_font)
	{
		return;
	}

	// --------------------------------
	// Draw textbox outline
	std::vector<Vertex> textBoxVerts;
	Vec2 const			textBoxOutlineThickness	= Vec2(1.f, 1.f);
	Rgba8 const			textBoxOutlineColor		= Rgba8::WHITE;
	AABB2 const			innerTextBoxOutline		= AABB2(m_bottomLeftTextBoxCorner, m_topRightTextBoxCorner);
	AABB2 const			outerTextBoxOutLine		= AABB2(m_bottomLeftTextBoxCorner - textBoxOutlineThickness, m_topRightTextBoxCorner + textBoxOutlineThickness);
	AddVertsForAABB2D(textBoxVerts, outerTextBoxOutLine, textBoxOutlineColor);
	AddVertsForAABB2D(textBoxVerts, innerTextBoxOutline, Rgba8::BLACK);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)textBoxVerts.size(), textBoxVerts.data());

	// --------------------------------
	// Draw actual text
	std::vector<Vertex> textVerts;
	float const			textCellHeight = 36.f;
	Rgba8 const			textColor = Rgba8::GREEN;
	float const			textCellAspectScale = 1.f;
	
	m_font->AddVertsForTextInBox2D(textVerts, m_text, innerTextBoxOutline, textCellHeight, textColor, textCellAspectScale, m_textAlignment, m_mode);
	g_engine->m_renderer->BindTexture(&m_font->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameTextBox::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game Text Box Simulation", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "WASD/ Left Mouse Button: Move Bottom Left Textbox Point", Vec2(20.f, 710.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "IJKL / Right Mouse Button: Move Top Right of Textbox Point", Vec2(20.f, 680.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "Left / Right Arrow: Change Textbox Mode", Vec2(20.f, 650.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}