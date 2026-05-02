#pragma once
#include <vector>
#include "Alumno_Seccion.h"

class AlumnoSeccionVista {
public:
	static void mostrarLista(const std::vector<AlumnoSeccion>& Lista);
		
	//Pide al usuario que elija un alumno_id y seccion_id
	static void pedirSeccion(int& alumno_id, int& seccion_id);
	static int pedirId();
};