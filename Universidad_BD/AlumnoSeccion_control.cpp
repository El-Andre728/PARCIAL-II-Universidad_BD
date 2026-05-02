#include "AlumnoSeccion_control.h"
#include "AlumnoSeccion_repo.h"
#include "Alumno_repo.h"
#include "Seccion_repo.h"
#include "AlumnoSeccion_vista.h"
#include "Alumno_vista.h"
#include "Seccion_vista.h"
#include <iostream>

void AlumnoSeccionControl::listar(PGconn* conn) {
    AlumnoSeccionVista::mostrarLista(AlumnoSeccionRepo::listar(conn));
}

void AlumnoSeccionControl::asignar(PGconn* conn) {
    // Mostramos alumnos y secciones disponibles para que el usuario
    // sepa que IDs puede ingresar
    std::cout << "=== Alumnos disponibles ===" << std::endl;
    AlumnoVista::mostrarLista(AlumnoRepo::listar(conn));

    std::cout << "=== Secciones disponibles ===" << std::endl;
    SeccionVista::mostrarLista(SeccionRepo::listar(conn));

    int alumno_id, seccion_id;
    AlumnoSeccionVista::pedirSeccion(alumno_id, seccion_id);

    if (AlumnoSeccionRepo::asignar(conn, alumno_id, seccion_id))
        std::cout << "Seccion asignada correctamente." << std::endl;
    else
        std::cout << "No se pudo realizar la asignacion." << std::endl;
}

void AlumnoSeccionControl::eliminar(PGconn* conn) {
    AlumnoSeccionVista::mostrarLista(AlumnoSeccionRepo::listar(conn));
    int id = AlumnoSeccionVista::pedirId();

    if (AlumnoSeccionRepo::eliminar(conn, id))
        std::cout << "Seccion eliminada correctamente." << std::endl;
    else
        std::cout << "No se pudo eliminar la asignacion." << std::endl;
}

void AlumnoSeccionControl::modificar(PGconn* conn) {
    AlumnoSeccionVista::mostrarLista(AlumnoSeccionRepo::listar(conn));
    int id, seccion_id;
    AlumnoSeccionVista::pedirSeccion(id, seccion_id);
    
    if (AlumnoSeccionRepo::modificar(conn, id, seccion_id))
        std::cout << "Seccion modificada correctamente." << std::endl;
    else
        std::cout << "No se pudo modificar la seccion." << std::endl;
}