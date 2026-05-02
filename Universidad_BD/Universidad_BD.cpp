#include <iostream>
#include "conexion.h"
#include "Menus.h"

int main() {
    PGconn* conn = Conexion::conectar();

    if (conn == nullptr) {
        std::cerr << "No se pudo conectar. Saliendo." << std::endl;
        return 1;
    }

    Menu::menuPrincipal(conn);

    Conexion::cerrar(conn);
    return 0;
}