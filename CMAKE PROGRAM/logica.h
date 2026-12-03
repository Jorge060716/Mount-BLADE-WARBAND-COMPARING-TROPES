#pragma once
#include <string>
#include <map>

struct ejercito {
    int cantidad = 0;
    int poder    = 0;
    int salario  = 0;
};

using map_t = std::map<int, int>;

map_t string_to_int(const std::string& s);
ejercito eic_tropas(const map_t& m);
