#ifndef NPC_H
#define NPC_H

#include <string>
#include <memory>
#include <vector>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <set>

using namespace std;

class Dragon;
class Elf;
class Druid;
class BattleVisitor;
class IBattleObserver;

using set_t = set<shared_ptr<class NPC>>; //псевдоним - множество указателей на нпс 

enum NpcType
{
	Unknown = 0,
	ElfType = 1,
	DragonType = 2,
	DruidType = 3
};

//класс для наблюдения за битвами и их результаты
class IBattleObserver
{
public:
	virtual ~IBattleObserver() = default; //виртуальный деструктор для удаления игроков
	//виртуальная функция
	virtual void on_fight(
		const shared_ptr<class NPC> agressor,//умный указатель на агрессор
		const shared_ptr<class NPC> defender,
		bool success) = 0;
};

class NPC : public enable_shared_from_this<NPC> //получить указатель на самого себя
{
protected:
	NpcType type;
	string name;
	int x{ 0 };
	int y{ 0 };
	vector<shared_ptr<IBattleObserver>> observers;
public:
	NPC(NpcType _type, int _x, int _y, const string& _name);

	NPC(NpcType _type, std::istream& stream);//конструктор для загрузки из файла

	virtual ~NPC() = default;

	void subscribe(shared_ptr<IBattleObserver> observer);//метод для добавления наблюдателя
	//уведомление наблдателей о битве
	void fight_notify(const shared_ptr<NPC> defender, bool success);
	//виртуальная функция для принятия визитора
	virtual bool accept(shared_ptr<BattleVisitor> visitor) = 0;
	//убить другой тип
	virtual bool fight(shared_ptr<Dragon> other) = 0;
	virtual bool fight(shared_ptr<Elf> other) = 0;
	virtual bool fight(shared_ptr<Druid> other) = 0;
	//проверка, что противник рядом
	bool is_close(const shared_ptr<NPC>& other, size_t distance) const;

	NpcType getType() const//определить игрока, () значит что игрок не поменяется
	{
		return type;
	}

	const string getName() const//определить имя нпс
	{
		return name;
	}
	//определить координаты
	int getX() const
	{
		return x;
	}
	int getY() const
	{
		return y;
	}

	virtual void print() = 0;
	virtual void save(ostream& stream);
	//дружеская функция это чтобы функции моглиполучить доступ к приватным полям
	friend ostream& operator << (ostream& stream, NPC& npc);
};

#endif