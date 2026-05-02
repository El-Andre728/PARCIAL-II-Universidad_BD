#include "alumno_vista.h"
#include "utiles.h"
#include <iostream>
#include <iomanip>  // para setw() que formatea columnas con ancho fijo

void AlumnoVista::mostrarLista(const std::vector<Alumno>& lista) {

    if (lista.empty()) {
        std::cout << "No hay alumnos registrados." << std::endl;
        return;
    }

    // Encabezado de la tabla con anchos fijos para que se vea alineado
    // setw(n) reserva n caracteres para el siguiente valor
    // left alinea el texto a la izquierda dentro de ese espacio
    std::cout << std::endl;
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(20) << "Nombres"
        << std::setw(20) << "Apellidos"
        << std::setw(15) << "Carnet"
        << std::setw(30) << "Cursos"
        << std::setw(15) << "Seccion"
        << std::endl;

    // Linea separadora: string(n, '-') crea un string de n guiones
    std::cout << std::string(105, '-') << std::endl;

    // Itera sobre el vector e imprime cada alumno en una fila
    for (const Alumno& a : lista) {
        std::cout << std::left
            << std::setw(5) << a.id
            << std::setw(20) << a.nombres
            << std::setw(20) << a.apellidos
            << std::setw(15) << a.carnet
            << std::setw(30) << a.cursos
            << std::setw(15) << a.seccion
            << std::endl;
    }

    std::cout << std::endl;
}

Alumno AlumnoVista::pedirDatos() {
    Alumno a;

    // a.id no se pide porque PostgreSQL lo genera automaticamente (SERIAL)
    a.nombres = pedirTexto("Nombres   : ");
    a.apellidos = pedirTexto("Apellidos : ");
    a.carnet = pedirTexto("Carnet    : ");

    return a;  // devuelve el struct lleno para que el controller lo use
}

int AlumnoVista::pedirId() {
    return pedirEntero("Ingrese el ID del alumno: ");
}
