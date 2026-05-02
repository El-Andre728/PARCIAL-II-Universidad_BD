#include "AlumnoCurso_control.h"
#include "AlumnoCurso_repo.h"
#include "Alumno_repo.h"
#include "Curso_repo.h"
#include "AlumnoCurso_vista.h"
#include "Alumno_vista.h"
#include "Curso_vista.h"
#include <iostream>

void AlumnoCursoControl::listar(PGconn* conn) {
    AlumnoCursoVista::mostrarLista(AlumnoCursoRepo::listar(conn));
}

void AlumnoCursoControl::asignar(PGconn* conn) {
    // Mostramos alumnos y cursos disponibles para que el usuario
    // sepa que IDs puede ingresar
    std::cout << "=== Alumnos disponibles ===" << std::endl;
    AlumnoVista::mostrarLista(AlumnoRepo::listar(conn));

    std::cout << "=== Cursos disponibles ===" << std::endl;
    CursoVista::mostrarLista(CursoRepo::listar(conn));

    int alumno_id, curso_id;
    AlumnoCursoVista::pedirAsignacion(alumno_id, curso_id);

    if (AlumnoCursoRepo::asignar(conn, alumno_id, curso_id))
        std::cout << "Curso asignado correctamente." << std::endl;
    else
        std::cout << "No se pudo realizar la asignacion." << std::endl;
}

void AlumnoCursoControl::eliminar(PGconn* conn) {
    AlumnoCursoVista::mostrarLista(AlumnoCursoRepo::listar(conn));
    int id = AlumnoCursoVista::pedirId();

    if (AlumnoCursoRepo::eliminar(conn, id))
        std::cout << "Asignacion eliminada correctamente." << std::endl;
    else
        std::cout << "No se pudo eliminar la asignacion." << std::endl;
}