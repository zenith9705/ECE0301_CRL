#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

Squirrel::Squirrel()
{
  // TODO
  energy = MOVE_ENERGY*4;
  current_direction = UP;
}

Squirrel::Squirrel(int e)
{
  // TODO
  energy = e;
  current_direction = UP;
}

AgentType Squirrel::get_type() const
{
  // TODO
  return SQUL;
}

int Squirrel::get_energy() const
{
  // TODO
  return energy;
}

void Squirrel::energize(int e)
{
  // TODO
  energy += e;
}

Direction Squirrel::action() const
{
  // TODO
  return current_direction;
}

Direction Squirrel::next_action()
{
  // TODO
  if(current_direction == UP) {
    current_direction = LEFT;
  }
  else if(current_direction == LEFT) {
    current_direction = UP;
  }
  return current_direction;
}

bool Squirrel::can_act() const
{
  // TODO
  if(energy>0) {
    return true;
  }
  return false;
}

bool Squirrel::act()
{
  // TODO
  if(can_act()) {
    energy -= MOVE_ENERGY;
    if(energy <= 0) {
      energy = 0;
    }
    next_action();
    return true;
  }
  
  return false;
}