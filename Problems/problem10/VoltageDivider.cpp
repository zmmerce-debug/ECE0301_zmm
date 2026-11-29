#include "VoltageDivider.hpp"
#include "Network.hpp"
#include <stdexcept>

VoltageDivider::VoltageDivider(double v, double res[], int n) : Network(n+1, n+1), num_res(n){
    if(n < 1){
        throw std::invalid_argument("Need at least one resistor");
    }


    VoltageSource *vs = new VoltageSource();
    set_component(0, vs);
    connect_component_terminal_a(0, 0);
    connect_component_terminal_b(0, 1);

    //Resistors wired opp to the source; the last one returns to ground;
    for(int i = 0; i < n; i++){
        Resistor *r = new Resistor();
        set_component(i+1, r);
        int b = i+1;
        int a;
        if( i == n-1){
            a = 0;
        }
        else{
            a = i+2;
        }
        connect_component_terminal_a(i+1, a);
        connect_component_terminal_b(i+1, b);
    }

    set_component_value(0, v);
    for(int i = 0; i < n; i++){
        set_component_value(i+1, res[i]);
    }
    update_node_voltages();
}

void VoltageDivider::update_node_voltages(){
    double total = 0;
    for(int i = 0; i <num_res; i++){
        total += get_component_value(i+1);
    }
    double vs = get_component_value(0);

    double current;
    if( total == 0 ){
        current = 0;
    }else{
        current = vs/total;
    }

    set_node_voltage(1, vs);
    double vnode = vs;
    for(int k = 1; k<num_res; k++){
        vnode -= current * get_component_value(k);
        set_component_value(k+1, vnode);
    }
}

int VoltageDivider::get_num_resistors() const {
    return num_res;
}

double VoltageDivider::get_source_voltage() const{
    return get_component_voltage(0);
}

double VoltageDivider::get_resistance(int idx) const{
    if(idx < 0 || idx >= num_res){
        throw std::out_of_range("Bad resistor index");
    }
    return get_component_value(idx + 1);
}

double VoltageDivider::get_resistor_voltage(int idx) const{
    if(idx < 0 || idx >= num_res){
        throw std::out_of_range("Bad resistor index");
    }
    return get_component_voltage(idx + 1);
}

double VoltageDivider::get_loop_current() const{
    return get_component_current(1);
}

void VoltageDivider::set_source_voltage(double v){
    set_component_value(0, v);
    update_node_voltages();
}

void VoltageDivider::set_resistance(int idx, double r){
    if(idx < 0 || idx >= num_res){
        throw std::out_of_range("Bad resistor index");
    }
    set_component_value(idx + 1, r);
    update_node_voltages();
}