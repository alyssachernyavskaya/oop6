#include "Visitor.h"
#include "Dragon.h"
#include "Elf.h"
#include "Druid.h"

BattleVisitor::BattleVisitor(std::shared_ptr<NPC> agressor) : agressor(agressor)
{
}

bool BattleVisitor::visit(std::shared_ptr<Dragon> dragon)
{
	return agressor->fight(dragon);
}

bool BattleVisitor::visit(std::shared_ptr<Elf> elf)
{
	return agressor->fight(elf);
}

bool BattleVisitor::visit(std::shared_ptr<Druid> druid)
{
	return agressor->fight(druid);
}
