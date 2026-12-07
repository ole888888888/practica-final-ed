# practica-final-ed 
 
## Autores

- **Eva Luque Fuentes**
- **Manuel Delgado Cáliz**
- **Alejandro Pérez Demets**

Repositorio: [https://github.com/ole888888888/practica-final-ed](https://github.com/ole888888888/practica-final-ed)

--------------------------------------
1. QUÉ SE HA HECHO Y CÓMO SE HA HECHO
--------------------------------------
Se ha desarrollado un sistema orientado a objetos en C++ para la gestión 
de matrículas universitarias. El diseño se ha dividido en varias clases 
principales, cuyas responsabilidades y complejidades algorítmicas están 
detalladas mediante documentación Doxygen en los archivos de cabecera (.h).

A continuación se detalla cómo se ha implementado cada parte, haciendo 
referencia a los archivos de documentación:

* Clase 'Estudiante' (Documentada en Estudiante.h):
  Representa al alumnado. Tal y como se indica en la documentación de la 
  cabecera, se ha hecho uso de 'std::unordered_set' y 'std::unordered_map' 
  para almacenar las asignaturas y las notas, respectivamente, ya que no 
  hay interés en mantenerlas ordenadas y así se consigue una complejidad 
  de O(1) promedio en las búsquedas. Incluye métodos para matricular, 
  desmatricular y calcular la nota media de las asignaturas que tengan nota.

* Clase 'Asignatura' (Documentada en Asignatura.h):
  Almacena la información de las asignaturas (código, nombre, capacidad 
  y exámenes). Siguiendo la documentación del .h, para los exámenes se ha 
  utilizado un 'std::map' (convocatoria -> Fecha) porque no se esperan 
  muchos exámenes por asignatura y los tiempos logarítmicos son suficientes. 
  La comparación entre asignaturas se hace a través de su código único.

* Clase 'Fecha' y 'Tutoria' (Documentadas en Fecha.h y Tutoria.h):
  - 'Fecha' encapsula el manejo temporal, incluyendo la validación de años 
    bisiestos y días por mes, y permite comparar fechas (operadores <, >, ==).
  - 'Tutoria' agrupa la fecha, hora y despacho de una tutoría, y sobrecarga 
    el operador menor (<) para que pueda ser almacenada de forma ordenada.

* Clase 'Profesor' (Documentada en Profesor.h):
  Gestiona las asignaturas impartidas y las tutorías. Tal como se especifica 
  en su Doxygen, las asignaturas impartidas se guardan en un 'std::unordered_set' 
  y las tutorías en un 'std::set' (para mantenerlas ordenadas por fecha). 
  Incluye lógica para registrar y cambiar tutorías comprobando previamente 
  si existen.

* Clase 'SistemaMatriculas' (Documentada en SistemaMatriculas.h):
  Es el núcleo del programa. Gestiona las altas/bajas de estudiantes y 
  asignaturas. En su documentación Doxygen se destacan los siguientes 
  aspectos de implementación:
  - Almacena los estudiantes en un 'std::map<int, Estudiante>' (ordenados por ID).
  - Almacena las asignaturas y sus alumnos matriculados en un 
    'std::map<Asignatura, std::set<int>>'.
  - **Cola de espera:** Se ha implementado una cola de prioridad 
    ('std::priority_queue') encapsulada en la estructura privada 'Solicitud'. 
    Como se documenta en el .h, esta cola ordena a los estudiantes según su 
    nota media (de mayor a menor) y, en caso de empate, por su ID.
  - **Gestión de plazas:** Métodos como 'matricular' y 'desmatricular' 
    interactúan con la cola de espera. Si una asignatura se llena, el alumno 
    va a la cola. Si alguien se da de baja, el método privado 'admitirEstudiantes' 
    (documentado en el .h) se encarga de admitir al siguiente estudiante que 
    esté esperando y cumpla los requisitos.
  - **Estadísticas:** Se calculan iterando sobre los alumnos matriculados 
    en una asignatura, calculando la media, máxima, mínima y número de aprobados.

* Flujo del programa (main.cpp):
  Se ha implementado un menú interactivo por consola dividido por fases 
  (altas, creación de asignaturas, matriculación, bajas, estadísticas, etc.). 
  En el main se incluyen pruebas específicas solicitadas en el enunciado, como 
  intentar matricular a un alumno ya matriculado o consultar información inexistente, 
  demostrando que el sistema maneja estos casos de forma robusta sin romperse.

--------------------------------------
2. PARTES DE CADA MIEMBRO
--------------------------------------
Los integrantes del grupo hemos ido rellenando la práctica conforme encontrábamos tiempo, por esa razón no hemos asignado trabajos fijos a los integrantes sino que cada uno ha ido añadiento conforme lo consideraba oportuno.

--------------------------------------
3. FALLOS DETECTADOS
--------------------------------------
Actualmente todos los métodos pasan las pruebas satisfactoriamente. 
No se ha detectado ningún fallo.

--------------------------------------
4. USO DE COMPILACIÓN
--------------------------------------
Para hacer el ejecutable y todos los ficheros objeto dentro de sus respectivas subcarpetas: make 
Para hacer solo los subdirectorios del ejecutable y de los ficheros objeto: make dirs
Para ejecutar el ejecutable: make run
Para borrar los ficheros objeto y el ejecutable con sus respectivos directorios: make clean
Para crear la documentación doxygen, desde el directorio padre: doxygen doc/Doxyfile

5. USO DE LLM
--------------------------------------
Se ha utilizado un Modelo de Lenguaje (LLM) de forma puntual durante el desarrollo 
de la práctica, justificándose en los siguientes aspectos:

a. Resolución de dudas técnicas y de la librería estándar:

   - Manejo del buffer de entrada en C++ (uso de std::cin, getline y std::ws).
   - Consultas sobre el funcionamiento de tipos de datos de la STL.
   - Comprensión de la biblioteca <ctime> para la obtención de la fecha actual 
     del sistema en el constructor de la clase Fecha.

b. Redacción y estructuración de este README:

   El LLM no ha generado el contenido técnico desde cero, sino que se ha utilizado 
   como herramienta de apoyo para maquetar, ordenar y redactar de forma más formal 
   la información a partir de los comentarios Doxygen que nosotros mismos escribimos 
   previamente en los archivos de cabecera (.h).
   Es decir, se le proporcionó nuestra propia documentación interna (explicaciones 
   de las clases, complejidades y tipos de contenedores usados) y la IA ayudó a 
   estructurarla para el README. 

*Nota final:* El diseño de la arquitectura del software, las decisiones de 
implementación y los comentarios Doxygen son 100% originales del equipo.
