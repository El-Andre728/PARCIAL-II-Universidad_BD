#include "Curso_control.h"
#include "Curso_repo.h"
#include "Curso_vista.h"
#include <iostream>

void CursoControl::listar(PGconn* conn) {
    CursoVista::mostrarLista(CursoRepo::listar(conn));
}

void CursoControl::insertar(PGconn* conn) {
    Curso c = CursoVista::pedirDatos();
    if (CursoRepo::insertar(conn, c))
        std::cout << "Curso registrado correctamente." << std::endl;
    else
        std::cout << "No se pudo registrar el curso." << std::endl;
}

void CursoControl::actualizar(PGconn* conn) {
    CursoVista::mostrarLista(CursoRepo::listar(conn));
    Curso c;
    c.id = CursoVista::pedirId();
    std::cout << "Ingrese los nuevos datos:" << std::endl;
    Curso nuevos = CursoVista::pedirDatos();
    nuevos.id = c.id;
    if (CursoRepo::actualizar(conn, nuevos))
        std::cout << "Curso actualizado correctamente." << std::endl;
    else
        std::cout << "No se pudo actualizar el curso." << std::endl;
}

void CursoControl::eliminar(PGconn* conn) {
    CursoVista::mostrarLista(CursoRepo::listar(conn));
    int id = CursoVista::pedirId();
    if (CursoRepo::eliminar(conn, id))
        std::cout << "Curso eliminado correctamente." << std::endl;
}