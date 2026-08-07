#pragma once

#include "Game/Player.hpp"

#include <string>
#include <vector>

struct HotbarInfo
{
	HotbarInfo();
	HotbarInfo(std::string name);

	std::string m_name;
};

class HotbarSystem : public Player
{
public:
	HotbarSystem();
	HotbarSystem(Player* owner);
	~HotbarSystem();

	void Update(float deltaSeconds);
	void Render() const;

	void		AddInfoToSlot(int slotNumber, HotbarInfo* info);
	void		RemoveInfoFromSlot(int slotNumber);
	HotbarInfo* GetHotbarInfoFromSlot(int slotNumber) const;

private:
	bool		IsSlotNumberInRange(int slotNumber) const;
	bool		HasInfoInSlot(int slotNumber) const;

public:
	Player* m_owner = nullptr;

private:
	HotbarInfo* m_hotbar[9];
};