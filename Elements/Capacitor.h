#ifndef CAPACITOR_H
#define CAPACITOR_H

#include <QObject>

#include "CircuitComponent.h"

class Capacitor : public CircuitComponent{
public:
    Capacitor();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // CAPACITOR_H
