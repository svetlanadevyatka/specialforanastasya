#ifndef CAR_H
#define CAR_H

#include <string>
#include <iostream>
class Car {
private:
    std::string stamp;
    std::string model;
    double size_of_tank;
    double level_of_fuel;
    double fuel_rate;
    double speed;
    bool is_engine_run;

    double* history_of_trips;
    int count_trips = 0;


public:
    //конструкторы
    Car();
    ~Car();
    Car(std::string stamp, std::string model, double size_of_tank, double level_of_fuel,
        double fuel_rate, double speed, bool is_engine_run);

    //геттеры
    std::string getStamp() const;
    std::string getModel() const;
    double getSize_of_tank() const;
    double getLevel_of_fuel() const;
    double getFuel_rate() const;
    double getSpeed() const;
    bool getIs_engine_run() const;

    //сеттеры
    void setLevel_of_fuel(double level_of_fuel);
    void setFuel_rate(double fuel_rate);
    void setSpeed(double speed);
    void setIs_engine_run(bool is_engine_run);

    //методы
    double* add_trip(double distance);
    void print_car() const;
    void print_trips() const;
    void startEngine();
    void drive(double distance);
    double getMaxDistance() const;
    friend std::ostream& operator<<(std::ostream& os, const Car& car);
    Car& operator=(const Car& other);
    Car& operator+=(double fuel);
    Car& operator[](double new_speed);
    Car(const Car& other);

};

#endif
