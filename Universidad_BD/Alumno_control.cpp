#include "Alumno_control.h"
#include "Alumno_repo.h"
#include "Alumno_vista.h"
#include <iostream>

void AlumnoControl::listar(PGconn* conn) {
    // Pide al repository todos los alumnos
    // y se los pasa directo a la view para mostrarlos
    std::vector<Alumno> lista = AlumnoRepo::listar(conn);
    AlumnoVista::mostrarLista(lista);
}

void AlumnoControl::insertar(PGconn* conn) {
    // La view pide los datos al usuario y devuelve un struct Alumno lleno
    Alumno a = AlumnoVista::pedirDatos();

    // El repository intenta insertar y devuelve true o false
    if (AlumnoRepo::insertar(conn, a)) {
        std::cout << "Alumno registrado correctamente." << std::endl;
    }
    else {
        std::cout << "No se pudo registrar el alumno." << std::endl;
    }
}

void AlumnoControl::actualizar(PGconn* conn) {
    // Primero mostramos la lista para que el usuario sepa que IDs existen
    std::vector<Alumno> lista = AlumnoRepo::listar(conn);
    AlumnoVista::mostrarLista(lista);

    // Pedimos el ID del alumno a modificar
    Alumno a;
    a.id = AlumnoVista::pedirId();

    // Ahora pedimos los nuevos datos
    std::cout << "Ingrese los nuevos datos:" << std::endl;
    Alumno nuevos = AlumnoVista::pedirDatos();

    // Asignamos el id original al struct con los nuevos datos
    // para que el UPDATE sepa que fila modificar
    nuevos.id = a.id;

    if (AlumnoRepo::actualizar(conn, nuevos)) {
        std::cout << "Alumno actualizado correctamente." << std::endl;
    }
    else {
        std::cout << "No se pudo actualizar el alumno." << std::endl;
    }
}

void AlumnoControl::eliminar(PGconn* conn) {
    // Mostramos lista para que el usuario vea los IDs disponibles
    std::vector<Alumno> lista = AlumnoRepo::listar(conn);
    AlumnoVista::mostrarLista(lista);

    int id = AlumnoVista::pedirId();

    if (AlumnoRepo::eliminar(conn, id)) {
        std::cout << "Alumno eliminado correctamente." << std::endl;
    }
    else {
        std::cout << "No se pudo eliminar el alumno." << std::endl;
    }
}