
#include "Car.h"
#include <locale.h>
#include <string>
#include <iostream>


int main()
{
    setlocale(LC_ALL, "Rus");  
    Car Dodge_challenger;
    Dodge_challenger.print_car();
    Dodge_challenger.startEngine();


    double x = Dodge_challenger.getMaxDistance();
    std::cout << "\n\nРассчитываем максимальное расстояние...";
    std::cout << "\nМаксимальное расстояние: " << x << " км.";

    Dodge_challenger.drive(30);

    std::string d = Dodge_challenger.getStamp();
    std::cout << "\n\nМарка: " << d;

    Car MercedesBenz("MercedesBenz", "W177 A-класс", 43, 20, 5.2, 90, true);
    MercedesBenz.print_car();
    MercedesBenz += 30;
    MercedesBenz[40];
    Dodge_challenger = MercedesBenz;
    std::cout << Dodge_challenger;
    
    return 0;
}
