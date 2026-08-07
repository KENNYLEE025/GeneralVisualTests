#include "Game/HotbarSystem.hpp"

#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
HotbarSystem::HotbarSystem()
{
}

//-----------------------------------------------------------------------------------------------
HotbarSystem::HotbarSystem(Player* owner)
	: m_owner(owner)
{
}

//-----------------------------------------------------------------------------------------------
HotbarSystem::~HotbarSystem()
{
}

//-----------------------------------------------------------------------------------------------
void HotbarSystem::Update(float deltaSeconds)
{
	UNUSED(deltaSeconds);
}

//-----------------------------------------------------------------------------------------------
void HotbarSystem::Render() const
{

}

//-----------------------------------------------------------------------------------------------
void HotbarSystem::AddInfoToSlot(int slotNumber, HotbarInfo* info)
{
	if (!IsSlotNumberInRange(slotNumber))	return;
	if (HasInfoInSlot(slotNumber))
	{
		ERROR_RECOVERABLE(Stringf("Overriding slot number %i", slotNumber));
	}
	else
	{
		delete m_hotbar[slotNumber];
		m_hotbar[slotNumber] = nullptr;

		m_hotbar[slotNumber] = info;
	}
}

//-----------------------------------------------------------------------------------------------
void HotbarSystem::RemoveInfoFromSlot(int slotNumber)
{
	if (!IsSlotNumberInRange(slotNumber))	return;
}

//-----------------------------------------------------------------------------------------------
HotbarInfo* HotbarSystem::GetHotbarInfoFromSlot(int slotNumber) const
{
	if (IsSlotNumberInRange(slotNumber))		return nullptr;
	return m_hotbar[slotNumber];
}

//-----------------------------------------------------------------------------------------------
bool HotbarSystem::IsSlotNumberInRange(int slotNumber) const
{
	return slotNumber > 0 && slotNumber < 10;
}

//-----------------------------------------------------------------------------------------------
bool HotbarSystem::HasInfoInSlot(int slotNumber) const
{
	return m_hotbar[slotNumber] != nullptr;
}