#include "Game/GameTextures.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

#include <vector>

GameTextures::GameTextures()
{
	Game::InitializeCameras();
	InitializeTextures();
}

GameTextures::~GameTextures()
{
	delete &m_texture;
	m_texture = nullptr;

	delete m_spriteSheet;
	m_spriteSheet = nullptr;
}

void GameTextures::InitializeTextures()
{
	m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/Terrain_8x8.png");
	m_spriteSheet = new SpriteSheet(*m_texture, IntVec2(8, 8));
}

void GameTextures::Update(float deltaSeconds)
{

}

void GameTextures::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	std::vector<Vertex> fullTextureVerts;

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

void GameTextures::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "Visual Test: Game Textures and Spritesheets", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "Mode (F6/F7 for Prev/Next): Nearest Point (2D)", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}