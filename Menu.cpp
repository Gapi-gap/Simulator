#include"Menu.h"


void Menu::Interface()
{

	std::cout << "Добро пожаловать в гоночный симулятор!" << std::endl;
	std::cout << "1. Гонка для наземного транспорта" << std::endl;
	std::cout << "2. Гонка для воздушного транспорта" << std::endl;
	std::cout << "3. Гонка для воздушного и наземного транспорта" << std::endl;
	std::cout << "Выберите тип гонки: ";
	int type;
	std::cin >> type;
	if (1 > type || 3 < type)
		throw std::out_of_range("Выбран не правильный тип гонки");
	type_ = static_cast<TYPE_PLAY>(type);
	std::cout << std::endl;
	std::cout << "Укажите дистанция гонки (дистанция должна быть положительно): ";
	std::cin >> distance_;
	if (distance_ < 0)
		throw std::invalid_argument("Ожидалось положительное число");
	std::cout << std::endl;
	int car = 0;

	const int MAX_COUNT_TRANSPORT = 7;
	TYPE_TRANSPORT arrVehicles[MAX_COUNT_TRANSPORT];
	int index = 0;
	std::string strVehicles;

	while (count_transport_ != MAX_COUNT_TRANSPORT)
	{
		if (count_transport_ < 2)
		{
			std::cout << "Должно быть зарегистрировано хотя бы 2 транспортных средства."<<std::endl;
			std::cout << "1. Зарегистрировать транспорт:" << std::endl;
		}
		else
		{
			std::cout << "1. Зарегистрировать транспорт:" << std::endl;
			std::cout<<"2. Начать гонку" << std::endl;
		}
		std::cout << "Выбрать действие: ";
		int type_register;
		std::cin >> type_register;
		if (type_register != 1 && type_register != 2)
			throw std::invalid_argument("Неопределенное действие при регистрации траспорта");
		if (type_register == 2)
			break;
		StringInfoTypeTransport(strVehicles);
		std::cout << "Выберете транспорт: ";
		std::cin >> car;
		if (car == 0)
			break;

		TYPE_TRANSPORT vehicles = TypeTransport(car);
		if (vehicles == TYPE_TRANSPORT::INVALID)
			continue;

		std::pair<std::string, bool> info = CorrectnessOfTransport(vehicles, arrVehicles);
		std::cout << info.first << std::endl;
		if (info.second)
		{
			if (!count_transport_)
				strVehicles = NameVehicles(vehicles);
			else
				strVehicles = strVehicles + ", " + NameVehicles( vehicles);
				arrVehicles[count_transport_] = vehicles;
				count_transport_++;
		}
		std::cout << std::endl;
		
		Sleep(3);
		system("cls");
	}
	if (count_transport_ < 2)
		throw  std::invalid_argument("Недостаточно траспортных средств для участия в гонке");

	full_transport_ = new TYPE_TRANSPORT[count_transport_];
	//---------------------------ПРАВКА #1-----------------------------------------------------
	// как будто можно усовершенствовать, но не знаю как. 
	std::copy(arrVehicles, arrVehicles + count_transport_, full_transport_);


	
}
void Menu::StringInfoTypeTransport(std::string Vehecles)
{
	if (type_ == TYPE_PLAY::GROUND)
		std::cout << "Гонка для наземного траспорта. ";
	else if (type_ == TYPE_PLAY::AIR)
		std::cout << "Гонка для воздушного траспорта. ";
	else
		std::cout << "Гонка для всех видов траспорта. ";
	std::cout << "Расстояние гонки: " << distance_ << std::endl;
	if (count_transport_)
		std::cout << "Зарегистрированные траспортные средства: "<<Vehecles<<std::endl;
	for (int i = 0; i < count_transport_; ++i)
	{

	}

	if (type_ == TYPE_PLAY::GROUND || type_ == TYPE_PLAY::GENERAL)
	{
		std::cout << "Наземные:" << std::endl;
		std::cout << "\t1. Верблюд" << std::endl;
		std::cout << "\t2. Верблюд быстроход" << std::endl;
		std::cout << "\t3. Кентавр" << std::endl;
		std::cout << "\t4. Ботинки вездеходы" << std::endl;
	}
	 if (type_ == TYPE_PLAY::AIR || type_ == TYPE_PLAY::GENERAL)
	{
		std::cout << "Воздушные:" << std::endl;
		std::cout << "\t5.Ковер самолет" << std::endl;
		std::cout << "\t6. Орел" << std::endl;
		std::cout << "\t7. Метла" << std::endl;
		
	}
	std::cout << "0. Закончить выбор" << std::endl;
}

