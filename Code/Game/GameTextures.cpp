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
	UpdateFromInput(deltaSeconds);
}

//-------------------------------------------------------------------------
void GameTextures::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	RenderTextures();
	RenderUI();

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

void GameTextures::UpdateFromInput([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed('A'))
	{
		if ((m_spriteIndex - 1) < 0)
		{
			return;
		}
		m_spriteIndex--;
	}

	if (g_engine->m_input->wasKeyJustPressed('D'))
	{
		if ((m_spriteIndex + 1) == m_spriteSheet->GetNumSprites())
		{
			return;
		}
		m_spriteIndex++;
	}
}

//-------------------------------------------------------------------------
void GameTextures::RenderTextures() const
{
	// Single Tile Rendering Positions
	std::vector<Vertex> textureVerts;
	float const centerOffset = 100.f;
	Vec2 const bottomLeftBoxCoords = Vec2((SCREEN_SIZE_X / 2.f) - centerOffset, (SCREEN_SIZE_Y / 2.f) - centerOffset);
	Vec2 const topRightBoxCoords = Vec2((SCREEN_SIZE_X / 2.f) + centerOffset, (SCREEN_SIZE_Y / 2.f) + centerOffset);
	AABB2 const textureBox = AABB2(bottomLeftBoxCoords, topRightBoxCoords);
	AddVertsForAABB2D(textureVerts, textureBox, Rgba8::WHITE, m_spriteSheet->GetUVsForSprite(m_spriteIndex));

	g_engine->m_renderer->BindTexture(&m_spriteSheet->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)textureVerts.size(), textureVerts.data());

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


	std::vector<Vertex> captionVerts;
	float const textSize = 20.f;
	Vec2 const textOffset = Vec2(-450.f, -200.f);
	Vec2 const textPosition = Vec2((SCREEN_SIZE_X / 2.f) + textOffset.x, (SCREEN_SIZE_Y / 2.f) + textOffset.y);
	IntVec2 spriteCoords = IntVec2(m_spriteIndex % m_spriteSheet->GetSpritesPerRow(), m_spriteIndex / m_spriteSheet->GetSpritesPerRow());
	
	AddVertsForTextTriangles2D(captionVerts, Stringf("Sprite Coordinates (starting from top left to bottom right): %i, %i", spriteCoords.x, spriteCoords.y), textPosition, textSize, Rgba8::WHITE);
	
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)captionVerts.size(), captionVerts.data());
}

//-------------------------------------------------------------------------
void GameTextures::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "Visual Test: Game Textures and Spritesheets", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "A/D: Next/Previous Sprite of SpriteSheet", Vec2(20.f, 680.f), fontSize, Rgba8(0, 255, 0, 127));


	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}