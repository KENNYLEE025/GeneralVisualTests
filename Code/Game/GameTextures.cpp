#include "Game/GameTextures.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

#include <vector>

//-------------------------------------------------------------------------
GameTextures::GameTextures()
{
	Game::InitializeCameras();
	InitializeTextures();
}

//-------------------------------------------------------------------------
GameTextures::~GameTextures()
{
	delete &m_texture;
	m_texture = nullptr;

	delete m_spriteSheet;
	m_spriteSheet = nullptr;
}

//-------------------------------------------------------------------------
void GameTextures::InitializeTextures()
{
	m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/Terrain_8x8.png");
	m_spriteSheet = new SpriteSheet(*m_texture, IntVec2(8, 8));
	m_spriteIndex = 0;
}

//-------------------------------------------------------------------------
void GameTextures::Update(float deltaSeconds)
{
	UpdateTexture(deltaSeconds);
}

//-------------------------------------------------------------------------
void GameTextures::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	RenderTextures();
	RenderUI();

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-------------------------------------------------------------------------
void GameTextures::UpdateTexture([[maybe_unused]] float deltaSeconds)
{
	IntVec2 currentToNextCoords = GetCoordsFromIndex(m_spriteIndex);
	bool keyPressed = false;

	// Get keyboard input in preparation to move the next texture
	// y coord movement is reversed
	if (g_engine->m_input->wasKeyJustPressed('W'))
	{
		currentToNextCoords.y -= 1;
		keyPressed = true;
	}
	if (g_engine->m_input->wasKeyJustPressed('S'))
	{
		currentToNextCoords.y += 1;
		keyPressed = true;
	}
	if (g_engine->m_input->wasKeyJustPressed('A'))
	{
		currentToNextCoords.x -= 1;
		keyPressed = true;
	}
	if (g_engine->m_input->wasKeyJustPressed('D'))
	{
		currentToNextCoords.x += 1;
		keyPressed = true;
	}

	if (!keyPressed)
	{
		return;
	}

	if (!IsCoordsInBounds(currentToNextCoords))
	{
		return;
	}

	m_spriteIndex = GetIndexFromCoords(currentToNextCoords);
}

//-------------------------------------------------------------------------
IntVec2 GameTextures::GetCoordsFromIndex(int index) const
{
	int xCoord = index % m_spriteSheet->GetSpritesPerRow();
	int yCoord = index / m_spriteSheet->GetSpritesPerRow();
	return IntVec2(xCoord, yCoord);
}

//-------------------------------------------------------------------------
int GameTextures::GetIndexFromCoords(IntVec2 coords) const
{
	int index = coords.y * m_spriteSheet->GetSpritesPerRow() + coords.x;
	return index;
}

//-------------------------------------------------------------------------
bool GameTextures::IsCoordsInBounds(IntVec2 coords)
{
	return (coords.x >= 0 && coords.x <= (m_spriteSheet->GetSpritesPerRow() - 1)
		&& coords.y >= 0 && coords.y <= (m_spriteSheet->GetSpritesPerColumn() - 1));
}

