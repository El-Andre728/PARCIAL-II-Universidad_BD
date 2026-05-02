#include "AlumnoSeccion_vista.h"
#include "utiles.h"
#include <iostream>
#include <iomanip>

void AlumnoSeccionVista::mostrarLista(const std::vector<AlumnoSeccion>& lista) {
	if (lista.empty()) {
		std::cout << "No hay secciones registradas. " << std::endl;
		return;
	}

	std::cout << std::endl;
	std::cout << std::left
		<< std::setw(5) << "ID"
		<< std::setw(30) << "Alumno"
		<< std::setw(30) << "Seccion"
		<< std::endl;
	std::cout << std::string(65, '-') << std::endl;

	for (const AlumnoSeccion& as : lista) {
		std::cout << std::left
			<< std::setw(5) << as.id
			<< std::setw(30) << as.alumno_nombre
			<< std::setw(30) << as.seccion_nombre
			<< std::endl;
	}
	std::cout << std::endl;
}

void AlumnoSeccionVista::pedirSeccion(int& alumno_id, int& seccion_id) {
	//Los parametros son referencias, el controlador pasa dos variables 
	//La funcion los llena directamente sin necesidad de devolver nada

	alumno_id = pedirEntero("ID del alumno   : ");
	seccion_id = pedirEntero("ID de la seccion: ");

}

int AlumnoSeccionVista::pedirId() {
	return pedirEntero("Ingrese el ID de la asignacion: ");
}