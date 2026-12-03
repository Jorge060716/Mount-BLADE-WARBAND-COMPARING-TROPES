#include<iostream>
#include "base_de_datos.h"
#include<vector>
#include <thread>           //Animacion para
#include <chrono>           // el cargando
#include <cstdlib> 
#include<limits>
#include<string>
#include<map>
#include<cmath>
#include <algorithm>
#include<iomanip>
#include <sstream>   //convertir string en numeros

using namespace std;
using map_t=map<int,int>;
using pair_t=pair<int,int>;

struct ejercito{
    int cantidad;
    int poder;
    int salario;
};


void ejemplo(){
    cout << "Ingresa las tropas separadas por '+'"<< endl;
    cout << "El primer numero es el id de la tropa y el segundo la cantidad" << endl;
    cout << "Ejemplo: 0 5 + 27 30 + 35 87;" << endl;
    cout<<"Ejercito:"<<endl;
    cout<<"-5 Recluta Nórdico"<<endl;
    cout<<"--Poder por unidad: 2"<<endl;
    cout<<"--Nivel de la unidad: 6"<<endl;
    cout<<"--Salario de la unidad: 3"<<endl;
    cout<<"-30 Sargento Swadiano"<<endl;
    cout<<"--Poder por unidad: 16"<<endl;
    cout<<"--Nivel de la unidad: 25"<<endl;
    cout<<"--Salario de la unidad: 51"<<endl;
    cout<<"-87 Ballestero Rhodok veterano"<<endl;
    cout<<"--Poder por unidad: 11"<<endl;
    cout<<"--Nivel de la unidad: 20"<<endl;
    cout<<"--Salario de la unidad: 21"<<endl;
    cout<<"Poder Total del Ejercito: 1447"<<endl;
    cout<<"Costo total del Ejercito: 3372 denares"<<endl;
}

