#include "CurrentDivider.hpp"
#include <stdexcept>
#include <vector>
#include <cmath>
#include <array>

CurrentDivider::CurrentDivider(double c, double res[], int num_res) : Network(2, num_res+1){
    if(num_res < 1) {
        throw std::invalid_argument("Number of resistors cannot be less than 1");
    }
    CurrentSource* curr = new CurrentSource();
    Network::set_component(0, curr);
    Network::set_component_value(0, c);
    Network::connect_component_terminal_a(0, 0);
    Network::connect_component_terminal_b(0, 1);
    std::vector<Resistor*> res_array(num_res);
    for(int i = 0; i < num_res; i++) {
        Resistor* r = new Resistor();
        r->set_value(res[i]);
        res_array[i] = r;
    }
    for(int i = 1; i <= num_res; i++) {
        Network::set_component(i, res_array[i-1]);
        Network::connect_component_terminal_a(i,0);
        Network::connect_component_terminal_b(i,1);
    }
    update_node_voltages();
};
int CurrentDivider::get_num_resistors() const {
    return Network::get_num_components() - 1;
};
double CurrentDivider::get_source_current() const {
    return Network::get_component_value(0);
};
double CurrentDivider::get_resistance(int idx) const {
    if (idx<0 || idx >= get_num_resistors()) {
        throw std::out_of_range("Index out of range");
    }
    return Network::get_component_value(idx + 1); 
};
double CurrentDivider::get_resistor_voltage() const {
    return Network::get_component_voltage(1); //voltage is equivalent in parallel resistors
};
double CurrentDivider::get_resistor_current(int idx) const {
     if (idx<0 || idx >= get_num_resistors()) {
        throw std::out_of_range("Index out of range");
    }
    return Network::get_component_current(idx+1);
};

void CurrentDivider::set_source_current(double c) {
    Network::set_component_value(0, c);
    update_node_voltages();
};
void CurrentDivider::set_resistance(int idx, double r) {
    if (idx<0 || idx >= get_num_resistors()) {
        throw std::out_of_range("Index out of range");
    }
    if(r < 0) {
        throw std::invalid_argument("Resistance cannot be negative");
    }
    Network::set_component_value(idx + 1, r); //set the resistor value at the specified index
    update_node_voltages(); //update the node voltages after changing the resistance
};

void CurrentDivider::update_node_voltages() {
    int n = get_num_resistors();
    double total_resistance = 0;
    for(int i = 0; i<n; i++) {
        total_resistance += pow(get_component_value(i+1),-1);
    }
    double eq_res = 1 / total_resistance;
    double current = get_source_current();
    double voltage = current * eq_res;

    set_node_voltage(0, 0);
    set_node_voltage(1, voltage);
}

PracticalIsCircuit::PracticalIsCircuit(double c, double rs, double rl)
  : CurrentDivider(c, std::array<double, 2>{rs, rl}.data(), 2)
{
}

double PracticalIsCircuit::get_load_current()
{
  return get_resistor_current(1);   // resistor 0 = Rs, resistor 1 = RL
}

double PracticalIsCircuit::set_load(double rl)
{
  set_resistance(1, rl);
  return get_load_current();
}