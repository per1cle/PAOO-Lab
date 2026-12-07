#include "SmartLight.hpp"
#include <algorithm>
#include <utility>

namespace SmartHome {

SmartLight::SmartLight(int id, const char* name, int brightness, double maxWatts, bool isOn)
    : SmartDevice(id, name, isOn),
      m_brightness(std::max(0, std::min(100, brightness))),
      m_maxWatts(maxWatts) {}

SmartLight::SmartLight(const SmartLight& other)
    : SmartDevice(other),
      m_brightness(other.m_brightness),
      m_maxWatts(other.m_maxWatts) {}

SmartLight::SmartLight(SmartLight&& other) noexcept
    : SmartDevice(std::move(other)),
      m_brightness(other.m_brightness),
      m_maxWatts(other.m_maxWatts) {
    other.m_brightness = 0;
    other.m_maxWatts = 0.0;
}

SmartLight& SmartLight::operator=(const SmartLight& other) {
    std::cout << "[SmartLight] Copy assignment operator called\n";
    if (this == &other) {
        return *this;
    }
    SmartDevice::operator=(other);
    m_brightness = other.m_brightness;
    m_maxWatts = other.m_maxWatts;
    return *this;
}

SmartLight& SmartLight::operator=(SmartLight&& other) noexcept {
    std::cout << "[SmartLight] Move assignment operator called\n";
    if (this == &other) {
        return *this;
    }
    SmartDevice::operator=(std::move(other));
    m_brightness = other.m_brightness;
    m_maxWatts = other.m_maxWatts;

    other.m_brightness = 0;
    other.m_maxWatts = 0.0;
    return *this;
}

void SmartLight::displayInfo() const {
    SmartDevice::displayInfo();
    std::cout << " | Type: SmartLight | Brightness: " << m_brightness
              << "% | Power: " << getPowerConsumption() << " W\n";
}

double SmartLight::getPowerConsumption() const {
    if (!m_isOn) {
        return 0.0;
    }
    return m_maxWatts * (m_brightness / 100.0);
}

int SmartLight::getBrightness() const {
    return m_brightness;
}

void SmartLight::setBrightness(int brightness) {
    m_brightness = std::max(0, std::min(100, brightness));
}

SmartLight SmartLight::operator+(int deltaBrightness) const {
    SmartLight result(*this);
    result.setBrightness(m_brightness + deltaBrightness);
    return result;
}

} // namespace SmartHome
