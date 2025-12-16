#include "Dragon.h"
#include "Elf.h"
#include "Druid.h"

using namespace std;

Dragon::Dragon(int x, int y, const string& name) : NPC(DragonType, x, y, name)
{
}

Dragon::Dragon(istream& stream) : NPC(DragonType, stream)
{
}

void Dragon::print()
{
	cout << *this;
}

void Dragon::save(ostream& stream)
{
	stream << DragonType << endl;
	NPC::save(stream);
}

bool Dragon::accept(shared_ptr<BattleVisitor> visitor)
{
	//получение указателя на текущий щбъект и преобразование его кастом к типу дракон 
	return visitor->visit(static_pointer_cast<Dragon>(shared_from_this()));
}

bool Dragon::fight(shared_ptr<Dragon> other)
{
	fight_notify(other, false);
	return false;
}

bool Dragon::fight(shared_ptr<Elf> other)
{
	fight_notify(other, true);
	return true;
}

bool Dragon::fight(shared_ptr<Druid> other)
{
	fight_notify(other, false);
	return false;
}

std::ostream& operator << (ostream& stream, Dragon& dragon)
{
	stream << "Dragon: " << *static_cast<NPC*>(&dragon) << endl;
	return stream;
}