#include "Game/Game.hpp"
#include "Game/GameSpriteAnims.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

//-------------------------------------------------------------------------
GameSpriteAnims::GameSpriteAnims()
{
	Game::InitializeCameras();
	InitializeTextures();

	float startingFPS = m_commonFPSValues[m_commonFPSIndex];
	InitializeAnimationDefinitions(startingFPS);
	g_engine->m_input->SetCursorMode(CursorMode::POINTER);

}

//-------------------------------------------------------------------------
GameSpriteAnims::~GameSpriteAnims()
{
	delete& m_texture;
	m_texture = nullptr;

	delete m_spritesheet;
	m_spritesheet = nullptr;
}

//-------------------------------------------------------------------------
void GameSpriteAnims::InitializeAnimationDefinitions(float fps)
{
	int lastIndex			= m_spritesheet->GetNumSprites() - 1;
	if (m_animationOnce)
	{
		delete m_animationOnce;
		m_animationOnce = nullptr;
	}

	if (m_animationLoop)
	{
		delete m_animationLoop;
		m_animationLoop = nullptr;
	}

	if (m_animationPingPong)
	{
		delete m_animationPingPong;
		m_animationPingPong = nullptr;
	}

	m_animationOnce			= new SpriteAnimDefinition(*m_spritesheet, 0, lastIndex, fps, SpriteAnimPlaybackType::ONCE);
	m_animationLoop			= new SpriteAnimDefinition(*m_spritesheet, 0, lastIndex, fps, SpriteAnimPlaybackType::LOOP);
	m_animationPingPong		= new SpriteAnimDefinition(*m_spritesheet, 0, lastIndex, fps, SpriteAnimPlaybackType::PINGPONG);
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
void GameSpriteAnims::Update(float deltaSeconds)
{
	UpdateFromInput(deltaSeconds);
	m_nonLoopSeconds += deltaSeconds;
	m_loopSeconds += deltaSeconds;
}

//-------------------------------------------------------------------------
void GameSpriteAnims::UpdateFromInput([[maybe_unused]] float deltaSeconds)
{
	if (g_engine->m_input->WasKeyJustPressed('R'))
	{
		m_nonLoopSeconds = 0.f;
	}

	if (g_engine->m_input->WasKeyJustPressed('A'))
	{
		m_commonFPSIndex--;
		if (m_commonFPSIndex < 0)
		{
			m_commonFPSIndex = 7;
		}
		float startingFPS = m_commonFPSValues[m_commonFPSIndex];
		ResetFrameCounter();
		InitializeAnimationDefinitions(startingFPS);
	}
	
	if (g_engine->m_input->WasKeyJustPressed('D'))
	{
		m_commonFPSIndex++;
		if (m_commonFPSIndex > 8)
		{
			m_commonFPSIndex = 0;
		}
		float startingFPS = m_commonFPSValues[m_commonFPSIndex];
		ResetFrameCounter();
		InitializeAnimationDefinitions(startingFPS);
	}
}

//-------------------------------------------------------------------------
void GameSpriteAnims::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);

	RenderAnimations();
	RenderUI();

	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-------------------------------------------------------------------------
