#include "Game/GameImGUI.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

GameImGUI::GameImGUI()
{
	g_engine->m_input->SetCursorMode(CursorMode::POINTER);
}

GameImGUI::~GameImGUI()
{
}

void GameImGUI::Update(float deltaSeconds)
{
	if (m_canToggleImGUI)	Update_ImGUI(deltaSeconds);
	ToggleImGUI();
}

void GameImGUI::Update_ImGUI(float deltaSeconds)
{
	UNUSED(deltaSeconds);
	Update_ImGUI_LocationTest(deltaSeconds);
	Update_ImGUI_MainMenuBar();
}

void GameImGUI::Update_ImGUI_LocationTest(float deltaSeconds)
{
	ImGuiLayoutContext layout = GetImGuiLayoutContext(*m_screenCamera);
	Vec2 screenCameraDimensions = m_screenCamera->GetOrthoTopRight();
	Vec2 windowPosition(0.f, 0.f);
	Vec2 windowSize(screenCameraDimensions.x * 0.2f, screenCameraDimensions.y * 0.35f);

	ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
	ImGui_SetNextWindowBounds(windowPosition, windowSize, layout);

	ImGuiIO const& io = ImGui::GetIO();
	ImGuiViewport const* viewport = ImGui::GetMainViewport();
	ImGui::Begin("Test Window", nullptr, flags);
	ImGui::Text("Hello World");
	ImGui::Spacing();
	ImGui::Text("ImGui Display: %.1f, %.1f", io.DisplaySize.x, io.DisplaySize.y);
	ImGui::Text("Viewport Size: %.1f, %.1f", viewport->Size.x, viewport->Size.y);
	ImGui::Text("Viewport Work Size: %.1f, %.1f", viewport->WorkSize.x, viewport->WorkSize.y);
	ImGui::Text("Screen Camera Size: %.1f, %.1f", screenCameraDimensions.x, screenCameraDimensions.y);
	ImGui::End();
}

void GameImGUI::Update_ImGUI_MainMenuBar()
{
	if (!ImGui::BeginMainMenuBar())	return;
	
	Update_ImGUI_File();
	Update_ImGUI_Edit();
	Update_ImGUI_Tools();
	Update_ImGUI_Help();

	ImGui::EndMainMenuBar();
}

void GameImGUI::Update_ImGUI_File()
{
	if (ImGui::BeginMenu("File"))		ImGui::EndMenu();
}

void GameImGUI::Update_ImGUI_Edit()
{
	if (ImGui::BeginMenu("Edit"))		ImGui::EndMenu();
}

void GameImGUI::Update_ImGUI_Tools()
{
	if (ImGui::BeginMenu("Tools"))		ImGui::EndMenu();
}

void GameImGUI::Update_ImGUI_Help()
{
	if (ImGui::BeginMenu("Help"))		ImGui::EndMenu();
}

void GameImGUI::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

void GameImGUI::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game Im", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

void GameImGUI::ToggleImGUI()
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F1))
	{
		m_canToggleImGUI = !m_canToggleImGUI;
		
	}
}

void GameImGUI::ImGui_SetNextWindowBounds(Vec2 const& uiPosition, Vec2 const& uiSize, ImGuiLayoutContext const& layout)
{
	ImGui::SetNextWindowPos(ConvertUIPositionToImGui(uiPosition, layout), ImGuiCond_Always);
	ImGui::SetNextWindowSize(ConvertUISizeToImGui(uiSize, layout), ImGuiCond_Always);
}

ImGuiLayoutContext GameImGUI::GetImGuiLayoutContext(Camera const& screenCamera)
{
	// Get Dimensions of ImGUI Viewport
	ImGuiViewport const* viewport = ImGui::GetMainViewport();

	// Get Dimensions of Screen Camera
	Vec2 cameraMins = screenCamera.GetOrthoBottomLeft();
	Vec2 cameraMaxs = screenCamera.GetOrthoTopRight();

	// Set viewport context to store both screen camera and ImGui camera info
	ImGuiLayoutContext context;
	context.m_uiMins = cameraMins;
	context.m_uiDimensions = cameraMaxs - cameraMins;
	context.m_viewportPosition = viewport->WorkPos;
	context.m_viewportDimensions = viewport->WorkSize;

	return context;
}

ImVec2 GameImGUI::ConvertUIPositionToImGui(Vec2 const& uiPosition, ImGuiLayoutContext const& context)
{
	float xMins_In = context.m_uiMins.x;
	float xMaxs_In = context.m_uiMins.x + context.m_uiDimensions.x;
	float xMins_Out = context.m_viewportPosition.x;
	float xMaxs_Out = context.m_viewportPosition.x + context.m_viewportDimensions.x;
	
	float yMins_In = context.m_uiMins.y;
	float yMaxs_In = context.m_uiMins.y + context.m_uiDimensions.y;
	float yMins_Out = context.m_viewportPosition.y;
	float yMaxs_Out = context.m_viewportPosition.y + context.m_viewportDimensions.y;

	float x = RangeMapClamped(uiPosition.x, xMins_In, xMaxs_In, xMins_Out, xMaxs_Out);
	float y = RangeMapClamped(uiPosition.y, yMins_In, yMaxs_In, yMins_Out, yMaxs_Out);
	return ImVec2(x, y);
}

ImVec2 GameImGUI::ConvertUISizeToImGui(Vec2 const& uiSize, ImGuiLayoutContext const& context)
{
	float x = (uiSize.x / context.m_uiDimensions.x) * context.m_viewportDimensions.x;
	float y = (uiSize.y / context.m_uiDimensions.y) * context.m_viewportDimensions.y;
	return ImVec2(x, y);
}
