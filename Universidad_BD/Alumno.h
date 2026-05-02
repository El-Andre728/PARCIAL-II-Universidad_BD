#pragma once
#include <string>

struct Alumno 
{
	int id;
	std::string nombres;
	std::string apellidos;
	std::string carnet;

	//No son parte de la tabla alumnos directamente
	//Vienen del JOIN con cursos y secciones en el listado
	std::string cursos;
	std::string seccion;
};
