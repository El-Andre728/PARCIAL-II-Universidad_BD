#pragma once
#include <vector>
#include "Seccion.h"

class SeccionVista {
public:
    static void mostrarLista(const std::vector<Seccion>& lista);
    static Seccion pedirDatos();
    static int pedirId();
};