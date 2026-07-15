#ifndef GROUND_H
#define GROUND_H

#include <QObject>

#include "CircuitComponent.h"

class Ground : public CircuitComponent{
public:
    Ground();

    virtual void initializePins() override; // from CircuitComponent
};

#endif // GROUND_H
