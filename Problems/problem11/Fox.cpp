#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

Fox::Fox()
{
  // TODO
  energy = 7*MOVE_ENERGY;
  current_direction = UP;
  dirnum = 0;
}

Fox::Fox(int e)
{
  // TODO
  energy = e;
  current_direction = UP;
  dirnum = 0;
}

AgentType Fox::get_type() const
{
  // TODO
  return FOX;
}

int Fox::get_energy() const
{
  // TODO
  return energy;
}

void Fox::energize(int e)
{
  // TODO
  energy += e;
}

Direction Fox::action() const
{
  // TODO
  return current_direction;
}

Direction Fox::next_action()
{
  // TODO
  dirnum = (dirnum + 1) % MOVES;
  current_direction = (dirnum == MOVES - 1) ? LEFT : UP;
  return current_direction;
}

bool Fox::can_act() const
{
  // TODO
  if(energy>0) { //same as squirrel
    return true;
  }
  return false;
}

bool Fox::act()
{
  // TODO
  if(can_act()) {
    energy -= Fox::MOVE_ENERGY; //use fox's move_energy
    if(energy <= 0) {
      energy = 0;
    }
    next_action();
    return true;
  }
  
  return false;
}