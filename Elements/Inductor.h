#ifndef INDUCTOR_H
#define INDUCTOR_H

#include <QObject>

#include "CircuitComponent.h"

class Inductor : public CircuitComponent{
public:
    Inductor();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // INDUCTOR_H
