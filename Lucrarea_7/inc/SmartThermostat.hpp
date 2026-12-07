#pragma once

#include "SmartDevice.hpp"

namespace SmartHome {

class SmartThermostat : public SmartDevice {
private:
    double m_targetTemp;
    bool m_ecoMode;

public:
    SmartThermostat(int id, const char* name, double targetTemp = 22.0, bool ecoMode = false, bool isOn = false);
    SmartThermostat(const SmartThermostat& other);
    SmartThermostat(SmartThermostat&& other) noexcept;
    ~SmartThermostat() override = default;

    SmartThermostat& operator=(const SmartThermostat& other);
    SmartThermostat& operator=(SmartThermostat&& other) noexcept;

    void displayInfo() const override;
    double getPowerConsumption() const override;

    double getTargetTemp() const;
    void setTargetTemp(double temp);
    bool isEcoMode() const;
    void setEcoMode(bool eco);

    // Operator overloading: adjust target temperature
    SmartThermostat operator+(double deltaTemp) const;
};

} // namespace SmartHome
