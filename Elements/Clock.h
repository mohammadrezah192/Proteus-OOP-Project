#ifndef CLOCK_H
#define CLOCK_H

#include <QObject>

#include "CircuitComponent.h"

class Clock : public CircuitComponent{
public:
    Clock();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // CLOCK_H
