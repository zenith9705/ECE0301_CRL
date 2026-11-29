#include "PracticalVsCircuit.hpp"
#include <vector>
#include <stdexcept>
#include <cmath>

PracticalVsCircuit::PracticalVsCircuit(double vs, double rs, double rl) : VoltageDivider(vs, std::vector<double>{rs, rl}.data(), 2) {
    if(rs < 0 || rl < 0) {
        throw std::invalid_argument("Resistances cannot be negative");
    }
};
double PracticalVsCircuit::get_source_voltage() const {
    return VoltageDivider::get_source_voltage();
};
void PracticalVsCircuit::set_load(double rl) {
    if(rl < 0)  {
        throw std::invalid_argument("Load resistance cannot be negative");
    }
    VoltageDivider::set_resistance(1, rl);
};
double PracticalVsCircuit::get_load_power() const {
    if(std::abs(Network::get_component_value(2)-0) <= 1e-9) {
        return -1;
    }

    double voltage = get_component_voltage(2);
    double rl = Network::get_component_value(2);
    return voltage * voltage / rl;
};
bool PracticalVsCircuit::maximum_power_transfer(double rl) {
    if(rl<0) {
        throw std::invalid_argument("Load resistance cannot be negative");
    }
    VoltageDivider::set_resistance(1, rl);
    return std::abs(rl - get_resistance(0)) <= 1e-9;
};