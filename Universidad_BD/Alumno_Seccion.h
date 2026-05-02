#pragma once
#include <string>

struct AlumnoSeccion{
	int id;
	int alumno_id;
	int seccion_id;
	// Estos campos son solo para mostrar en pantalla,
	// vienen del JOIN con alumnos y sus secciones
	std::string alumno_nombre;
	std::string seccion_nombre;
};