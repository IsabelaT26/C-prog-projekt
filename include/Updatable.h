#pragma once


// Spelmotor (API)
// Abstrakt basklass för objekt som behöver uppdateras i spelloopen
// utan att nödvändigtvis ha en visuell representation.


class GameEngine;

class Updatable {
public:
    Updatable() = default;
    Updatable(const Updatable& other) = delete;
    Updatable& operator = ( const Updatable& other) = delete;
    virtual void update(GameEngine& engine) = 0;
    virtual ~Updatable() = default;
};