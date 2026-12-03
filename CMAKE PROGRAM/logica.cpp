#include "logica.h"
#include "base_de_datos.h"
#include <sstream>
#include <algorithm>

map_t string_to_int(const std::string& s) {
    map_t e;
    std::string t = s;
    for (char& c : t) if (c == '+') c = ' ';
    std::stringstream ss(t);
    int id, cant;
    while (ss >> id >> cant) {
        if (id < 0 || id >= (int)base_de_datos.size()) continue;
        if (cant <= 0) continue;
        e[id] += cant;
    }
    return e;
}

ejercito eic_tropas(const map_t& m) {
    ejercito E;
    for (const auto& [id, c] : m) {
        E.poder    += base_de_datos[id].poder   * c;
        E.salario  += base_de_datos[id].salario * c;
        E.cantidad += c;
    }
    return E;
}
