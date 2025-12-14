#include "Game/Game.hpp"
#include "Game/GameSpriteAnims.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-------------------------------------------------------------------------
GameSpriteAnims::GameSpriteAnims()
{
	Game::InitializeCameras();
	InitializeTextures();
	InitializeAnimationDefinitions();
}

//-------------------------------------------------------------------------
GameSpriteAnims::~GameSpriteAnims()
{
	delete m_spritesheet;
	m_spritesheet = nullptr;
}

void GameSpriteAnims::InitializeAnimationDefinitions()
{
	int lastIndex = m_spritesheet->GetNumSprites() - 1;
	float fps = 60.f;
	m_animationOnce = new SpriteAnimDefinition(*m_spritesheet, 0, lastIndex, fps, SpriteAnimPlaybackType::ONCE);
	m_animationLoop = new SpriteAnimDefinition(*m_spritesheet, 0, lastIndex, fps, SpriteAnimPlaybackType::LOOP);
	m_animationPingPong = new SpriteAnimDefinition(*m_spritesheet, 0, lastIndex, fps, SpriteAnimPlaybackType::PINGPONG);
}

//-------------------------------------------------------------------------
void GameSpriteAnims::InitializeTextures()
{
	if (!m_texture)
	{
		m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/Explosion_5x5.png");
	}

	if (!m_spritesheet && m_texture)
	{
		m_spritesheet = new SpriteSheet(*m_texture, IntVec2(5, 5));
	}
}

//-------------------------------------------------------------------------
void GameSpriteAnims::Update([[maybe_unused]] float deltaSeconds)
{
	UpdateFromInput(deltaSeconds);
	m_nonLoopSeconds += deltaSeconds;
	m_loopSeconds += deltaSeconds;
}

//-------------------------------------------------------------------------
void GameSpriteAnims::UpdateFromInput([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->wasKeyJustPressed('R'))
	{
		m_nonLoopSeconds = 0;
	}
}

//-------------------------------------------------------------------------
void GameSpriteAnims::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	RenderAnimations();
	RenderUI();
	
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-------------------------------------------------------------------------
void GameSpriteAnims::RenderAnimations() const
{
	SpriteDefinition const& defOnce = m_animationOnce->GetSpriteDefAtTime(m_nonLoopSeconds);
	SpriteDefinition const& defLoop = m_animationLoop->GetSpriteDefAtTime(m_loopSeconds);
	SpriteDefinition const& defPing = m_animationPingPong->GetSpriteDefAtTime(m_loopSeconds);

	std::vector<Vertex> spriteVerts;
	AABB2 onceBox = AABB2(Vec2(480.f, 120.f), Vec2(560.f, 200.f));
	AABB2 pingBox = AABB2(Vec2(600.f, 120.f), Vec2(680.f, 200.f));
	AABB2 loopBox = AABB2(Vec2(720.f, 120.f), Vec2(800.f, 200.f));

	AddVertsForAABB2D(spriteVerts, onceBox, Rgba8::WHITE, defOnce.m_UVs);
	AddVertsForAABB2D(spriteVerts, pingBox, Rgba8::WHITE, defPing.m_UVs);
	AddVertsForAABB2D(spriteVerts, loopBox, Rgba8::WHITE, defLoop.m_UVs);

	g_engine->m_renderer->BindTexture(&m_spritesheet->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)spriteVerts.size(), spriteVerts.data());
}

//-------------------------------------------------------------------------
void GameSpriteAnims::RenderUI() const
{
	std::vector<Vertex> debugTextVerts;
	float fontSize = 20.f;

	AddVertsForTextTriangles2D(debugTextVerts, "Visual Test: Game Sprite Animations", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(debugTextVerts, "Mode (F6/F7 for Prev/Next): Nearest Point (2D)", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(debugTextVerts, "R: Reset Animation for ONCE playback", Vec2(20.f, 710.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)debugTextVerts.size(), debugTextVerts.data());
}
