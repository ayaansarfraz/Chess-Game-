#ifndef OBSERVER_H
#define OBSERVER_H

class Board;

class Observer {
public:
    virtual ~Observer() = default;
    virtual void notify(const Board& board) = 0;
    virtual void setSource(Board* board) = 0;
};

#endif