void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void animacionCarga(const string& mensaje, int ms = 1500) {
    cout << mensaje;
    int ciclos = max(1, ms / 500);   // ⬅️ ahora sí respeta 'ms'
    for (int i = 0; i < ciclos; i++) {
        int puntos = i % 3 + 1;
        cout << "\r" << mensaje;
        for (int j = 0; j < puntos; j++) cout << ".";
        for (int j = puntos; j < 3; j++)  cout << " ";
        cout << flush;
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    cout << "\r" << mensaje << "... ✔\n";
}

void menu(){ 
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════════╗\n";
    cout << "  ║      ⚔  COMPARADOR DE EJERCITOS  ⚔               ║\n";
    cout << "  ╚══════════════════════════════════════════════════╝\n";
    cout << "\n";
    cout << "   [1]" << " Leer los 2 ejercitos\n";
    cout << "   [2]" << " Ver catalogo de tropas\n";
    cout << "   [3]" << " Comparar los ejercitos\n";
    cout << "   [4]" << " Salir\n";
    cout << "\n"<< "   > ";
}

void lista_tropas(){
    animacionCarga("Contando tropas");
    cout<<"Tropas Disponibles :\n"<<endl;
    for(size_t i=0;i<base_de_datos.size();i++){
        cout<<i<<"--"<<base_de_datos[i].nombre<<"\n";
    }
}

//Coge el string lo convierte en su numero y lo guarda en el mapa
map_t string_to_int(const string& ejercito){
    map_t ejer;
    string limpio=ejercito;
    //Sustituye el + por un espacio para q el stringstream no tenga error
    for (char &c : limpio){
        if (c=='+') c=' ';
    }
    
    stringstream ss(limpio);
    int id_tropa;
    int cantidad;
    while (ss >> id_tropa >> cantidad) {
        if (id_tropa<0 || id_tropa>=(int)base_de_datos.size()){
            cout<<"ID invalido "<<id_tropa<<endl;
            continue;
        }
        if (cantidad<=0){
            cout<<"Cantidad invalida para ID "<<id_tropa<<endl;
            continue;
        }
        ejer[id_tropa] += cantidad; 
    }
    
    return ejer;
}

void comparar_tropas(const ejercito& E1, const ejercito& E2,
                     const string& nombre1 = "Ejercito 1",
                     const string& nombre2 = "Ejercito 2"){
    const char* RESET  = "\033[0m";
    const char* BOLD   = "\033[1m";
    const char* CYAN   = "\033[36m";
    const char* GREEN  = "\033[32m";
    const char* RED    = "\033[31m";
    const char* YELLOW = "\033[33m";

    cout << "\n" << CYAN << BOLD
         << "  ╔══════════════════════════════════════════════════╗\n"
         << "  ║            ⚔  RESULTADO DEL COMBATE  ⚔           ║\n"
         << "  ╚══════════════════════════════════════════════════╝\n"
         << RESET << "\n";

    cout << "  " << BOLD
         << left  << setw(22) << "Concepto"
         << right << setw(15) << nombre1
                  << setw(15) << nombre2
         << RESET << "\n";
    cout << "  " << string(54, '-') << "\n";   // ⬅️ 54 = 22+15+15+2 de alineación

    auto fila = [&](const string& etq, int a, int b, bool mayorEsMejor = true) {
        cout << "  " << left << setw(22) << etq;
        if (a == b) {
            cout << right << setw(15) << a << setw(15) << b;
        } else {
            bool ganaA = mayorEsMejor ? (a > b) : (a < b);
            cout << (ganaA ? GREEN : RED) << right << setw(15) << a << RESET
                 << (ganaA ? RED : GREEN) << setw(15) << b << RESET;
        }
        cout << "\n";
    };

    fila("Unidades",       E1.cantidad, E2.cantidad);
    fila("Poder total",    E1.poder,    E2.poder);
    fila("Costo/día",      E1.salario,  E2.salario);
    fila("Poder por hombre",
         E1.cantidad ? E1.poder/E1.cantidad : 0,
         E2.cantidad ? E2.poder/E2.cantidad : 0);

    // ---- Probabilidad estimada ----
    int totalPoder = E1.poder + E2.poder;
    if (totalPoder > 0) {
        double p1 = 100.0 * E1.poder / totalPoder;
        double p2 = 100.0 * E2.poder / totalPoder;

        cout << "\n  " << BOLD << "Probabilidad estimada de victoria:" << RESET << "\n";
        int barra = 30;
        auto dibujar = [&](const string& n, double p, const char* col) {
            int llenos = (int)round(p * barra / 100.0);
            cout << "    " << left << setw(14) << n
                 << col << "[" << string(llenos, '#')
                 << string(barra - llenos, '-') << "] " << RESET
                 << fixed << setprecision(1) << p << "%\n";
        };
        dibujar(nombre1, p1, GREEN);
        dibujar(nombre2, p2, RED);
    }

    // ---- Ganador ----
    cout << "\n  ";
    if (E1.poder > E2.poder) {
        cout << GREEN << BOLD << "🏆 Gana " << nombre1 << RESET
             << "  (ventaja de " << (E1.poder - E2.poder) << " de poder)\n";
    } else if (E2.poder > E1.poder) {
        cout << GREEN << BOLD << "🏆 Gana " << nombre2 << RESET
             << "  (ventaja de " << (E2.poder - E1.poder) << " de poder)\n";
    } else {
        cout << YELLOW << BOLD << "⚔  EMPATE técnico en poder" << RESET << "\n";
    }
    cout << "\n";
}

ejercito eic_tropas(const map_t &x, const string& nombre = "Ejercito"){  // ⬅️ nuevo parámetro
    int cantidad;
    int id;
    int total_poder=0;
    int tmp_poder;
    int total_salario=0;
    int tmp_salario;
    int total_soldados=0;

    // ⬅️ Cabecera del ejército
    cout << "\n  \033[1;36m━━━ " << nombre << " ━━━\033[0m\n";

    for(const auto& par : x){
        tmp_poder=0;
        tmp_salario=0;
        id=par.first;
        cantidad=par.second;

        // ⬅️ Impresión bonita:  • 5 × Recluta Nórdico
        cout << "  • " << cantidad << " × " << base_de_datos[id].nombre << "\n";

        const int s=base_de_datos[id].nivel +4;
        const int v=(2*s*s) /100;
        tmp_poder=max(1,v);
        cout<<"      --Poder por unidad: "<<tmp_poder<<endl;
        cout<<"      --Nivel de la unidad: "<<base_de_datos[id].nivel<<endl;

        int w=((s-1)*(s-1))/25;
        tmp_salario=max(1,w);
        if (base_de_datos[id].rol=="Caballería") tmp_salario=tmp_salario*5/3;
        cout<<"      --Salario de la unidad: "<<tmp_salario<<endl;

        total_poder   += tmp_poder   * cantidad;
        total_salario += tmp_salario * cantidad;
        total_soldados+= cantidad;
    }
    cout << "  ─────────────────────────────────────\n";
    cout << "  Unidades totales: " << total_soldados << "\n";
    cout << "  Poder total:      " << total_poder   << "\n";
    cout << "  Costo total:      " << total_salario << " denares\n";

    ejercito x_comparable;
    x_comparable.cantidad = total_soldados;
    x_comparable.poder    = total_poder;
    x_comparable.salario  = total_salario;
    return x_comparable;
}

int main(){
    int aux=0;
    string ejercito1;
    string ejercito2;
    map_t ejer1;
    map_t ejer2;
    
    animacionCarga("Cargando el menu");
    do{ 
        menu();
        if (!(cin >> aux)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout <<"  Opcion invalida. Mete un numero.\n";
            continue;
        }
        switch(aux){
        case 1:
            system("clear");
            ejemplo();
            pausar();
            system("clear");
            cout << "\nDiga el primer ejercito: ";
            getline(cin, ejercito1); 
            ejer1 = string_to_int(ejercito1);

            cout << "Diga el segundo ejercito: ";
            getline(cin, ejercito2); 
            ejer2 = string_to_int(ejercito2);
            break;

        case 2:
            system("clear");
            lista_tropas();
            pausar();          // ⬅️ para poder leer el catálogo
            break;

        case 3: {
            system("clear");

            // ⬅️ Validación: no comparar si faltan ejércitos
            if (ejer1.empty() || ejer2.empty()) {
                cout << "  ⚠  Primero lee los dos ejercitos (opcion 1).\n";
                pausar();
                break;
            }

            ejercito E1 = eic_tropas(ejer1, "Ejercito 1");   // ⬅️ nombre
            ejercito E2 = eic_tropas(ejer2, "Ejercito 2");   // ⬅️ nombre
            comparar_tropas(E1, E2, "Ejercito 1", "Ejercito 2");
            pausar();                                        // ⬅️ leer el resultado
            break;
        }

        default: 
            if(aux != 4) {
                cout<<"Numero incorrecto, por favor escriba un numero correcto"<<endl;
                pausar();
            }
            break;
        }
    } while (aux!=4);

    return 0;
}