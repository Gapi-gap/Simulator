#include"Menu.h"
#include"Camel.h"
#include"CamelFast.h"
#include"Centaur.h"
#include"Boots.h"
#include"AirplaneCarret.h"
#include"Broom.h"
#include"Eangle.h"

/*
	Вопросы
	!)
	не знал как правильно обрабатывать исключения, поэтому решил сделать так:
	если исключение возникает внутри цикла, то запрашивается повтор ввода значения
	если исключение при вводе базовых значений то выбрасывается исклбчение

*/
int main()
{
	setlocale(LC_ALL, "ru");
	try
	{
		bool play = true;
		while (play)
		{
			Menu Interface;
			Interface.Interface();
			Settings setting_play = Interface.GetSettings();
			ResultPlay* ptrArr = new ResultPlay[setting_play.size_vehicles];
			Vehicles* Parrent;

			if (setting_play.type_play == TYPE_PLAY::GROUND || setting_play.type_play == TYPE_PLAY::GENERAL)
			{	
				Camel camel(setting_play.distance);
				Boots boots(setting_play.distance);
				CamelFast camel_fast(setting_play.distance);
				Centaur centaur(setting_play.distance);
				for (size_t i = 0; i < setting_play.size_vehicles; ++i)
				{


					switch (setting_play.ptr[i])
					{
					case TYPE_TRANSPORT::CAMEL:
						Parrent = &camel;
						ptrArr[i] = Parrent->Result();
						break;
					case TYPE_TRANSPORT::CAMEL_FAST:
						Parrent = &camel_fast;
						ptrArr[i] = Parrent->Result();
						break;
					case TYPE_TRANSPORT::CENTAUR:
						Parrent = &centaur;
						ptrArr[i] = Parrent->Result();
						break;
					case TYPE_TRANSPORT::ALL_TERRAIN_BOOTS:
						Parrent = &boots;
						ptrArr[i] = Parrent->Result();
						break;
					}
				
				}
			}
			if (setting_play.type_play == TYPE_PLAY::AIR || setting_play.type_play == TYPE_PLAY::GENERAL)
			{	
				Eangle eangle(setting_play.distance);
				Broom broom(setting_play.distance);
				AirplaneCarret airplane_carret(setting_play.distance);
				for (size_t i = 0; i < setting_play.size_vehicles; ++i)
				{

					switch (setting_play.ptr[i])
					{
					case TYPE_TRANSPORT::AIRPLANE_CARPET:
						Parrent = &eangle;
						ptrArr[i] = Parrent->Result();
						break;
					case TYPE_TRANSPORT::EANGLE:
						Parrent = &broom;
						ptrArr[i] = Parrent->Result();
						break;
					case TYPE_TRANSPORT::BROOM:
						Parrent = &airplane_carret;
						ptrArr[i] = Parrent->Result();
						break;
					}
				}
			}

			for (size_t i = 0; i < setting_play.size_vehicles; ++i)
			{
				for (size_t j = i; j < setting_play.size_vehicles; ++j)
				{
					if (ptrArr[i].time > ptrArr[j].time)
					{
						ResultPlay copy;
						copy.NameVehicles = ptrArr[i].NameVehicles;
						copy.time = ptrArr[i].time;
						ptrArr[i].NameVehicles = ptrArr[j].NameVehicles;
						ptrArr[i].time = ptrArr[j].time;
						ptrArr[j].NameVehicles = copy.NameVehicles;
						ptrArr[j].time = copy.time;
					}
				}
			}


			for (int i = 0; i < setting_play.size_vehicles; ++i)
			{
				std::cout << "i."<<i+1<<"\t" << ptrArr[i].NameVehicles<<" " << ptrArr[i].time << std::endl;
			}
			std::cout << "Запустить симулятор повторно? (1,0)" << std::endl;
			int play_simulator;
			std::cin >> play_simulator;
			if (!play_simulator)
				play = false;

		}
	}
	//вызывается если не удалось выделить память
	catch (std::bad_alloc)
	{
		std::cout << "Ошибка при веделении памяти";
	}
	catch (std::invalid_argument& e)
	{
		std::cout << e.what() << std::endl;
	}
	catch (std::out_of_range& e)
	{
		std::cout << e.what() << std::endl;
	}
	catch (std::domain_error& e)
	{
		std::cout << e.what() << std::endl;
	}
	catch (...)
	{
		std::cout << "Нераспознанное исключение" << std::endl;
	}

	return EXIT_SUCCESS;
}