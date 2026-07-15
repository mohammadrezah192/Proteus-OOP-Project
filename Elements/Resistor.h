#ifndef RESISTOR_H
#define RESISTOR_H

#include <QObject>

#include "CircuitComponent.h"

class Resistor : public CircuitComponent{
public:
    Resistor();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // RESISTOR_H
