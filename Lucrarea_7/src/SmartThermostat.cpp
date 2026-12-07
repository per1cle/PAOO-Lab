#include "SmartThermostat.hpp"
#include <utility>

namespace SmartHome {

SmartThermostat::SmartThermostat(int id, const char* name, double targetTemp, bool ecoMode, bool isOn)
    : SmartDevice(id, name, isOn),
      m_targetTemp(targetTemp),
      m_ecoMode(ecoMode) {}

SmartThermostat::SmartThermostat(const SmartThermostat& other)
    : SmartDevice(other),
      m_targetTemp(other.m_targetTemp),
      m_ecoMode(other.m_ecoMode) {}

SmartThermostat::SmartThermostat(SmartThermostat&& other) noexcept
    : SmartDevice(std::move(other)),
      m_targetTemp(other.m_targetTemp),
      m_ecoMode(other.m_ecoMode) {
    other.m_targetTemp = 0.0;
    other.m_ecoMode = false;
}

SmartThermostat& SmartThermostat::operator=(const SmartThermostat& other) {
    std::cout << "[SmartThermostat] Copy assignment operator called\n";
    if (this == &other) {
        return *this;
    }
    SmartDevice::operator=(other);
    m_targetTemp = other.m_targetTemp;
    m_ecoMode = other.m_ecoMode;
    return *this;
}

SmartThermostat& SmartThermostat::operator=(SmartThermostat&& other) noexcept {
    std::cout << "[SmartThermostat] Move assignment operator called\n";
    if (this == &other) {
        return *this;
    }
    SmartDevice::operator=(std::move(other));
    m_targetTemp = other.m_targetTemp;
    m_ecoMode = other.m_ecoMode;

    other.m_targetTemp = 0.0;
    other.m_ecoMode = false;
    return *this;
}

void SmartThermostat::displayInfo() const {
    SmartDevice::displayInfo();
    std::cout << " | Type: SmartThermostat | Target: " << m_targetTemp
              << " C | Eco: " << (m_ecoMode ? "YES" : "NO")
              << " | Power: " << getPowerConsumption() << " W\n";
}

double SmartThermostat::getPowerConsumption() const {
    if (!m_isOn) {
        return 0.0;
    }
    double baseWatts = 1500.0;
    return m_ecoMode ? baseWatts * 0.6 : baseWatts;
}

double SmartThermostat::getTargetTemp() const {
    return m_targetTemp;
}

void SmartThermostat::setTargetTemp(double temp) {
    m_targetTemp = temp;
}

bool SmartThermostat::isEcoMode() const {
    return m_ecoMode;
}

void SmartThermostat::setEcoMode(bool eco) {
    m_ecoMode = eco;
}

SmartThermostat SmartThermostat::operator+(double deltaTemp) const {
    SmartThermostat result(*this);
    result.setTargetTemp(m_targetTemp + deltaTemp);
    return result;
}

} // namespace SmartHome
