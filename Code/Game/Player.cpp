#include "Game/Player.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/MathUtils.hpp"

#include "ThirdParty/ImGui/imgui.h"

//-------------------------------------------------------------------------
Player::Player(Game* owner)
	: m_owner(owner)
{
	m_position = Vec3::ZERO;
	m_orientation = EulerAngles();
	SetCameraView();
}

//-------------------------------------------------------------------------
Player::~Player()
{

}

//-------------------------------------------------------------------------
void Player::Update(float deltaSeconds)
{
	Update_HotbarSystem();
	Update_PlayerMovement(deltaSeconds);
	Update_PlayerRotation(deltaSeconds);
	SetCameraView();
}

void Player::Update_HotbarSystem()
{
	// Position hotbar at bottom of screen
	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x, viewport->Pos.y + viewport->Size.y - 60));
	ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, 60));

	ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
		ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBringToFrontOnFocus;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10, 5));

	ImGui::Begin("Hotbar", nullptr, flags);

	// Center the hotbar items horizontally
	float totalWidth = 0.0f;
	int slotCount = 8;
	float buttonSize = 50.0f;
	float spacing = 5.0f;
	totalWidth = slotCount * buttonSize + (slotCount - 1) * spacing;

	float startX = (viewport->Size.x - totalWidth) * 0.5f;
	ImGui::SetCursorPosX(startX);

	for (int i = 0; i < slotCount; ++i) {
		if (i > 0) ImGui::SameLine(0.0f, spacing);

		char label[32];
		snprintf(label, sizeof(label), "%d", i + 1);

		// Optional: draw keybind hint below button
		ImGui::SameLine();
		ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 40);
		ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "F%d", i + 1);
		ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 40);
	}

	ImGui::End();
	ImGui::PopStyleVar(3);
	
}

//-------------------------------------------------------------------------
void Player::Update_PlayerMovement(float deltaSeconds)
{
	float movementSpeed = IsSpeedActivated() ? SPEED_FACTOR : 1.f;
	
	float moveForward = 0.f;
	float moveRight = 0.f;
	float moveUp = 0.f;

	if (g_engine->m_input->IsKeyDown('W'))				moveForward += 1.f;
	if (g_engine->m_input->IsKeyDown('S'))				moveForward -= 1.f; 
	if (g_engine->m_input->IsKeyDown('D'))				moveRight	+= 1.f;
	if (g_engine->m_input->IsKeyDown('A'))				moveRight	-= 1.f;
	if (g_engine->m_input->IsKeyDown(KEYCODE_SPACE))	moveUp		+= 1.f;
	if (g_engine->m_input->IsKeyDown(VK_SHIFT))			moveUp		-= 1.f;

	float yawDegrees = m_orientation.m_yawDegrees;
	Vec3 forwardXY = Vec3(CosDegrees(yawDegrees), SinDegrees(yawDegrees), 0.f);
	Vec3 leftXY = Vec3(-SinDegrees(yawDegrees), CosDegrees(yawDegrees), 0.f);
	Vec3 rightXY = -leftXY;

	Vec3 velocity = (forwardXY * moveForward + rightXY * moveRight) * movementSpeed;
	velocity += Vec3(0.f, 0.f, 1.f) * moveUp * movementSpeed;

	m_position += velocity * deltaSeconds;

	if (IsSpeedActivated())
	{
		m_position = m_position;
	}
}

//-------------------------------------------------------------------------
void Player::Update_PlayerRotation(float deltaSeconds)
{
	UNUSED(deltaSeconds);

	Vec2 mouseDelta = g_engine->m_input->GetCursorClientDelta();
	m_orientation.m_yawDegrees		-= mouseDelta.x * MOUSE_DEGREES_PER_DELTA;
	m_orientation.m_pitchDegrees	+= mouseDelta.y * MOUSE_DEGREES_PER_DELTA;
	
	m_orientation.m_pitchDegrees	= GetClamped(m_orientation.m_pitchDegrees, MIN_PITCH_DEGREES, MAX_PITCH_DEGREES);

	while (m_orientation.m_yawDegrees >= 360.f)
	{
		m_orientation.m_yawDegrees -= 360.f;
	}
	while (m_orientation.m_yawDegrees <= -360.f)
	{
		m_orientation.m_yawDegrees += 360.f;
	}
}

//-------------------------------------------------------------------------
void Player::SetCameraView()
{
	m_fov = 60.f;
	m_zNear = 0.1f;
	m_zFar = 100.f;

	m_camera.SetCameraMode(eMode_Perspective);
	float clientX = (float)g_engine->m_window->GetClientDimensions().x;
	float clientY = (float)g_engine->m_window->GetClientDimensions().y;
	float clientAspect = clientX / clientY;
	m_camera.SetPerspectiveView(clientAspect, m_fov, m_zNear, m_zFar);

	// Matrix Values
	Vec3 i = Vec3(0.f, 0.f, 1.f);
	Vec3 j = Vec3(-1.f, 0.f, 0.f);
	Vec3 k = Vec3(0.f, 1.f, 0.f);
	Vec3 t = Vec3::ZERO;

	Mat44 cameraToRender;
	cameraToRender.SetIJKT3D(i, j, k, t);

	m_camera.SetCameraToRenderTransform(cameraToRender);
	m_camera.SetPositionAndOrientation(m_position, m_orientation);
}

//-------------------------------------------------------------------------
void Player::Render() const
{

}

//-------------------------------------------------------------------------
Camera const& Player::GetCamera() const
{
	return m_camera;
}

//-------------------------------------------------------------------------
Camera& Player::GetCamera()
{
	return m_camera;
}

//-------------------------------------------------------------------------
bool Player::IsSpeedActivated() const
{
	return g_engine->m_input->IsKeyDown(VK_CONTROL);
}