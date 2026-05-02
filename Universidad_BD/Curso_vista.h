#pragma once
#include <vector>
#include "curso.h"

class CursoVista {
public:
    static void mostrarLista(const std::vector<Curso>& lista);
    static Curso pedirDatos();
    static int pedirId();
};