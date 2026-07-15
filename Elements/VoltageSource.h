#ifndef VOLTAGESOURCE_H
#define VOLTAGESOURCE_H

#include <QObject>

#include "CircuitComponent.h"

class VoltageSource : public CircuitComponent{
public:
    VoltageSource();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // VOLTAGESOURCE_H
