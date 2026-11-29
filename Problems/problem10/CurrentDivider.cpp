#include "CurrentDivider.hpp"
#include "Network.hpp"

#include <stdexcept>

CurrentDivider::CurrentDivider(double v, double res[], int n) : Network(n+1, n+1), num_res(n){
    if(n < 1){
        throw std::invalid_argument("Need at least one resistor");
    }


    CurrentSource *cs = new CurrentSource();
    set_component(0, cs);
    connect_component_terminal_a(0, 0);
    connect_component_terminal_b(0, 1);

    //Resistors wired opp to the source, the last one returns to ground;
    for(int i = 0; i < n; i++){
        Resistor *r = new Resistor();
        set_component(i+1, r);
        connect_component_terminal_a(i+1, 0);
        connect_component_terminal_b(i+1, 1);
    }

    set_component_value(0, v);
    for(int i = 0; i < n; i++){
        set_component_value(i+1, res[i]);
    }
    update_node_voltage();
}

void CurrentDivider::update_node_voltage(){
    double conductance = 0;
    bool zero = false;
    for(int i = 0; i <num_res; i++){
        double r = get_component_value(i + 1);
        if (r == 0)
        {
            zero = true; // a 0 ohm resistor shorts the node to ground
        }
        else
        {
            conductance += 1.0 / r;
        }
    }
    double v;
    if (zero)
    {
        v = 0;
    }
    else
    {
        v = get_component_value(0) / conductance;
    }
    set_node_voltage(1, v);
}

int CurrentDivider::get_num_resistors() const{
  return num_res;
}

double CurrentDivider::get_source_current() const
{
  return get_component_value(0);
}

double CurrentDivider::get_resistance(int idx) const
{
  if (idx < 0 || idx >= num_res) throw std::out_of_range("Bad resistor index");
  return get_component_value(idx + 1);
}

double CurrentDivider::get_resistor_voltage() const
{
  return get_component_voltage(1); // same voltage across every resistor
}

double CurrentDivider::get_resistor_current(int idx) const
{
  if (idx < 0 || idx >= num_res) throw std::out_of_range("Bad resistor index");
  return get_component_current(idx + 1);
}

void CurrentDivider::set_source_current(double i)
{
  set_component_value(0, i);
  update_node_voltage();
}

void CurrentDivider::set_resistance(int idx, double r)
{
  if (idx < 0 || idx >= num_res) throw std::out_of_range("Bad resistor index");
  set_component_value(idx + 1, r);
  update_node_voltage();
}