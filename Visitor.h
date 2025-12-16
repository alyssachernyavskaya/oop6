#pragma once
#include <vector>
#include <memory>
#include "NPC.h"

class NPCVisitor //обрабатывает битву, т.е. игроков для битвы
{
public:
	virtual ~NPCVisitor() = default;

	virtual bool visit(std::shared_ptr<Dragon> dragon) = 0;

	virtual bool visit(std::shared_ptr<Elf> elf) = 0;

	virtual bool visit(std::shared_ptr<Druid> druid) = 0;
};


class BattleVisitor : public NPCVisitor
{
private:
	std::shared_ptr<class NPC> agressor;

public:
	BattleVisitor(std::shared_ptr<class NPC> agressor);

	bool visit(std::shared_ptr<Dragon> dragon) override;

	bool visit(std::shared_ptr<Elf> dragon) override;

	bool visit(std::shared_ptr<Druid> dragon) override;
};

