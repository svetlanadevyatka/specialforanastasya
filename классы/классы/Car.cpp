
#include "Car.h"

//конструктор по умолчанию
Car::Car() {
    stamp = "Dodge Challenger";
    model = "Challenger SE";
    size_of_tank = 68;
    level_of_fuel = 30;
    fuel_rate = 13.8;
    speed = 60;
    is_engine_run = false;
}

//конструктор с параметрами
Car::Car(std::string stamp, std::string model, double size_of_tank, double level_of_fuel,
    double fuel_rate, double speed, bool is_engine_run) {
    this->stamp = stamp;
    this->model = model;
    this->size_of_tank = size_of_tank;
    if (level_of_fuel < size_of_tank && level_of_fuel > 0) {
        this->level_of_fuel = level_of_fuel;
    }
    else this->level_of_fuel = size_of_tank;
    this->fuel_rate = fuel_rate;
    if (speed > 0 && speed < 200) {
        this->speed = speed;
    }
    else this->speed = 0;
    this->is_engine_run = is_engine_run;
}

Car::~Car() {
    delete[] history_of_trips;  
    history_of_trips = nullptr;
}

Car::Car(const Car& other)
    : stamp(other.stamp), model(other.model), size_of_tank(other.size_of_tank),
    level_of_fuel(other.level_of_fuel), fuel_rate(other.fuel_rate),
    speed(other.speed), is_engine_run(other.is_engine_run),
    count_trips(other.count_trips) {

    if (count_trips == 0) {
        count_trips = 0;
        double* history_of_trips = nullptr;
    }
    else {
        count_trips = other.count_trips;
        double* history_of_trips = new double[count_trips];
        history_of_trips = other.history_of_trips;
    }

}


Car& Car::operator=(const Car& other) {
    if (this == &other) return *this;  

    delete[] history_of_trips;

    stamp = other.stamp;
    model = other.model;
    size_of_tank = other.size_of_tank;
    level_of_fuel = other.level_of_fuel;
    fuel_rate = other.fuel_rate;
    speed = other.speed;
    is_engine_run = other.is_engine_run;
   

    if (count_trips == 0) {
        count_trips = 0;
        history_of_trips = nullptr;
    }
    else {
        count_trips = other.count_trips;
        history_of_trips = new double[count_trips];
        history_of_trips = other.history_of_trips;
    }

    return *this;  
}

Car& Car::operator+=(double fuel) {
    if (fuel < 0) {
        std::cout << "Нельзя заправить отрицательное количество топлива!\n";
        return *this;
    }

    double new_level = level_of_fuel + fuel;
    if (new_level > size_of_tank) {
        level_of_fuel = size_of_tank;
        std::cout << "Заправлено до полного бака (" << size_of_tank << " л).\n";
    }
    else {
        level_of_fuel = new_level;
        std::cout << "Заправлено на " << fuel << " л. Уровень топлива: " << level_of_fuel << " л.\n";
    }

    return *this;
}

Car& Car::operator[](double new_speed) {
    if (new_speed < 0 || new_speed > 200) {
        std::cout << "Нельзя установить такую скорость!\n";
        return *this;
    }
    if (!is_engine_run) {
        std::cout << "Сначала запустите двигатель!\n";
        return *this;
    }

    speed = new_speed;
    std::cout << "Скорость установлена: " << speed << " км/ч.\n";

    return *this;
}
std::ostream& operator<<(std::ostream& cout, const Car& Car) {
    cout << "\n\nМарка: " << Car.stamp << "\nМодель: " << Car.model << "\nРазмер бака: " << Car.size_of_tank << " л\nУровень топлива: " << Car.level_of_fuel << " л\nРасход топлива на 100 км: " << Car.fuel_rate << " л/100 км\nСкорость: " << Car.speed << " км/ч\n3аведён ли двигатель: ";
    if (Car.is_engine_run) cout << "да ";
    else cout << "нет ";

    return cout;

}
//геттеры
std::string Car::getStamp() const { return stamp; }
std::string Car::getModel() const { return model; }
double Car::getSize_of_tank() const { return size_of_tank; }
double Car::getLevel_of_fuel() const { return level_of_fuel; }
double Car::getFuel_rate() const { return fuel_rate; }
double Car::getSpeed() const { return speed; }
bool Car::getIs_engine_run() const { return is_engine_run; }

//сеттеры
void Car::setLevel_of_fuel(double level_of_fuel) {
    if (level_of_fuel < size_of_tank && level_of_fuel > 0)
        this->level_of_fuel = level_of_fuel;
}

void Car::setFuel_rate(double fuel_rate) {
    if (fuel_rate < size_of_tank && fuel_rate > 0)
        this->fuel_rate = fuel_rate;
}

void Car::setSpeed(double speed) {
    if (speed > 0 && speed < 200) this->speed = speed;
}

void Car::setIs_engine_run(bool is_engine_run) { this->is_engine_run = is_engine_run; }

//метод печати
void Car::print_car() const {
    std::cout << "\n\nМарка: " << stamp << "\nМодель: " << model << "\nРазмер бака: " << size_of_tank << " л\nУровень топлива: " << level_of_fuel << " л\nРасход топлива на 100 км: " << fuel_rate << " л/100 км\nСкорость: " << speed << " км/ч\n3аведён ли двигатель: ";
    if (is_engine_run) std::cout << "да ";
    else std::cout << "нет ";
}

//метод запуска двигателя
void Car::startEngine() {
    std::cout << "\n\nЗаводим двигатель " << stamp << "...";
    if (is_engine_run == true) std::cout << "\nДвигатель уже заведён.";
    else if (is_engine_run == false && level_of_fuel > 0) {
        is_engine_run = true;
        std::cout << "\nДвигатель заведён.";
    }
    else if (is_engine_run == false && level_of_fuel == 0) std::cout << "\nЗаправьте автомобиль.";
    else std::cout << "\nОшибка";
}
//метод поездки
void Car::drive(double distance) {
    std::cout << "\n\nПроезжаем расстояние " << stamp << "...";
    if (is_engine_run) {
        double expense = distance * fuel_rate / 100;
        if (level_of_fuel - expense >= 0) {
            level_of_fuel -= expense;
            std::cout << "\nАвтомобиль проехал " << distance << " км." << "\nВремя поездки: " << distance / speed << " ч";
            history_of_trips = add_trip(distance);
        }
        else std::cout << "\nТребуется заправить бак на " << expense - level_of_fuel << " л, чтобы проехать " << distance << " км.";
    }
    else std::cout << "\nЗаведите двигатель!";
}
//метод поиска максимального расстояния
double Car::getMaxDistance() const {
    return level_of_fuel / fuel_rate * 100;
}

double* Car::add_trip(double distance) {
    if (count_trips == 0) {
        count_trips = 1;
        history_of_trips = new double[count_trips];
        history_of_trips[0] = distance;
        return history_of_trips;
    }
    count_trips++;
    double* term = new double[count_trips];
    for (int i = 0; i < count_trips; i++) {
        term[i] = history_of_trips[i];
    }
    term[count_trips - 1] = distance;
    delete[] history_of_trips;
    history_of_trips = term;
}

void Car::print_trips() const {
    std::cout << "\n\nИстория поездок: \n";
    for (int i = 0; i < count_trips; i++) {
        std::cout << "Поездка " << i + 1 << ": " << history_of_trips[i] << " км\n";
    }
}