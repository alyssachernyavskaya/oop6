#pragma once
#include "NPC.h"
#include "Visitor.h"

using namespace std;

class Dragon : public NPC
{
public:
	Dragon(int x, int y, const string& name);
	Dragon(istream& stream);

	void print() override; //переопределение виртуальных методов
	void save(ostream& stream) override;
	bool accept(shared_ptr<BattleVisitor> visitor) override;
	bool fight(shared_ptr<Dragon> other) override;
	bool fight(shared_ptr<Elf> other) override;
	bool fight(shared_ptr<Druid> other) override;

	friend ostream& operator << (ostream& stream, Dragon& dragon);
};
