#include "Game/GameNoise3D.hpp"

#include "Game/App.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/Easing.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

#include "ThirdParty/ImGui/imgui.h"

//-----------------------------------------------------------------------------------------------
GameNoise3D::GameNoise3D()
{
	m_player = new Player(this);
	g_engine->m_input->SetCursorMode(CursorMode::FPS);
	
	m_texture = g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/MCSpriteSheets.png");
	m_spriteSheet = new SpriteSheet(*m_texture, IntVec2(30, 15));


	Startup();
}

//-----------------------------------------------------------------------------------------------
GameNoise3D::~GameNoise3D()
{
	if (m_player)
	{
		delete m_player;
		m_player = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::Startup()
{
	InitializeGrid();
	CreateVisualNoiseNodes();
	CreatePerlinNoiseBlocks();
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::CreateVisualNoiseNodes()
{
	float boxHalfThickness = 0.06f;

	for (int x = -HALF_TOTAL_BOXES_IN_X; x <= HALF_TOTAL_BOXES_IN_X; x++)
	{
		for (int y = -HALF_TOTAL_BOXES_IN_Y; y <= HALF_TOTAL_BOXES_IN_Y; y++)
		{
			Rgba8 color = Rgba8::WHITE;

			// Random Elevation Noise
			int randomNoiseZ = g_rng->RollRandomIntInRange(MIN_HEIGHT_Z, MAX_HEIGHT_Z);

			Vec3 debugCenter = Vec3((float)x, (float)y, (float)randomNoiseZ);
			Vec3 lowerBounds = Vec3(debugCenter.x - boxHalfThickness, debugCenter.y - boxHalfThickness, debugCenter.z - boxHalfThickness);
			Vec3 upperBounds = Vec3(debugCenter.x + boxHalfThickness, debugCenter.y + boxHalfThickness, debugCenter.z + boxHalfThickness);
			AABB3 localBounds = AABB3(lowerBounds, upperBounds);

			AddVertsForAABB3D(m_nodeVerts, localBounds, color);
			m_nodeCenters.push_back(localBounds.GetCenter());
		}
	}
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::InitializeGrid()
{
	Rgba8 majorGridXColor = Rgba8::LIME;
	Rgba8 majorGridYColor = Rgba8::RED;
	Rgba8 minorGridColor = Rgba8::GRAY;
	int MAX_GRID_COUNT = 100;

	for (int gridIndex = 0; gridIndex < MAX_GRID_COUNT; gridIndex++)
	{
		AddVertsForAABB3D(m_gridVerts, AABB3(-50.f, -50.01f + gridIndex, -0.005f, 50.f, -49.99f + gridIndex, 0.005f), Rgba8::GRAY);
		AddVertsForAABB3D(m_gridVerts, AABB3(-50.01f + gridIndex, -50.0f, -0.005f, -49.99f + gridIndex, 50.f, 0.005f), Rgba8::GRAY);
	}

	// X axis
	for (int x = 0; x < 105; x += 5)
	{
		if (x == 50)
		{
			AddVertsForAABB3D(m_gridVerts, AABB3(-50.05f + x, -50.f, -0.05f, -49.95f + x, 50.f, 0.05f), Rgba8::LIME);
		}
		else
		{
			AddVertsForAABB3D(m_gridVerts, AABB3(-50.05f + x, -50.f, -0.05f, -49.97f + x, 50.f, 0.05f), Rgba8::GREEN);
		}
	}

	// Y axis
	for (int y = 0; y < 105; y += 5)
	{
		if (y == 50)
		{
			AddVertsForAABB3D(m_gridVerts, AABB3(-50.f, -50.05f + y, -0.05f, 50.f, -49.95f + y, 0.05f), Rgba8::RED);
		}
		else
		{
			AddVertsForAABB3D(m_gridVerts, AABB3(-50.f, -50.05f + y, -0.05f, 50.f, -49.95f + y, 0.05f), Rgba8::DARK_RED);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::CreatePerlinNoiseBlocks()
{
	for (int x = -HALF_TOTAL_BOXES_IN_X + 1; x <= HALF_TOTAL_BOXES_IN_X; x++)
	{
		for (int y = -HALF_TOTAL_BOXES_IN_Y + 1; y <= HALF_TOTAL_BOXES_IN_Y; y++)
		{
			float val = 0.f;
			float frequency = 5.f;
			float amplitude = 1.f;
			float totalAmplitude = 0.f;

			for (int octaveIndex = 0; octaveIndex < 3; octaveIndex++)
			{
				float perlinNoiseX = (float)x * frequency / (float)(HALF_TOTAL_BOXES_IN_X * 2);
				float perlinNoiseY = (float)y * frequency / (float)(HALF_TOTAL_BOXES_IN_Y * 2);

				val += GenerateNoise_Perlin(perlinNoiseX, perlinNoiseY) * amplitude;
				totalAmplitude += amplitude;

				frequency *= 2.f;
				amplitude *= 0.5f;
			}

			if (totalAmplitude > 0.f)
			{
				val /= totalAmplitude;
			}

			val = GetClamped(val, -1.f, 1.f);

			float normalizedNoise = (val + 1.f) * 0.5f;
			float colorValue = GetClamped(normalizedNoise * 255.f, 0.f, 255.f);
			unsigned char grayScaleColor = (unsigned char)colorValue;

			Rgba8 color = Rgba8(grayScaleColor, grayScaleColor, grayScaleColor, 255);


			Vec2 currentCoords = Vec2((float)x, (float)y);
			float topRightZ = GetZValueForNode(currentCoords);
			float topLeftZ = GetZValueForNode(Vec2(currentCoords.x - 1.f, currentCoords.y));
			float bottomRightZ = GetZValueForNode(Vec2(currentCoords.x, currentCoords.y - 1.f));
			float bottomLeftZ = GetZValueForNode(Vec2(currentCoords.x - 1.f, currentCoords.y - 1.f));
			float averageZ = (topRightZ + topLeftZ + bottomRightZ + bottomLeftZ) * 0.25f;
			int	  averageZ_int = (int)ceil(averageZ);

			for (int z = 1; z < (int)averageZ_int; z++)
			{
				Vec3 lowerBounds = Vec3(currentCoords.x - 1.f, currentCoords.y - 1.f, float(z - 1));
				Vec3 upperBounds = Vec3(currentCoords.x, currentCoords.y, (float)z);
				AddVertsForAABB3D(m_blockVerts, AABB3(lowerBounds, upperBounds), color, m_spriteSheet->GetUVsForSprite(6));
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
float GameNoise3D::GenerateNoise_Perlin(float x, float y)
{
	int x0 = (int)floorf(x);
	int y0 = (int)floorf(y);
	int x1 = x0 + 1;
	int y1 = y0 + 1;

	float localX = x - (float)x0;
	float localY = y - (float)y0;

	float fadeX = SmoothStep5(localX);
	float fadeY = SmoothStep5(localY);

	float bottomLeftDotProduct	= GetDotProductGridGradient(x0, y0, x, y);
	float bottomRightDotProduct	= GetDotProductGridGradient(x1, y0, x, y);
	float topLeftDotProduct		= GetDotProductGridGradient(x0, y1, x, y);
	float topRightDotProduct	= GetDotProductGridGradient(x1, y1, x, y);

	float bottomBlend = Interpolate(bottomLeftDotProduct, bottomRightDotProduct, fadeX);
	float topBlend = Interpolate(topLeftDotProduct, topRightDotProduct, fadeX);

	float perlinNoise = Interpolate(bottomBlend, topBlend, fadeY);
	return perlinNoise;
}

//-----------------------------------------------------------------------------------------------
float GameNoise3D::GetDotProductGridGradient(int ix, int iy, float fx, float fy)
{
	Vec2 gradient = GetRandomGradientVector(ix, iy);
	float distanceX = fx - (float)ix;
	float distanceY = fy - (float)iy;
	Vec2 distanceVector = Vec2(distanceX, distanceY);
	return DotProduct2D(gradient, distanceVector);
}

//-----------------------------------------------------------------------------------------------
Vec2 GameNoise3D::GetRandomGradientVector(int ix, int iy)
{
	const unsigned w = 8u * sizeof(unsigned);
	const unsigned s = w / 2u;

	unsigned a = static_cast<unsigned>(ix);
	unsigned b = static_cast<unsigned>(iy);

	a *= 3274157443u;

	b ^= (a << s) | (a >> (w - s));
	b *= 1911520717u;

	a ^= (b << s) | (b >> (w - s));
	a *= 2048419325u;

	float randomDegrees = static_cast<float>(a) * (360.f / static_cast<float>(UINT_MAX));

	Vec2 randomGradientVector;
	randomGradientVector.x = CosDegrees(randomDegrees);
	randomGradientVector.y = SinDegrees(randomDegrees);
	return randomGradientVector;
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::Update(float deltaSeconds)
{
	m_player->Update(deltaSeconds);
	if (m_canOpenImGUI)	Update_ImGUI();
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F1))
	{
		m_canOpenImGUI = !m_canOpenImGUI;
		if (m_canOpenImGUI)
		{
			g_engine->m_input->SetCursorMode(CursorMode::POINTER);
		}
		else
		{
			g_engine->m_input->SetCursorMode(CursorMode::FPS);
		}
	}
	Update_DebugKeyboard();
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::Update_DebugKeyboard()
{
	if (g_engine->m_input->WasKeyJustPressed('G'))
	{
		m_canRenderGrid = !m_canRenderGrid;
	}
	if (g_engine->m_input->WasKeyJustPressed('B'))
	{
		m_canRenderBlocks = !m_canRenderBlocks;
	}
	if (g_engine->m_input->WasKeyJustPressed('N'))
	{
		m_canRenderNodes = !m_canRenderNodes;
	}
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::Update_ImGUI()
{
	ImGui::Begin("Debug Properties");
	ImGui::Checkbox("Toggle Grid", &m_canRenderGrid);
	ImGui::Checkbox("Toggle Nodes", &m_canRenderNodes);
	ImGui::Checkbox("Toggle Blocks", &m_canRenderBlocks);
	ImGui::End();
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::Render() const
{
	if (!m_player)	return;

	g_engine->m_renderer->BeginCamera(m_player->GetCamera());
	if (m_canRenderGrid)	RenderGrid();
	if (m_canRenderNodes)	RenderNodes();
	if (m_canRenderBlocks)	RenderBlocks();
	g_engine->m_renderer->EndCamera(m_player->GetCamera());

	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);

}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game Perlin Noise 3D", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::RenderNodes() const
{
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->BindShader(nullptr);

	g_engine->m_renderer->DrawVertexArray((int)m_nodeVerts.size(), m_nodeVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::RenderGrid() const
{
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)m_gridVerts.size(), m_gridVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameNoise3D::RenderBlocks() const
{
	g_engine->m_renderer->BindTexture(&m_spriteSheet->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)m_blockVerts.size(), m_blockVerts.data());
}

//-----------------------------------------------------------------------------------------------
float GameNoise3D::GetZValueForNode(Vec2 const& value) const
{
	if (m_nodeCenters.empty())	return FLT_MIN;

	float epsilon = 0.0001f;
	for (int nodeCenterIndex = 0; nodeCenterIndex < (int)m_nodeCenters.size(); nodeCenterIndex++)
	{
		Vec3 nodeCenter = m_nodeCenters[nodeCenterIndex];
		if (AbsValue(value.x - nodeCenter.x) < epsilon && AbsValue(value.y - nodeCenter.y) < epsilon)
		{
			return nodeCenter.z;
		}
	}

	return FLT_MIN;
}