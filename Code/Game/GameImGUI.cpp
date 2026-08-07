#include "Game/GameImGUI.hpp"

#include "Game/App.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/SimpleTriangleFont.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <filesystem>

//-----------------------------------------------------------------------------------------------
GameImGUI::GameImGUI()
{
	g_engine->m_input->SetCursorMode(CursorMode::POINTER);
	StartupFonts();
	AddMessageToLog("This is the beginning of ImGUI Log");
}

//-----------------------------------------------------------------------------------------------
GameImGUI::~GameImGUI()
{
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::StartupFonts()
{
	float defaultFontSize = 20.f;
	ImGuiIO& io = ImGui::GetIO();
	m_regularFont = io.Fonts->AddFontFromFileTTF("Data/Fonts/Roboto 400.ttf", defaultFontSize);
	m_boldFont = io.Fonts->AddFontFromFileTTF("Data/Fonts/Roboto Bold 700.ttf", defaultFontSize);
	m_headingFont = io.Fonts->AddFontFromFileTTF("Data/Fonts/Roboto Bold 700.ttf", defaultFontSize);
	if (m_regularFont)	io.FontDefault = m_regularFont;

}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update(float deltaSeconds)
{
	if (m_canToggleImGUI)
	{
		Update_ImGUI(deltaSeconds);
	}
	g_app->m_isImGuiEnabled = m_canToggleImGUI ? true : false;
	ToggleImGUI();
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI(float deltaSeconds)
{
	UNUSED(deltaSeconds);
	g_app->m_isImGuiEnabled = true;

	ImGuiStyle& style = ImGui::GetStyle();

	// ImGuiCol_WindowBg          // Large dark purple dialog background
	// ImGuiCol_TitleBg           // "Choose Schematic" title bar
	// ImGuiCol_TitleBgActive
	// ImGuiCol_FrameBg           // BLUE Search/File Name input bars
	// ImGuiCol_FrameBgHovered
	// ImGuiCol_FrameBgActive
	// ImGuiCol_Header            // Selected file/folder row
	// ImGuiCol_HeaderHovered
	// ImGuiCol_HeaderActive
	// ImGuiCol_Button            // Cancel, R, E, C:\, etc.
	// ImGuiCol_ButtonHovered
	// ImGuiCol_ButtonActive
	
	style.Colors[ImGuiCol_WindowBg]			= ConvertRgba8ToVec4(Rgba8(25, 25, 50, 255));
	style.Colors[ImGuiCol_TitleBg]			= ConvertRgba8ToVec4(Rgba8(37, 37, 75, 255));
	style.Colors[ImGuiCol_TitleBgActive]	= ConvertRgba8ToVec4(Rgba8(50, 50, 100, 255));
	style.Colors[ImGuiCol_FrameBg]			= ConvertRgba8ToVec4(Rgba8(50, 50, 100, 255));
	style.Colors[ImGuiCol_FrameBgHovered]	= ConvertRgba8ToVec4(Rgba8(100, 100, 100, 255));
	style.Colors[ImGuiCol_FrameBgActive]	= ConvertRgba8ToVec4(Rgba8(75, 75, 75, 255));
	style.Colors[ImGuiCol_Header]			= ConvertRgba8ToVec4(Rgba8(50, 50, 100, 255));
	style.Colors[ImGuiCol_HeaderHovered]	= ConvertRgba8ToVec4(Rgba8(100, 100, 100, 255));
	style.Colors[ImGuiCol_HeaderActive]		= ConvertRgba8ToVec4(Rgba8(75, 75, 75, 255));
	style.Colors[ImGuiCol_Button]			= ConvertRgba8ToVec4(Rgba8(50, 50, 75, 255));
	style.Colors[ImGuiCol_ButtonHovered]	= ConvertRgba8ToVec4(Rgba8(100, 100, 150, 255));
	style.Colors[ImGuiCol_ButtonActive]		= ConvertRgba8ToVec4(Rgba8(75, 75, 130, 255));

	Update_ImGUI_LocationTest(deltaSeconds);
	Update_ImGUI_MainMenuBar();
	Update_ImGUI_Hotbar();
	if (m_canShowLogGUI)	Update_ImGUI_Log();

	// Shows up if user selects option to open up a window
	ImGui_ImportSchematicWindow();	// Shows up if File -> Import Schematic Window is activated; TODO: Be more consistent with boolean checks for this type of architecture
	ImGui_SaveSchematicWindow();

}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_LocationTest(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	ImGuiLayoutContext layout	= GetImGuiLayoutContext(*m_screenCamera);
	Vec2 screenCameraDimensions = m_screenCamera->GetOrthoTopRight();
	Vec2 windowPosition			= Vec2(0.f, m_screenCamera->GetOrthoTopRight().y);
	Vec2 windowSize				= Vec2(screenCameraDimensions.x * 0.2f, screenCameraDimensions.y * 0.35f);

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

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_MainMenuBar()
{
	if (!ImGui::BeginMainMenuBar())	return;
	
	Update_ImGUI_File();
	Update_ImGUI_Edit();
	Update_ImGUI_Tools();
	Update_ImGUI_Window();
	Update_ImGUI_Help();

	ImGui::EndMainMenuBar();
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_File()
{
	//ImGui::PushFont(m_boldFont);
	if (ImGui::BeginMenu("File"))
	{
		if (ImGui::MenuItem("Import Schematic"))
		{
			AddMessageToLog("Import Schematic");

			// TODO: Change File Extensions
			ImGuiFileDialog::Instance()->OpenDialog("ImportSchematicDialogKey", "Choose Schematic", ".md,.schematic,.txt,.xml");
		}

		if (ImGui::MenuItem("Save Selection"))
		{
			AddWarningToLog("Save Selection - Must use Save Selection As first");
		}

		if (ImGui::MenuItem("Save Selection As"))
		{
			AddMessageToLog("Save Selection As");

			ImGuiFileDialog::Instance()->OpenDialog("SaveSelectionAsDialogKey", "Save Selection As", ".schematic");
		}

		ImGui::Separator();

		if (ImGui::MenuItem("Save Logs"))
		{
			AddMessageToLog("Saving Logs");
			ImGui_SaveLogs();
		}

		if (ImGui::MenuItem("Save and Clear Logs"))
		{
			AddMessageToLog("Saving and Clearing Logs");
			ImGui_SaveLogs();
			ImGui_ClearLogs();
		}

		if (ImGui::MenuItem("Clear Logs"))
		{
			AddMessageToLog("Clearing Logs");
			ImGui_ClearLogs();
		}
		
		ImGui::Separator();

		if (ImGui::MenuItem("Close GUI"))
		{
			AddMessageToLog("Closed GUI");
			m_canToggleImGUI = false;
		}

		if (ImGui::MenuItem("Close Program"))
		{
			//TODO: Add Confirm Quit
			g_app->SetIsQuitting();
		}
		ImGui::EndMenu();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_Edit()
{
	if (ImGui::BeginMenu("Edit"))
	{
		ImGui::MenuItem("Undo");
		ImGui::MenuItem("Redo");
		ImGui::Separator();
		ImGui::MenuItem("Copy");
		ImGui::MenuItem("Paste");
		ImGui::Separator();
		ImGui::MenuItem("Rotate");
		ImGui::MenuItem("Flip");
		ImGui::MenuItem("Scale");
		ImGui::MenuItem("Move");
		ImGui::EndMenu();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_Tools()
{
	if (ImGui::BeginMenu("Tools"))
	{
		ImGui::MenuItem("Region Editor");
		ImGui::MenuItem("Clipboard Viewer");
		ImGui::EndMenu();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_Window()
{
	if (ImGui::BeginMenu("Window"))
	{
		ImGui::MenuItem("Edit History");
		
		if (ImGui::MenuItem("Log Info"))
		{
			m_canShowLogGUI = !m_canShowLogGUI;
		}
		
		ImGui::EndMenu();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_Help()
{
	if (ImGui::BeginMenu("Help"))
	{
		ImGui::MenuItem("About");
		ImGui::MenuItem("How to Use");
		ImGui::EndMenu();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_Hotbar()
{
	ImGuiLayoutContext layout = GetImGuiLayoutContext(*m_screenCamera);

	Vec2 cameraMins = m_screenCamera->GetOrthoBottomLeft();
	Vec2 cameraMaxs = m_screenCamera->GetOrthoTopRight();
	Vec2 cameraDimensions = cameraMaxs - cameraMins;

	int const slotCount = 9;
	float const buttonSize = 50.f;
	float const spacing = 5.f;
	float const horizontalPadding = 10.f;
	float const verticalPadding = 8.f;
	float const hotbarHeight = buttonSize + verticalPadding * 2.f;
	float const totalSlotWidth = slotCount * buttonSize + (slotCount - 1) * spacing;

	ImVec2 hotbarPixelSize = ImVec2(totalSlotWidth + horizontalPadding * 2.f, hotbarHeight);
	
	float hotbarPositionX = layout.m_viewportPosition.x + (layout.m_viewportDimensions.x - hotbarPixelSize.x) * 0.5f;
	float hotbarPositionY = layout.m_viewportPosition.y + layout.m_viewportDimensions.y - hotbarPixelSize.y - 10.f;
	ImVec2 hotbarPixelPosition = ImVec2(hotbarPositionX, hotbarPositionY);

	ImGui::SetNextWindowPos(hotbarPixelPosition, ImGuiCond_Always);
	ImGui::SetNextWindowSize(hotbarPixelSize, ImGuiCond_Always);

	ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing |
		ImGuiWindowFlags_NoNav |
		ImGuiWindowFlags_NoBringToFrontOnFocus;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(horizontalPadding, verticalPadding));
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(spacing, 0.f));

	if (ImGui::Begin("Hotbar", nullptr, flags))
	{
		for (int slotIndex = 0; slotIndex < slotCount; ++slotIndex)
		{
			if (slotIndex > 0)
			{
				ImGui::SameLine();
			}

			ImGui::PushID(slotIndex);

			const char* buttonLabel = Stringf("%i", slotIndex + 1).c_str();
			if (ImGui::Button(buttonLabel, ImVec2(buttonSize, buttonSize)))
			{
				// Select hotbar slot here.
			}

			ImGui::PopID();
		}
	}

	ImGui::End();
	ImGui::PopStyleVar(4);
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Update_ImGUI_Log()
{
	ImGuiLayoutContext layout = GetImGuiLayoutContext(*m_screenCamera);
	Vec2 screenCameraDimensions = m_screenCamera->GetOrthoTopRight();
	Vec2 windowPosition = Vec2(m_screenCamera->GetOrthoTopRight().x * 0.75f, m_screenCamera->GetOrthoTopRight().y);
	Vec2 windowSize = Vec2(screenCameraDimensions.x * 0.25f, screenCameraDimensions.y * 0.35f);

	ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
	ImGui_SetNextWindowBounds(windowPosition, windowSize, layout);
	
	ImGui::Begin("Log", nullptr, flags);
	ImGuiStyle& style = ImGui::GetStyle();

	for (int i = 0; i < (int)m_logContext.size(); i++)
	{
		std::string text = m_logContext[i].m_text;
		switch (m_logContext[i].m_textTag)
		{
			case TEXT_MESSAGE:	style.Colors[ImGuiCol_Text] = ConvertRgba8ToVec4(Rgba8::GRAY);		break;
			case TEXT_WARNING:	style.Colors[ImGuiCol_Text] = ConvertRgba8ToVec4(Rgba8::YELLOW);	break;
			case TEXT_ERROR:	style.Colors[ImGuiCol_Text] = ConvertRgba8ToVec4(Rgba8::RED);		break;
			default:			style.Colors[ImGuiCol_Text] = ConvertRgba8ToVec4(Rgba8::WHITE);		break;
		}
		ImGui::TextWrapped(text.c_str());
	}
	style.Colors[ImGuiCol_Text] = ConvertRgba8ToVec4(Rgba8::WHITE);
	ImGui::End();
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_screenCamera);
	RenderUI();
	g_engine->m_renderer->EndCamera(*m_screenCamera);
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::RenderUI() const
{
	std::vector<Vertex> uiTextVerts;
	float const fontSize = 20.f;

	AddVertsForTextTriangles2D(uiTextVerts, "GameMode: Game ImGui", Vec2(20.f, 770.f), fontSize, Rgba8::CYAN);
	AddVertsForTextTriangles2D(uiTextVerts, "F6/F7 for Prev/Next: Switch GameMode", Vec2(20.f, 740.f), fontSize, Rgba8(0, 255, 0, 127));

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)uiTextVerts.size(), uiTextVerts.data());
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ToggleImGUI()
{
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_F1))
	{
		m_canToggleImGUI = !m_canToggleImGUI;
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC) && g_app->m_isImGuiEnabled)
	{
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		m_canToggleImGUI = false;
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_SetNextWindowBounds(Vec2 const& uiPosition, Vec2 const& uiSize, ImGuiLayoutContext const& layout)
{
	ImGui::SetNextWindowPos(ConvertUIPositionToImGui(uiPosition, layout), ImGuiCond_Always);
	ImGui::SetNextWindowSize(ConvertUISizeToImGui(uiSize, layout), ImGuiCond_Always);
}

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
ImVec2 GameImGUI::ConvertUIPositionToImGui(Vec2 const& uiPosition, ImGuiLayoutContext const& context)
{
	float xMinsIn = context.m_uiMins.x;
	float xMaxsIn = context.m_uiMins.x + context.m_uiDimensions.x;
	float xMinsOut = context.m_viewportPosition.x;
	float xMaxsOut = context.m_viewportPosition.x + context.m_viewportDimensions.x;

	float yMinsIn = context.m_uiMins.y;
	float yMaxsIn = context.m_uiMins.y + context.m_uiDimensions.y;
	float yMinsOut = context.m_viewportPosition.y;
	float yMaxsOut = context.m_viewportPosition.y + context.m_viewportDimensions.y;

	float x = RangeMapClamped(uiPosition.x, xMinsIn, xMaxsIn, xMinsOut, xMaxsOut);
	float y = RangeMapClamped(uiPosition.y, yMinsIn, yMaxsIn, yMaxsOut, yMinsOut);

	return ImVec2(x, y);
}

//-----------------------------------------------------------------------------------------------
ImVec2 GameImGUI::ConvertUISizeToImGui(Vec2 const& uiSize, ImGuiLayoutContext const& context)
{
	float x = (uiSize.x / context.m_uiDimensions.x) * context.m_viewportDimensions.x;
	float y = (uiSize.y / context.m_uiDimensions.y) * context.m_viewportDimensions.y;
	return ImVec2(x, y);
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_SetNextFileDialogBounds(Vec2 const& uiPosition, Vec2 const& uiSize)
{
	ImGuiLayoutContext layout = GetImGuiLayoutContext(*m_screenCamera);

	ImVec2 position = ConvertUIPositionToImGui(uiPosition, layout);
	ImVec2 size = ConvertUISizeToImGui(uiSize, layout);

	ImGui::SetNextWindowPos(position, ImGuiCond_Appearing);
	ImGui::SetNextWindowSize(size, ImGuiCond_Appearing);
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::AddMessageToLog(std::string messageText)
{
	LogContext context;
	context.m_text = GetDateTimeAsString() + IM_GUI_MESSAGE + messageText;
	context.m_textTag = TEXT_MESSAGE;
	m_logContext.push_back(context);
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::AddWarningToLog(std::string warningText)
{
	LogContext context;
	context.m_text = GetDateTimeAsString() + IM_GUI_WARNING + warningText;
	context.m_textTag = TEXT_WARNING;
	m_logContext.push_back(context);
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::AddErrorToLog(std::string errorText)
{
	LogContext context;
	context.m_text = GetDateTimeAsString() + IM_GUI_ERROR + errorText;
	context.m_textTag = TEXT_ERROR;
	m_logContext.push_back(context);
}

//-----------------------------------------------------------------------------------------------
std::string GameImGUI::GetDateTimeAsString() const
{
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	std::time_t currentTimeT = std::chrono::system_clock::to_time_t(currentTime);

	std::tm localTime = {};
	localtime_s(&localTime, &currentTimeT);

	std::ostringstream formattedTime;
	formattedTime << std::put_time(&localTime, "[ %Y-%m-%d | %H:%M:%S ]");

	return formattedTime.str();
}

//-----------------------------------------------------------------------------------------------
std::string GameImGUI::GetDateAsString() const
{
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	std::time_t currentTimeT = std::chrono::system_clock::to_time_t(currentTime);

	std::tm localTime = {};
	localtime_s(&localTime, &currentTimeT);

	std::ostringstream formattedDate;
	formattedDate << std::put_time(&localTime, "%Y-%m-%d");

	return formattedDate.str();
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_ImportSchematicWindow()
{
	static const std::string dialogKey = "ImportSchematicDialogKey";

	ImGuiLayoutContext layout = GetImGuiLayoutContext(*m_screenCamera);

	Vec2 cameraSize			= layout.m_uiDimensions;
	Vec2 dialogPosition		= Vec2(cameraSize.x * 0.25f, cameraSize.y * 0.75f);
	Vec2 dialogSize			= Vec2(cameraSize.x * 0.5f, cameraSize.y * 0.5f);

	ImGui_SetNextFileDialogBounds(dialogPosition, dialogSize);


	if (ImGuiFileDialog::Instance()->Display(dialogKey))
	{
		if (ImGuiFileDialog::Instance()->IsOk())
		{
			std::string filePath = ImGuiFileDialog::Instance()->GetFilePathName();
			AddMessageToLog("Importing: " + filePath);

			// TODO: Execute Import

		}

		ImGuiFileDialog::Instance()->Close();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_SaveSchematicWindow()
{
	static const std::string dialogKey = "SaveSelectionAsDialogKey";

	ImGuiLayoutContext layout = GetImGuiLayoutContext(*m_screenCamera);

	Vec2 cameraSize = layout.m_uiDimensions;
	Vec2 dialogPosition = Vec2(cameraSize.x * 0.25f, cameraSize.y * 0.75f);
	Vec2 dialogSize = Vec2(cameraSize.x * 0.5f, cameraSize.y * 0.5f);

	ImGui_SetNextFileDialogBounds(dialogPosition, dialogSize);


	if (ImGuiFileDialog::Instance()->Display(dialogKey))
	{
		if (ImGuiFileDialog::Instance()->IsOk())
		{
			std::string filePath = ImGuiFileDialog::Instance()->GetFilePathName();
			AddMessageToLog("Importing: " + filePath);

			// TODO: Execute Import

		}

		ImGuiFileDialog::Instance()->Close();
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_SaveSchematic()
{
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_SaveLogs()
{
	int logNumberOfToday = 0;
	bool hasFoundNewFileHeader = false;
	while (!hasFoundNewFileHeader)
	{
		std::string fileName = ("Data/Logs/" + GetDateAsString() + "_" + std::to_string(logNumberOfToday) + ".txt");
		if (std::filesystem::exists(fileName))
		{
			std::string rawMessage = "Output file name: " + fileName + " is taken";
			AddMessageToLog(rawMessage);
			logNumberOfToday++;
		}
		else
		{
			std::ofstream file(fileName.c_str(), std::ios::app);
			std::string rawMessage = "Output file name: " + fileName + " created";
			AddMessageToLog(rawMessage);
			hasFoundNewFileHeader = true;
			for (int messageIndex = 0; messageIndex < (int)m_logContext.size(); messageIndex++)
			{
				std::string lineMessage = m_logContext[messageIndex].m_text;
				file << lineMessage << "\n";
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
void GameImGUI::ImGui_ClearLogs() 
{
	m_logContext.clear();
}

//-----------------------------------------------------------------------------------------------
ImVec4 GameImGUI::ConvertRgba8ToVec4(Rgba8 color)
{
	ImVec4 result;
	result.x = RangeMapClamped((float)color.r, 0.f, 255.f, 0.f, 1.f);
	result.y = RangeMapClamped((float)color.g, 0.f, 255.f, 0.f, 1.f);
	result.z = RangeMapClamped((float)color.b, 0.f, 255.f, 0.f, 1.f);
	result.w = RangeMapClamped((float)color.a, 0.f, 255.f, 0.f, 1.f);
	return result;	
}