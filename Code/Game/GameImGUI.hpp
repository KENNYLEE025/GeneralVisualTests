#pragma once

#include "Game/Game.hpp"

#include "ThirdParty/ImGui/imgui.h"

struct ImGuiLayoutContext
{
	Vec2 m_uiMins;
	Vec2 m_uiDimensions;

	ImVec2 m_viewportPosition;
	ImVec2 m_viewportDimensions;
};

class GameImGUI : public Game
{
public:
	GameImGUI();
	~GameImGUI();

	void Update(float deltaSeconds) override;
	void Render() const override;
	void RenderUI() const override;

private:
	void ToggleImGUI();
	
	// ImGUI Updates
	void Update_ImGUI(float deltaSeconds);
	void Update_ImGUI_LocationTest(float deltaSeconds);
	void Update_ImGUI_MainMenuBar();
	void Update_ImGUI_File();
	void Update_ImGUI_Edit();
	void Update_ImGUI_Tools();
	void Update_ImGUI_Help();

	void				ImGui_SetNextWindowBounds(Vec2 const& uiPosition, Vec2 const& uiSize, ImGuiLayoutContext const& layout);
	ImGuiLayoutContext	GetImGuiLayoutContext(Camera const& screenCamera);
	ImVec2				ConvertUIPositionToImGui(Vec2 const& uiPosition, ImGuiLayoutContext const& context);
	ImVec2				ConvertUISizeToImGui(Vec2 const& uiSize, ImGuiLayoutContext const& context);

public:
	ImGuiLayoutContext m_context;

private:
	bool m_canToggleImGUI = false;
};