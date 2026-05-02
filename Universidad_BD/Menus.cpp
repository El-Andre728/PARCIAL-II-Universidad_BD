#pragma once
#include "Menus.h"
#include "Alumno_control.h"
#include "Curso_control.h"
#include "Seccion_control.h"
#include "AlumnoCurso_control.h"
#include "AlumnoSeccion_control.h"
#include "utiles.h"
#include <iostream>

void Menu::menuPrincipal(PGconn* conn) {
    int op;
    do {
        std::cout << "==== Sistema Universidad ====" << std::endl;
        std::cout << "1. Alumnos" << std::endl;
        std::cout << "2. Cursos" << std::endl;
        std::cout << "3. Secciones" << std::endl;
        std::cout << "4. ALumnos - Cursos" << std::endl;
        std::cout << "5. Alumnos - Seccion" << std::endl;
        std::cout << "6. Salir" << std::endl;
        op = pedirEntero("Seleccione una opcion: ");

        switch (op) {
        case 1:
            Menu::menuAlumnos(conn);
            break;
        case 2:
            Menu::menuCursos(conn);
            break;
        case 3:
            Menu::menuSecciones(conn);
            break;
        case 4:
            Menu::menuAlumnosCursos(conn);
            break;
        case 5:
            Menu::menuAlumnosSeccion(conn);
            break;
        case 6: break;
        default: std::cout << "Ingrese una opcion valida" << std::endl;
        }
    } while (op != 6);
}

void Menu::menuAlumnos(PGconn* conn) {
    int op;
    do {
        std::cout << "==== Menu Alumnos ====" << std::endl;
        std::cout << "1. Listar" << std::endl;
        std::cout << "2. Grabar" << std::endl;
        std::cout << "3. Modificar" << std::endl;
        std::cout << "4. Eliminar" << std::endl;
        std::cout << "5. Regresar" << std::endl;

        op = pedirEntero("Seleccione una opcion: ");
        switch (op) {
        case 1:
            AlumnoControl::listar(conn);
            break;
        case 2:
            AlumnoControl::insertar(conn);
            break;
        case 3:
            AlumnoControl::actualizar(conn);
            break;
        case 4:
            AlumnoControl::eliminar(conn);
            break;
        case 5: break; //Nos regresa al menu principal
        default: std::cout << "Ingrese una opcion valida" << std::endl;
        }
    } while (op != 5);
}

void Menu::menuCursos(PGconn* conn) {
    int op;
    do {
        std::cout << "==== Menu Cursos ====" << std::endl;
        std::cout << "1. Listar" << std::endl;
        std::cout << "2. Grabar" << std::endl;
        std::cout << "3. Modificar" << std::endl;
        std::cout << "4. Eliminar" << std::endl;
        std::cout << "5. Regresar" << std::endl;

        op = pedirEntero("Seleccione una opcion: ");
        switch (op) {
        case 1:
            CursoControl::listar(conn);
            break;
        case 2:
            CursoControl::insertar(conn);
            break;
        case 3:
            CursoControl::actualizar(conn);
            break;
        case 4:
            CursoControl::eliminar(conn);
            break;
        case 5: break; //Nos regresa al menu principal
        default: std::cout << "Ingrese una opcion valida" << std::endl;
        }
    } while (op != 5);
}

void Menu::menuSecciones(PGconn* conn) {
    int op;
    do {
        std::cout << "==== Menu Secciones ====" << std::endl;
        std::cout << "1. Listar" << std::endl;
        std::cout << "2. Grabar" << std::endl;
        std::cout << "3. Modificar" << std::endl;
        std::cout << "4. Eliminar" << std::endl;
        std::cout << "5. Regresar" << std::endl;

        op = pedirEntero("Seleccione una opcion: ");
        switch (op) {
        case 1:
            SeccionControl::listar(conn);
            break;
        case 2:
            SeccionControl::insertar(conn);
            break;
        case 3:
            SeccionControl::actualizar(conn);
            break;
        case 4:
            SeccionControl::eliminar(conn);
            break;
        case 5: break; //Nos regresa al menu principal
        default: std::cout << "Ingrese una opcion valida" << std::endl;
        }
    } while (op != 5);
}

void Menu::menuAlumnosCursos(PGconn* conn) {
    int op;
    do {
        std::cout << "==== Menu Alumnos - Cursos ====" << std::endl;
        std::cout << "1. Listar" << std::endl;
        std::cout << "2. Grabar" << std::endl;
        std::cout << "3. Eliminar" << std::endl;
        std::cout << "4. Regresar" << std::endl;

        op = pedirEntero("Seleccione una opcion: ");
        switch (op) {
        case 1:
            AlumnoCursoControl::listar(conn);
            break;
        case 2:
            AlumnoCursoControl::asignar(conn);
            break;
        case 3:
            AlumnoCursoControl::eliminar(conn);
            break;
        case 4: break; //Nos regresa al menu principal
        default: std::cout << "Ingrese una opcion valida" << std::endl;
        }
    } while (op != 4);
}

void Menu::menuAlumnosSeccion(PGconn* conn) {
    int op;
    do {
        std::cout << "==== Menu Alumnos - Seccion ====" << std::endl;
        std::cout << "1. Listar" << std::endl;
        std::cout << "2. Grabar" << std::endl;
        std::cout << "3. Modificar" << std::endl;
        std::cout << "4. Eliminar" << std::endl;
        std::cout << "5. Regresar" << std::endl;

        op = pedirEntero("Seleccione una opcion: ");
        switch (op) {
        case 1:
            AlumnoSeccionControl::listar(conn);
            break;
        case 2:
            AlumnoSeccionControl::asignar(conn);
            break;
        case 3:
            AlumnoSeccionControl::modificar(conn);
            break;
        case 4:
            AlumnoSeccionControl::eliminar(conn);
            break;
        case 5: break; //Nos regresa al menu principal
        default: std::cout << "Ingrese una opcion valida" << std::endl;
        }
    } while (op != 5);
}
