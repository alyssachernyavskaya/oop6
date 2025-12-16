#include "Factory.h"
#include "NPC.h"
#include "Dragon.h"
#include "Elf.h"
#include "Druid.h"
#include "Visitor.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <random>
#include <memory>

using namespace std;

static string NpcTypeToString(NpcType type)
{
	switch (type)
	{
	case ElfType:
		return "Elf";
	case DragonType:
		return "Dragon";
	case DruidType:
		return "Druid";
	default:
		return "Unknown";
	}
}

class TextObserver : public IBattleObserver //класс для вывода в консоль
{
private:
	TextObserver()
	{
	}

public:
	static shared_ptr<IBattleObserver> get() 
	{
		static TextObserver instance;//наблюдатель
		//второй параметр означает что нельзя удалять статического наблюдателя - лямбда выражение
		//[] - не берет переменные, потом указатель на то, что нельзя удалить, {}- значит ничего не трогать
		return shared_ptr<IBattleObserver>(&instance, [](IBattleObserver*) {});
	}
	//наблюдение за убийством
	void on_fight(
		const shared_ptr<class NPC> agressor,
		const shared_ptr<class NPC> defender,
		bool success) override
	{
		if (success)
		{
			cout << "!!! Murder !!!" << endl;
			cout << "Killer: ";
			agressor->print();
			cout << "Victim: ";
			defender->print();
		}
	}
};

class FileObserver : public IBattleObserver //класс для вывода в текст
{
private:
	ofstream _file;

	FileObserver()
	{
		_file.open("log.txt", ios::app); //открытие файла с режимом добавления
	}

public:
	static shared_ptr<IBattleObserver> get()
	{
		static FileObserver instance;
		return std::shared_ptr<IBattleObserver>(&instance, [](IBattleObserver*) {});
	}

	void on_fight(
		const shared_ptr<class NPC> agressor,
		const shared_ptr<class NPC> defender,
		bool success) override
	{
		if (success)
		{
			_file << "!!! Murder !!!" << endl;
			_file << "Killer: ";
			_file << NpcTypeToString(agressor->getType());
			_file << " \"" << agressor->getName() << "\" {x: "
				<< agressor->getX() << ", y: "
				<< agressor->getY() << "}" << endl;
			_file << "Victim: ";
			_file << NpcTypeToString(defender->getType());
			_file << " \"" << defender->getName() << "\" {x: "
				<< defender->getX() << ", y: "
				<< defender->getY() << "}" << endl;
		}
	}
};
 
//создание указателя на тип игрока
shared_ptr<NPC> factory(NpcType type, int x, int y, const string& name)
{
	shared_ptr<NPC> result; //указатель на тип игрока

	try
	{
		switch (type)
		{
		case DragonType:
			result = make_shared<Dragon>(x, y, name);
			break;
		case ElfType:
			result = make_shared<Elf>(x, y, name);
			break;
		case DruidType:
			result = make_shared<Druid>(x, y, name);
			break;
		default:
			cerr << "Unexpected type of NPC: " << type << endl;
		}
	}
	catch (const exception& ex)
	{
		cerr << "Error creating NPC: " << ex.what() << endl;
	}

	if (result)
	{
		result->subscribe(TextObserver::get()); //чтобы наблюдатель знал об этом нпс
		result->subscribe(FileObserver::get());
	}

	return result;
}

//создание нпс из потока
shared_ptr<NPC> factory(istream& stream)
{
	shared_ptr<NPC> result;
	int type = 0;
	if (stream >> type) //считывание типа нпс
	{
		try
		{
			switch (type)
			{
			case DragonType:
				result = make_shared<Dragon>(stream);
				break;
			case ElfType:
				result = make_shared<Elf>(stream);
				break;
			case DruidType:
				result = make_shared<Druid>(stream);
				break;
			default:
				cerr << "Unexpected type of NPC: " << type << endl;
			}
		}
		catch (const exception& ex)
		{
			cerr << "Error loading NPC: " << ex.what() << endl;
		}
	}

	if (result)
	{
		result->subscribe(TextObserver::get());
		result->subscribe(FileObserver::get());
	}

	return result;
}
//запись в файл игроков
void save(const set_t& array, const string& filename)
{
	ofstream stream(filename);
	stream << array.size() << endl;
	for (auto& el : array)
	{
		el->save(stream);
	}
	stream.flush(); //это значит записать все что есть в буфере
	stream.close();
}

//загрузка нпс из файла
set_t load(const string& filename)
{
	set_t result;
	ifstream stream(filename);

	if (stream.good() && stream.is_open())
	{
		int count;
		stream >> count;
		for (int i = 0; i < count; i++)
		{
			result.insert(factory(stream)); //создаем нпс по файлу
		}
		stream.close();
	}
	else
		cerr << "Error: " << errno << endl;

	return result;
}

//создание списка убитых
set_t fight(const set_t& array, size_t distance)
{
	set_t killed_list;

	for (const auto& agressor : array)
	{
		for (const auto& defender : array)
		{
			if (agressor != defender &&
				agressor->is_close(defender, distance) &&
				!killed_list.count(defender))
			{
				auto visitor = make_shared<BattleVisitor>(agressor);//создание визитора
				auto success = defender->accept(visitor);//визитор смотрит за защитником
				if (success)
					killed_list.insert(defender);//если защитника убили - в список
			}
		}
	}

	return killed_list;
}

//создание имени
string generate_name(NpcType npcType)
{
	static vector<string> dragonNames =
	{
		"Evil",
		"Cruel",
		"Fierce",
		"Dangerous"
	};
	static vector<string> elfNames =
	{
		"Light",
		"Dark",
		"Fearless",
		"Quiet"
	};
	static vector<string> druidNames =
	{
		"Wise",
		"Old",
		"Mighty",
		"Smart"
	};

	static random_device random_device; //генерация случ.числа
	static mt19937 gen(random_device());//случайное число из случ.числа
	//определение размера массива имен
	size_t sz = npcType == DragonType ? dragonNames.size()
		: npcType == ElfType ? elfNames.size()
		: druidNames.size();
	uniform_int_distribution<> dist(0, sz - 1); //распределение в массиве, чтобы в случайное место случ.имя
	//генерация имени
	return (npcType == DragonType ? dragonNames[dist(gen)]
		: npcType == ElfType ? elfNames[dist(gen)]
		: druidNames[dist(gen)]) +
		"_" + to_string(random_device() / 1000);
}