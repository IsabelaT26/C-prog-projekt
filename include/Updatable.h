#pragma once


//A general interface for objects that 
//need to be updated during the game loop, 
//regardless of whether they have a visual representation.
//This class is part of the API

class GameEngine;

class Updatable {
public:
    Updatable() = default;
    Updatable(const Updatable& other) = delete;
    Updatable& operator = ( const Updatable& other) = delete;
    virtual void update(GameEngine& engine) = 0;
    virtual ~Updatable() = default;
};