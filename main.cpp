#include "Factory.h"
#include <iostream>
#include <random>

using namespace std;

//перегрузка оператора << для вывода
//чтобы через cout выводить объекты класса
//вывод всего массива
ostream& operator << (ostream& stream, const set_t& array)//2 эт ссылка на массив игроков
{
    for (auto& el : array)//автоматическое определение типа игрока (ссылка на элемент массива)
    {
        el->print();
    }
    return stream;
}

int main()
{
    const string RESOURCE_FILENAME = "npcs.txt";

    set_t array; //пустой набор нпс
    random_device random_device;//объект для генерации рандомных чисел
    mt19937 gen(random_device());//делаем число для рандома рандомным
    uniform_int_distribution<> coord_dist(0, 500); //равномерное распределение координат <> - сам определяет тип
    uniform_int_distribution<> type_dist(1, 3);//равномерное распределение типов игроков

    cout << "\nGenerating 100 NPCs..." << endl;
    for (size_t i = 0; i < 100; i++)
    {
        NpcType npcType = static_cast<NpcType>(type_dist(gen));//генерация случайного типа нпс
        //добавляет созданного в factory нпс в массив нпс
        array.insert(factory(
            npcType,
            coord_dist(gen),
            coord_dist(gen),
            generate_name(npcType)
        ));
    }

    save(array, RESOURCE_FILENAME);
    cout << "Saved to resource file [" << RESOURCE_FILENAME << "]" << endl;
    array = load(RESOURCE_FILENAME);
    cout << "Loaded from resource file " << array.size() << " NPCs" << endl;
    cout << "Current NPCs:" << endl;
    cout << array;
    cout << "!!!!!!!!!!!!!! BATTLE !!!!!!!!!!!!!!!!" << endl;
    //убивают сначала ближних противников, потом подальше и т.д.
    for (size_t distance = 20; (distance <= 100) && !array.empty(); distance += 20)
    {
        auto rip_list = fight(array, distance); //определение кого убили
        for (auto& el : rip_list)
        {
            array.erase(el); //удаление трупов
        }

        cout << "\nBattle stats:" << endl;
        cout << "Distance: " << distance << " metres" << endl;
        cout << "Killed: " << rip_list.size() << endl;
        cout << "Survived: " << array.size() << endl;
    }
    return 0;
}