#pragma once

namespace SmartHome
{

    class IDisplayable
    {
    public:
        virtual ~IDisplayable() = default;
        virtual void displayInfo() const = 0;
    };

    class IControllable
    {
    public:
        virtual ~IControllable() = default;
        virtual void turnOn() = 0;
        virtual void turnOff() = 0;
        virtual bool isOn() const = 0;
    };

} // namespace SmartHome