std::pair<std::string,bool> Menu::CorrectnessOfTransport(TYPE_TRANSPORT& vehicles, TYPE_TRANSPORT* arrVehicles)
{
	for (int i = 0; i < count_transport_; ++i)
	{
		if (arrVehicles[i] == vehicles)
			return { ("Траспортные средства не могут повторяться"),false };
	}
	if (type_ == TYPE_PLAY::GROUND)
	{

		if (vehicles != TYPE_TRANSPORT::CAMEL && vehicles != TYPE_TRANSPORT::CAMEL_FAST
			&& vehicles != TYPE_TRANSPORT::CENTAUR && vehicles != TYPE_TRANSPORT::ALL_TERRAIN_BOOTS)
			return{ "Вы попытались зарегистрировать несоответствующий траспорт для наземной гонки",false};
	}
	else if (type_ == TYPE_PLAY::AIR)
	{
			if (vehicles != TYPE_TRANSPORT::AIRPLANE_CARPET
				&& vehicles != TYPE_TRANSPORT::EANGLE && vehicles != TYPE_TRANSPORT::BROOM)
				return{ "Вы попытались зарегистрировать несоответствующий траспорт для воздушной гонки",false };
	}
	return { NameVehicles(vehicles) + ", траспортж успешно зарегистрирован",true };
}

TYPE_TRANSPORT Menu::TypeTransport(int iType)
{
	TYPE_TRANSPORT transport;
	switch (iType)
	{
	case 1:
		transport = TYPE_TRANSPORT::CAMEL;
		break;
	case 2:
		transport = TYPE_TRANSPORT::CAMEL_FAST;
		break;
	case 3:
		transport = TYPE_TRANSPORT::CENTAUR;
		break;
	case 4:
		transport = TYPE_TRANSPORT::ALL_TERRAIN_BOOTS;
		break;
	case 5:
		transport = TYPE_TRANSPORT::AIRPLANE_CARPET;
		break;
	case 6:
		transport = TYPE_TRANSPORT::EANGLE;
		break;
	case 7:
		transport = TYPE_TRANSPORT::BROOM;
		break;
	default:
		std::cout << "Неккоректное значение!!!\nПовторите ввод";
		transport = TYPE_TRANSPORT::INVALID;
		break;
	}

	return transport;
}

Menu::~Menu()
{
	delete[]full_transport_;
	full_transport_ = nullptr;
}

std::string Menu::NameVehicles(TYPE_TRANSPORT vehicles)
{
	std::string name;
	switch (vehicles)
	{
	case TYPE_TRANSPORT::CAMEL:
		name = "Верблюд";
		break;
	case TYPE_TRANSPORT::CAMEL_FAST:
		name = "Верблюд быстроход";
		break;
	case TYPE_TRANSPORT::CENTAUR:
		name = "Кентавр";
		break;
	case TYPE_TRANSPORT::ALL_TERRAIN_BOOTS:
		name = "Ботинки скороходы";
		break;
	case TYPE_TRANSPORT::AIRPLANE_CARPET:
		name = "Ковер самолет";
		break;
	case TYPE_TRANSPORT::EANGLE:
		name = "Орел";
		break;
	case TYPE_TRANSPORT::BROOM:
		name = "Метла";
		break;
	}
	return name;
}

Settings Menu::GetSettings()
{
	return { type_,distance_,count_transport_,full_transport_ };
}