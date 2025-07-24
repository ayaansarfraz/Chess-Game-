#ifndef SUBJECT_H
#define SUBJECT_H

#include <vector>
#include "observer.h"

class Subject {
    std::vector<Observer*> observers;

public:
    virtual ~Subject() = default;

    virtual void attach(Observer* o);
    virtual void detach(Observer* o);
    virtual void notifyObservers() = 0;
};

#endif 
