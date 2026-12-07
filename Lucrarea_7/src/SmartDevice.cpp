#include "SmartDevice.hpp"
#include <cstring>

namespace SmartHome {

char* SmartDevice::copyCString(const char* src) {
    if (!src) {
        return nullptr;
    }
    char* dest = new char[std::strlen(src) + 1];
    std::strcpy(dest, src);
    return dest;
}

SmartDevice::SmartDevice(int id, const char* name, bool isOn)
    : m_id(id), m_name(copyCString(name)), m_isOn(isOn) {}

SmartDevice::SmartDevice(const SmartDevice& other)
    : m_id(other.m_id), m_name(copyCString(other.m_name)), m_isOn(other.m_isOn) {
    std::cout << "[SmartDevice] Copy constructor called for "
              << (m_name ? m_name : "<null>") << "\n";
}

SmartDevice::SmartDevice(SmartDevice&& other) noexcept
    : m_id(other.m_id), m_name(other.m_name), m_isOn(other.m_isOn) {
    other.m_id = 0;
    other.m_name = nullptr;
    other.m_isOn = false;
    std::cout << "[SmartDevice] Move constructor called for "
              << (m_name ? m_name : "<null>") << "\n";
}

SmartDevice::~SmartDevice() {
    delete[] m_name;
}

SmartDevice& SmartDevice::operator=(const SmartDevice& other) {
    std::cout << "[SmartDevice] Copy assignment operator called\n";
    if (this == &other) {
        return *this;
    }
    delete[] m_name;
    m_id = other.m_id;
    m_name = copyCString(other.m_name);
    m_isOn = other.m_isOn;
    return *this;
}

SmartDevice& SmartDevice::operator=(SmartDevice&& other) noexcept {
    std::cout << "[SmartDevice] Move assignment operator called\n";
    if (this == &other) {
        return *this;
    }
    delete[] m_name;
    m_id = other.m_id;
    m_name = other.m_name;
    m_isOn = other.m_isOn;

    other.m_id = 0;
    other.m_name = nullptr;
    other.m_isOn = false;
    return *this;
}

void SmartDevice::turnOn() {
    m_isOn = true;
}

void SmartDevice::turnOff() {
    m_isOn = false;
}

bool SmartDevice::isOn() const {
    return m_isOn;
}

void SmartDevice::displayInfo() const {
    std::cout << "Device #" << m_id << " [" << (m_name ? m_name : "<moved>")
              << "] - Status: " << (m_isOn ? "ON" : "OFF");
}

int SmartDevice::getId() const {
    return m_id;
}

const char* SmartDevice::getName() const {
    return m_name ? m_name : "<moved>";
}

bool SmartDevice::operator==(const SmartDevice& other) const {
    if (m_id != other.m_id) {
        return false;
    }
    if (!m_name && !other.m_name) {
        return true;
    }
    if (!m_name || !other.m_name) {
        return false;
    }
    return std::strcmp(m_name, other.m_name) == 0;
}

std::ostream& operator<<(std::ostream& os, const SmartDevice& device) {
    os << "Device #" << device.m_id << " (" << device.getName() << ") | "
       << (device.m_isOn ? "ON" : "OFF")
       << " | Power: " << device.getPowerConsumption() << " W";
    return os;
}

} // namespace SmartHome
