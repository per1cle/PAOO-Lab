#pragma once

#include "SmartDevice.hpp"

namespace SmartHome {

class SmartLight : public SmartDevice {
private:
    int m_brightness; // 0..100
    double m_maxWatts;

public:
    SmartLight(int id, const char* name, int brightness = 100, double maxWatts = 12.0, bool isOn = false);
    SmartLight(const SmartLight& other);
    SmartLight(SmartLight&& other) noexcept;
    ~SmartLight() override = default;

    SmartLight& operator=(const SmartLight& other);
    SmartLight& operator=(SmartLight&& other) noexcept;

    void displayInfo() const override;
    double getPowerConsumption() const override;

    int getBrightness() const;
    void setBrightness(int brightness);

    // Operator overloading: increase brightness
    SmartLight operator+(int deltaBrightness) const;
};

} // namespace SmartHome