void GameSpriteAnims::RenderAnimations() const
{
	SpriteDefinition const& defOnce = m_animationOnce->GetSpriteDefAtTime(m_nonLoopSeconds);
	SpriteDefinition const& defLoop = m_animationLoop->GetSpriteDefAtTime(m_loopSeconds);
	SpriteDefinition const& defPing = m_animationPingPong->GetSpriteDefAtTime(m_loopSeconds);

	Vec2 const onceBoxStartPos = Vec2(300.f, 300.f);
	Vec2 const pingBoxStartPos = Vec2(700.f, 300.f);
	Vec2 const loopBoxStartPos = Vec2(1100.f, 300.f);
	Vec2 const boxScale = Vec2(200.f, 200.f);

	std::vector<Vertex> spriteVerts;
	
	AABB2 const onceBox = AABB2(onceBoxStartPos, onceBoxStartPos + boxScale);
	AABB2 const pingBox = AABB2(pingBoxStartPos, pingBoxStartPos + boxScale);
	AABB2 const loopBox = AABB2(loopBoxStartPos, loopBoxStartPos + boxScale);

	AddVertsForAABB2D(spriteVerts, onceBox, Rgba8::WHITE, defOnce.m_UVs);
	AddVertsForAABB2D(spriteVerts, pingBox, Rgba8::WHITE, defPing.m_UVs);
	AddVertsForAABB2D(spriteVerts, loopBox, Rgba8::WHITE, defLoop.m_UVs);

	Vec2 const outerBoxOffset = Vec2(25.f, 25.f);
	Vec2 const innerBoxOffset = Vec2(50.f, 50.f);

	std::vector<Vertex> boxOutlineVerts;
	AABB2 const onceOuterFrame = GetAdjustedFrameBox(onceBox, outerBoxOffset);
	AABB2 const onceInnerFrame = GetAdjustedFrameBox(onceBox, innerBoxOffset);
			   		   
	AABB2 const pingOuterFrame = GetAdjustedFrameBox(pingBox, outerBoxOffset);
	AABB2 const pingInnerFrame = GetAdjustedFrameBox(pingBox, innerBoxOffset);
			  		   
	AABB2 const loopOuterFrame = GetAdjustedFrameBox(loopBox, outerBoxOffset);
	AABB2 const loopInnerFrame = GetAdjustedFrameBox(loopBox, innerBoxOffset);

	AddVertsForAABB2D(boxOutlineVerts, onceInnerFrame, Rgba8::WHITE);
	AddVertsForAABB2D(boxOutlineVerts, pingInnerFrame, Rgba8::WHITE);
	AddVertsForAABB2D(boxOutlineVerts, loopInnerFrame, Rgba8::WHITE);
	AddVertsForAABB2D(boxOutlineVerts, onceOuterFrame, Rgba8::BLACK);
	AddVertsForAABB2D(boxOutlineVerts, pingOuterFrame, Rgba8::BLACK);
	AddVertsForAABB2D(boxOutlineVerts, loopOuterFrame, Rgba8::BLACK);

	Vec2 const captionTextOffset = Vec2(0.f, 100.f);
	float const cellHeight = 15.f;
	std::vector<Vertex> captionVerts;
	
	AddVertsForTextTriangles2D(captionVerts, "Playback: Once", onceBoxStartPos - captionTextOffset, cellHeight, Rgba8::WHITE);
	AddVertsForTextTriangles2D(captionVerts, "Playback: Loop", loopBoxStartPos - captionTextOffset, cellHeight, Rgba8::WHITE);
	AddVertsForTextTriangles2D(captionVerts, "Playback: Ping-Pong", pingBoxStartPos - captionTextOffset, cellHeight, Rgba8::WHITE);
	AddVertsForTextTriangles2D(captionVerts, Stringf("FPS: %.1f", m_commonFPSValues[m_commonFPSIndex]), Vec2(20.f, 20.f), cellHeight, Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)boxOutlineVerts.size(), boxOutlineVerts.data());

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)captionVerts.size(), captionVerts.data());

	g_engine->m_renderer->BindTexture(&m_spritesheet->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)spriteVerts.size(), spriteVerts.data());
}

//-------------------------------------------------------------------------
AABB2 GameSpriteAnims::GetAdjustedFrameBox(AABB2 const& box, Vec2 const& offset) const
{
	return AABB2(box.m_mins - offset, box.m_maxs + offset);
}

//-------------------------------------------------------------------------
void GameSpriteAnims::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game Sprite Animations", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "R: Reset Animation for ONCE playback", Vec2(20.f, 710.f), fontSize, Rgba8(0, 255, 0, 127));
	AddVertsForTextTriangles2D(uiTextVerts, "A/D: Increase/Decrease FPS", Vec2(20.f, 680.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

//-------------------------------------------------------------------------
void GameSpriteAnims::ResetFrameCounter()
{
	m_nonLoopSeconds = 0.f;
	m_loopSeconds = 0.f;
}