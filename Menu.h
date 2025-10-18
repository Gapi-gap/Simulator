#pragma once
#include<iostream>
#include<map>
#include<algorithm>
#include <cstdlib>

#include<windows.h>
enum class TYPE_TRANSPORT
{
	CAMEL = 1,
	CAMEL_FAST,
	CENTAUR,
	ALL_TERRAIN_BOOTS,
	AIRPLANE_CARPET,
	EANGLE,
	BROOM,
	INVALID
};

enum class TYPE_PLAY
{
	GROUND = 1,
	AIR,
	GENERAL,
	INVALID
};

struct Settings
{
	TYPE_PLAY type_play;
	double distance;
	int size_vehicles;
	TYPE_TRANSPORT* ptr;

};
class Menu
{
public:
	~Menu();
	std::string NameVehicles(TYPE_TRANSPORT);
	void Interface();
	Settings GetSettings();
private:
	TYPE_PLAY type_ = TYPE_PLAY::INVALID;
	double distance_ = 0;
	int count_transport_ = 0;
	TYPE_TRANSPORT* full_transport_ = nullptr;

	std::pair<std::string,bool> CorrectnessOfTransport(TYPE_TRANSPORT&,TYPE_TRANSPORT*);
	void StringInfoTypeTransport(std::string);
	TYPE_TRANSPORT TypeTransport(int);
};