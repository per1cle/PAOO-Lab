#pragma once

#include "Interfaces.hpp"
#include <iostream>

namespace SmartHome {

class SmartDevice : public IDisplayable, public IControllable {
protected:
    int m_id;
    char* m_name;
    bool m_isOn;

    static char* copyCString(const char* src);

public:
    SmartDevice(int id, const char* name, bool isOn = false);
    SmartDevice(const SmartDevice& other);
    SmartDevice(SmartDevice&& other) noexcept;
    virtual ~SmartDevice();

    // Copy & Move assignment operators
    SmartDevice& operator=(const SmartDevice& other);
    SmartDevice& operator=(SmartDevice&& other) noexcept;

    // IControllable
    void turnOn() override;
    void turnOff() override;
    bool isOn() const override;

    // IDisplayable
    void displayInfo() const override;

    // Pure virtual method
    virtual double getPowerConsumption() const = 0;

    int getId() const;
    const char* getName() const;

    // Operator overloading
    bool operator==(const SmartDevice& other) const;
    friend std::ostream& operator<<(std::ostream& os, const SmartDevice& device);
};

} // namespace SmartHome
