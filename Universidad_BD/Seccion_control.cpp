#include "Seccion_control.h"
#include "Seccion_repo.h"
#include "Seccion_vista.h"
#include <iostream>

void SeccionControl::listar(PGconn* conn) {
    SeccionVista::mostrarLista(SeccionRepo::listar(conn));
}

void SeccionControl::insertar(PGconn* conn) {
    Seccion s = SeccionVista::pedirDatos();
    if (SeccionRepo::insertar(conn, s))
        std::cout << "Seccion registrada correctamente." << std::endl;
    else
        std::cout << "No se pudo registrar la seccion." << std::endl;
}

void SeccionControl::actualizar(PGconn* conn) {
    SeccionVista::mostrarLista(SeccionRepo::listar(conn));
    Seccion s;
    s.id = SeccionVista::pedirId();
    std::cout << "Ingrese los nuevos datos:" << std::endl;
    Seccion nuevos = SeccionVista::pedirDatos();
    nuevos.id = s.id;
    if (SeccionRepo::actualizar(conn, nuevos))
        std::cout << "Seccion actualizada correctamente." << std::endl;
    else
        std::cout << "No se pudo actualizar la seccion." << std::endl;
}

void SeccionControl::eliminar(PGconn* conn) {
    SeccionVista::mostrarLista(SeccionRepo::listar(conn));
    int id = SeccionVista::pedirId();
    if (SeccionRepo::eliminar(conn, id))
        std::cout << "Seccion eliminada correctamente." << std::endl;
}