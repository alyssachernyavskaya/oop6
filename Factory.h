#ifndef FACTORY_H
#define FACTORY_H

#include "NPC.h"
#include "Visitor.h"
#include <memory>
#include <random>

using namespace std;

shared_ptr<NPC> factory(NpcType type, int x, int y, const std::string& name);
shared_ptr<NPC> factory(istream& stream);

void save(const set_t& array, const string& filename);
set_t load(const string& filename);
set_t fight(const set_t& array, size_t distance);
string generate_name(NpcType npcType);

#endif