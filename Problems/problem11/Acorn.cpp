#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;


Acorn::Acorn()
{
    // TODO
    starting_energy=PHOTO_ENERGY;
    current_energy = starting_energy;
    current_direction = LEFT;
}

Acorn::Acorn(int e)
{
    // TODO
    starting_energy=e;
    current_energy = starting_energy;
    current_direction = LEFT;

}

AgentType Acorn::get_type() const
{
    // TODO
    return ACORN;
}

int Acorn::get_energy() const
{
    // TODO
    return current_energy;
}

void Acorn::energize(int e)
{
    // TODO
    current_energy += PHOTO_ENERGY+e;
}

Direction Acorn::action() const
{
    // TODO
    return current_direction;
}

Direction Acorn::next_action()
{
    // TODO
    static const Direction SEQUENCE[] = {LEFT, UP, RIGHT, DOWN};
    for(int i= 0; i < MOVES; i++)
    {
        if(current_direction == SEQUENCE[i])
        {
            current_direction = SEQUENCE[(i + 1) % MOVES];
            break;
        }
    }
    return current_direction;
}

bool Acorn::can_act() const
{
    // TODO
    if(current_energy >= GROW_ENERGY) {
        return true;
    }
    return false;
}

bool Acorn::act()
{
    // TODO
    if(can_act()) {
        current_energy -= GROW_ENERGY;
        current_direction = next_action();
        return true;
    }
    return false;
}