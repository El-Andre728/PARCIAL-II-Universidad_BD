
CREATE TABLE alumnos (
    id SERIAL PRIMARY KEY,
    nombres VARCHAR(100) NOT NULL,
    apellidos VARCHAR(100) NOT NULL,
    carnet VARCHAR(20) UNIQUE NOT NULL
);

CREATE TABLE cursos (
    id SERIAL PRIMARY KEY,
    nombre VARCHAR(100) NOT NULL,
    codigo VARCHAR(20) UNIQUE NOT NULL
);

CREATE TABLE secciones (
    id SERIAL PRIMARY KEY,
    nombre VARCHAR(50) NOT NULL,
    jornada VARCHAR(50) NOT NULL
);

CREATE TABLE alumnos_cursos (
    id SERIAL PRIMARY KEY,
    alumno_id INT REFERENCES alumnos(id),
    curso_id INT REFERENCES cursos(id),
    UNIQUE(alumno_id, curso_id)
);

CREATE TABLE alumnos_seccion (
    id SERIAL PRIMARY KEY,
    alumno_id INT REFERENCES alumnos(id) UNIQUE,
    seccion_id INT REFERENCES secciones(id)
);
