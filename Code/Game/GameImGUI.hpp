#pragma once

#include "Game/Game.hpp"

#include "ThirdParty/ImGui/imgui.h"
#include "ThirdParty/ImGui/ImGuiFileDialog.h"

#include <vector>

//-----------------------------------------------------------------------------------------------
enum TextTag
{
	TEXT_MESSAGE,
	TEXT_WARNING,
	TEXT_ERROR
};

//-----------------------------------------------------------------------------------------------
struct ImGuiLayoutContext
{
	Vec2 m_uiMins;
	Vec2 m_uiDimensions;

	ImVec2 m_viewportPosition;
	ImVec2 m_viewportDimensions;
};

//-----------------------------------------------------------------------------------------------
struct LogContext
{
	std::string	m_text;
	TextTag m_textTag;
};

//-----------------------------------------------------------------------------------------------
class GameImGUI : public Game
{
public:
	GameImGUI();
	~GameImGUI();

	void					StartupFonts();

	void					Update(float deltaSeconds) override;
	void					Render() const override;

private:
	void					ToggleImGUI();
	
	// ImGUI Updates
	void					Update_ImGUI(float deltaSeconds);
	void					Update_ImGUI_LocationTest(float deltaSeconds);
	void					Update_ImGUI_MainMenuBar();
	void					Update_ImGUI_File();
	void					Update_ImGUI_Edit();
	void					Update_ImGUI_Tools();
	void					Update_ImGUI_Window();
	void					Update_ImGUI_Help();
	void					Update_ImGUI_Hotbar();
	void					Update_ImGUI_Log();

	void					RenderUI() const override;

	// ImGUI UI Layout Helper Functions
	ImGuiLayoutContext		GetImGuiLayoutContext(Camera const& screenCamera);
	ImVec2					ConvertUIPositionToImGui(Vec2 const& uiPosition, ImGuiLayoutContext const& context);
	ImVec2					ConvertUISizeToImGui(Vec2 const& uiSize, ImGuiLayoutContext const& context);
	void					ImGui_SetNextFileDialogBounds(Vec2 const& uiPosition, Vec2 const& uiSize);
	void					ImGui_SetNextWindowBounds(Vec2 const& uiPosition, Vec2 const& uiSize, ImGuiLayoutContext const& layout);
	
	// ImGui Helper Functions
	void					AddMessageToLog(std::string messageText);
	void					AddWarningToLog(std::string warningText);
	void					AddErrorToLog(std::string errorText);

	// Time Helper Functions
	std::string				GetDateTimeAsString() const;
	std::string				GetDateAsString() const;

	// On Event - ImGui	Selection
	void					ImGui_ImportSchematicWindow();
	void					ImGui_SaveSchematicWindow();
	void					ImGui_SaveSchematic();
	void					ImGui_SaveLogs();
	void					ImGui_ClearLogs();

	ImVec4					ConvertRgba8ToVec4(Rgba8 color);

public:
	ImGuiLayoutContext		m_context;

private:
	ImFont*					m_regularFont = nullptr;
	ImFont*					m_boldFont = nullptr;
	ImFont*					m_headingFont = nullptr;

	std::vector<LogContext> m_logContext;
	
	bool					m_canShowLogGUI = true;
	bool					m_canToggleImGUI = false;

private:
	std::string const		IM_GUI_MESSAGE = "[GameImGUI.ImGUI.Message]: ";
	std::string const		IM_GUI_WARNING = "[GameImGUI.ImGUI.Warning]: ";
	std::string const		IM_GUI_ERROR = "[GameImGUI.ImGUI.Error]: ";
};