#pragma once

#include "Game/Game.hpp"

constexpr float DEFAULT_MOVE_SPEED		=  2.f;
constexpr float SPEED_FACTOR			=  10.f;
constexpr float MIN_PITCH_DEGREES		= -89.9f;
constexpr float MAX_PITCH_DEGREES		=  89.9f;
constexpr float MOUSE_DEGREES_PER_DELTA =  0.125f;


class Player
{
public:
	Player(Game* owner);
	Player() = default;
	~Player();

	void Update(float deltaSeconds);
	void Update_HotbarSystem();
	void Update_PlayerMovement(float deltaSeconds);
	void Update_PlayerRotation(float deltaSeconds);
	void SetCameraView();

	void Render() const;

	Camera const& GetCamera() const;
	Camera& GetCamera();

private:
	bool IsSpeedActivated() const;

public:
	Game* m_owner;

	Camera m_camera;
	Vec3 m_position;
	EulerAngles m_orientation;
	
	float m_fov = 60.f;
	float m_zNear = 0.1f;
	float m_zFar = 100.f;
};