//-------------------------------------------------------------------------
void GameTextures::RenderTextures() const
{
	//---------------------------------------------------------------------
	// Single Tile Rendering Positions
	std::vector<Vertex> textureVerts;
	float const centerOffset = 100.f;
	Vec2 const bottomLeftBoxCoords = Vec2((SCREEN_SIZE_X / 2.f) - centerOffset, (SCREEN_SIZE_Y / 2.f) - centerOffset);
	Vec2 const topRightBoxCoords = Vec2((SCREEN_SIZE_X / 2.f) + centerOffset, (SCREEN_SIZE_Y / 2.f) + centerOffset);
	AABB2 const textureBox = AABB2(bottomLeftBoxCoords, topRightBoxCoords);
	AddVertsForAABB2D(textureVerts, textureBox, Rgba8::WHITE, m_spriteSheet->GetUVsForSprite(m_spriteIndex));

	g_engine->m_renderer->BindTexture(&m_spriteSheet->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)textureVerts.size(), textureVerts.data());

	//---------------------------------------------------------------------
	// SpriteSheet Rendering Position
	std::vector<Vertex> referenceSpriteVerts;
	float const referenceSpriteOffset = 500.f;
	float const referenceSpriteSize = 400.f;
	Vec2 const bottomLeftSpriteStartPosition = Vec2(SCREEN_SIZE_X - referenceSpriteOffset, SCREEN_SIZE_Y - referenceSpriteOffset);
	Vec2 const topRightReferenceSpritePosition = Vec2(bottomLeftSpriteStartPosition.x + referenceSpriteSize, bottomLeftSpriteStartPosition.y + referenceSpriteSize);
	AABB2 const referenceBox = AABB2(bottomLeftSpriteStartPosition, topRightReferenceSpritePosition);
	AddVertsForAABB2D(referenceSpriteVerts, referenceBox, Rgba8::WHITE);
	
	g_engine->m_renderer->BindTexture(&m_spriteSheet->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)referenceSpriteVerts.size(), referenceSpriteVerts.data());

	//---------------------------------------------------------------------
	// SpriteSheet Highlighted UVs
	std::vector<Vertex> highlightedBoxVerts;
	
	float const spriteBoxX = static_cast<float>(referenceSpriteSize / m_spriteSheet->GetSpritesPerRow());
	float const spriteBoxY = static_cast<float>(referenceSpriteSize / m_spriteSheet->GetSpritesPerColumn());
	
	// Calculate number of rows and columns
	float xSpriteSize = referenceSpriteSize / static_cast<float>(m_spriteSheet->GetSpritesPerColumn());
	float ySpriteSize = referenceSpriteSize / static_cast<float>(m_spriteSheet->GetSpritesPerRow());
	
	// Get current spritesheet index and calculate selected sprite
	IntVec2 spriteSheetCoords = GetCoordsFromIndex(m_spriteIndex);

	float xBottomLeftHighlightedBox = bottomLeftSpriteStartPosition.x + static_cast<float>(spriteSheetCoords.x) * xSpriteSize;
	float yBottomLeftHighlightedBox = topRightReferenceSpritePosition.y - static_cast<float>(spriteSheetCoords.y) * ySpriteSize - ySpriteSize;

	float xTopRightHighlightedBox = xBottomLeftHighlightedBox + xSpriteSize;
	float yTopRightHighlightedBox = yBottomLeftHighlightedBox + ySpriteSize;

	AABB2 highlightedBox = AABB2(xBottomLeftHighlightedBox, yBottomLeftHighlightedBox, xTopRightHighlightedBox, yTopRightHighlightedBox);
	AddVertsForAABB2D(highlightedBoxVerts, highlightedBox, Rgba8(0, 127, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)highlightedBoxVerts.size(), highlightedBoxVerts.data());

	//---------------------------------------------------------------------
	// Captions
	std::vector<Vertex> captionVerts;
	float const textSize = 20.f;
	Vec2 const textOffset = Vec2(-450.f, -200.f);
	Vec2 const textPosition = Vec2((SCREEN_SIZE_X / 2.f) + textOffset.x, (SCREEN_SIZE_Y / 2.f) + textOffset.y);
	IntVec2 spriteCoords = IntVec2(m_spriteIndex % m_spriteSheet->GetSpritesPerRow(), m_spriteIndex / m_spriteSheet->GetSpritesPerRow());
	
	Vec2 uvMins = m_spriteSheet->GetUVsForSprite(m_spriteIndex).m_mins;
	Vec2 uvMaxs = m_spriteSheet->GetUVsForSprite(m_spriteIndex).m_maxs;

	AddVertsForTextTriangles2D(captionVerts, Stringf("Sprite Coordinates (starting from top left to bottom right): %i, %i", spriteCoords.x, spriteCoords.y), textPosition, textSize, Rgba8::WHITE);
	AddVertsForTextTriangles2D(captionVerts, Stringf("Sprite Index: %i", m_spriteIndex), textPosition - Vec2(0.f, textSize), textSize, Rgba8::WHITE);
	AddVertsForTextTriangles2D(captionVerts, Stringf("Sprite UVs: (%.5f, %.5f), (%.5f, %.5f)", uvMins.x, uvMins.y, uvMaxs.x, uvMaxs.y), textPosition - Vec2(0.f, textSize + 20.f), textSize, Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)captionVerts.size(), captionVerts.data());
}

//-------------------------------------------------------------------------
void GameTextures::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game Textures and Spritesheets", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "WASD: Change Sprite of SpriteSheet", Vec2(20.f, 680.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}