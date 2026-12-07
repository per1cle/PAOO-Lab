#include "Interfaces.hpp"
#include "SmartDevice.hpp"
#include "SmartLight.hpp"
#include "SmartThermostat.hpp"

#include <iostream>
#include <memory>
#include <utility>
#include <vector>

int main()
{
    std::cout << "=== 1. Polymorphism, Interfaces & Virtual Functions ===\n";
    std::vector<std::unique_ptr<SmartHome::SmartDevice>> devices;
    devices.push_back(std::make_unique<SmartHome::SmartLight>(1, "Living Room Lamp", 80, 15.0, false));
    devices.push_back(std::make_unique<SmartHome::SmartThermostat>(2, "Hallway Thermostat", 21.5, true, false));

    for (const auto &dev : devices)
    {
        SmartHome::IControllable *ctrl = dev.get();
        ctrl->turnOn();

        SmartHome::IDisplayable *disp = dev.get();
        disp->displayInfo();
    }

    std::cout << "\n=== 2. Operator Overloading (<<, +, ==) ===\n";
    SmartHome::SmartLight light1(10, "Desk Lamp", 50, 10.0, true);
    SmartHome::SmartLight boostedLight = light1 + 30;
    std::cout << "Original: " << light1 << "\n";
    std::cout << "Boosted (+30%): " << boostedLight << "\n";
    std::cout << "light1 == boostedLight? " << (light1 == boostedLight ? "Yes" : "No") << "\n";

    SmartHome::SmartThermostat thermo1(20, "Bedroom Thermostat", 20.0, false, true);
    SmartHome::SmartThermostat warmerThermo = thermo1 + 2.5;
    std::cout << "Original: " << thermo1 << "\n";
    std::cout << "Warmer (+2.5C): " << warmerThermo << "\n";

    std::cout << "\n=== 3. Copy Assignment Operator ===\n";
    SmartHome::SmartLight light2(99, "Temp Lamp", 10, 5.0, false);
    light2 = light1; // Copy assignment
    light2.displayInfo();

    SmartHome::SmartThermostat thermo2(98, "Temp Thermo", 18.0, true, false);
    thermo2 = thermo1; // Copy assignment
    thermo2.displayInfo();

    std::cout << "\n=== 4. Move Assignment Operator ===\n";
    SmartHome::SmartLight light3(100, "Target Lamp", 0, 0.0, false);
    light3 = std::move(light1); // Move assignment
    std::cout << "After move, light3: ";
    light3.displayInfo();
    std::cout << "After move, light1: ";
    light1.displayInfo();

    SmartHome::SmartThermostat thermo3(101, "Target Thermo", 0.0, false, false);
    thermo3 = std::move(thermo1); // Move assignment
    std::cout << "After move, thermo3: ";
    thermo3.displayInfo();
    std::cout << "After move, thermo1: ";
    thermo1.displayInfo();

    return 0;
}
