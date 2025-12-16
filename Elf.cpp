#include "Dragon.h"
#include "Elf.h"
#include "Druid.h"

using namespace std;

Elf::Elf(int x, int y, const string& name) : NPC(ElfType, x, y, name)
{
}

Elf::Elf(istream& stream) : NPC(ElfType, stream)
{
}

void Elf::print()
{
	cout << *this;
}

void Elf::save(ostream& stream)
{
	stream << ElfType << endl;
	NPC::save(stream);
}

bool Elf::accept(shared_ptr<BattleVisitor> visitor)
{
	return visitor->visit(static_pointer_cast<Elf>(shared_from_this()));
}

bool Elf::fight(shared_ptr<Dragon> other)
{
	fight_notify(other, false);
	return false;
}

bool Elf::fight(shared_ptr<Elf> other)
{
	fight_notify(other, false);
	return false;
}

bool Elf::fight(shared_ptr<Druid> other)
{
	fight_notify(other, true);
	return true;
}

ostream& operator << (ostream& stream, Elf& elf)
{
	stream << "Elf: " << *static_cast<NPC*>(&elf) << endl;
	return stream;
}