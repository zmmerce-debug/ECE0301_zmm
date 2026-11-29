#include "PracticalVsCircuit.hpp"


#include <cmath>
#include <vector>

// The temporary vector lives until the end of the full expression, so the
// VoltageDivider constructor can read the array. Negative RS or RL throws
// invalid_argument from the VoltageDivider constructor.
PracticalVsCircuit::PracticalVsCircuit(double vs, double rs, double rl)
    : VoltageDivider(vs, std::vector<double>{rs, rl}.data(), 2)
{
}

// Terminal voltage = ideal source voltage minus the drop across RS (resistor 0)
double PracticalVsCircuit::get_source_voltage() const
{
  return VoltageDivider::get_source_voltage() - get_resistor_voltage(0);
}

// The load is resistor 1. A negative value throws invalid_argument.
void PracticalVsCircuit::set_load(double rl)
{
  set_resistance(1, rl);
}

// P = V^2 / R across the load
double PracticalVsCircuit::get_load_power() const
{
  double vl = get_resistor_voltage(1);
  return (vl * vl) / get_resistance(1);
}

// Set the load, then check whether the load power equals Vs^2 / (4 Rs)
bool PracticalVsCircuit::maximum_power_transfer(double rl)
{
  set_load(rl); // throws if rl < 0
  double vs = VoltageDivider::get_source_voltage();
  double rs = get_resistance(0);
  double pmax = (vs * vs) / (4 * rs);
  //use a threshhold for better testing/if else didnt work
  return std::fabs(get_load_power() - pmax) <= 1e-9;
}