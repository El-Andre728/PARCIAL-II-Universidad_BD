#include "utiles.h"
#include <iostream>

int pedirEntero(const std::string& mensaje) {
    int valor;
    while (true) {
        std::cout << mensaje;
        std::cin >> valor;

        if (std::cin.fail()) {
            std::cin.clear();            // limpia el estado de error
            std::cin.ignore(1000, '\n'); // descarta el buffer
            std::cout << "Dato invalido, ingrese un numero entero." << std::endl;
        }
        else {
            std::cin.ignore(1000, '\n'); // limpia el \n restante
            return valor;
        }
    }
}

std::string pedirTexto(const std::string& mensaje) {
    std::string valor;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, valor);
        if (!valor.empty()) return valor;
        std::cout << "El campo no puede estar vacio." << std::endl;
    }
}