#ifndef BATTERY_H
#define BATTERY_H

#include <QObject>

#include "CircuitComponent.h"

class Battery : public CircuitComponent{
public:
    Battery();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // BATTERY_H
