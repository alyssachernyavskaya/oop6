#include "Dragon.h"
#include "Elf.h"
#include "Druid.h"

using namespace std;

Druid::Druid(int x, int y, const string& name) : NPC(DruidType, x, y, name)
{
}

Druid::Druid(istream& stream) : NPC(DruidType, stream)
{
}

void Druid::print()
{
	cout << *this;
}

void Druid::save(ostream& stream)
{
	stream << DruidType << endl;
	NPC::save(stream);
}

bool Druid::accept(shared_ptr<BattleVisitor> visitor)
{
	return visitor->visit(static_pointer_cast<Druid>(shared_from_this()));
}

bool Druid::fight(shared_ptr<Dragon> other)
{
	fight_notify(other, true);
	return true;
}

bool Druid::fight(shared_ptr<Elf> other)
{
	fight_notify(other, false);
	return false;
}

bool Druid::fight(shared_ptr<Druid> other)
{
	fight_notify(other, false);
	return false;
}

std::ostream& operator << (ostream& stream, Druid& druid)
{
	stream << "Druid: " << *static_cast<NPC*>(&druid) << endl;
	return stream;
}