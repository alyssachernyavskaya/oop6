#include "NPC.h"
#include "Dragon.h"
#include "Elf.h"
#include "Druid.h"

using namespace std;

//содержит тип игрока, координаты, им€ игрока
//инициализирует конструктор
NPC::NPC(NpcType _type, int _x, int _y, const string& _name) :
	type(_type), x(_x), y(_y), name(_name)
{ 
	if (x < 0 || x > 500 || y < 0 || y > 500) 
		throw runtime_error("Coordinates must be between 0 and 500");
}
//конструктор, считывает данные с файла и инициализирует ими
NPC::NPC(NpcType _type, istream& stream) : type(_type)
{
	stream >> x;
	stream >> y;
	stream >> name;

	if (x < 0 || x > 500 || y < 0 || y > 500)
		throw runtime_error("Coordinates must be between 0 and 500");
}
 //добавление наблюдател€ в конец вектора наблюдателей
void NPC::subscribe(shared_ptr<IBattleObserver> observer)
{
	observers.push_back(observer);
}
//уведомление наблюдателей о сражении
//вызывает у наблюдател€ метод on_fight
void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win)
{
	for (auto& o : observers)
	{
		o->on_fight(shared_from_this(), defender, win);
	}
}

bool NPC::is_close(const shared_ptr<NPC>& other, rsize_t distance) const
{
	int dx = x - other->x;
	int dy = y - other->y;

	return (dx * dx + dy * dy) <= (distance * distance);
}

void NPC::save(ostream& stream)
{
	stream << x << endl;
	stream << y << endl;
	stream << name << endl;
}
//дружеска€ функци€ дл€ вывода нпс
ostream& operator << (ostream& stream, NPC& npc)
{
	stream << "{name: \"" << npc.name << "\", x: " << npc.x << ", y: " << npc.y << "}";
	return stream;
}