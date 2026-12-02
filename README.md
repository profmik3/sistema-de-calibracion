# sistema-de-calibracion
Prototipo de sistema de gestión para empresas dedicadas a calibraciones.
Sistema de Gestión de Calibraciones

Sistema de consola en C++ para gestionar el flujo de trabajo de un laboratorio de calibración de instrumentos: desde el presupuesto y el ingreso del instrumento hasta el resultado de la calibración y la facturación.

Proyecto grupal de la materia Laboratorio de Computación II — Tecnicatura Universitaria en Programación, UTN FRGP (2026).

 
Funcionalidades
Clientes: alta y gestión de empresas (razón social, CUIT, dirección, teléfono y email).
Instrumentos: registro de los instrumentos de cada cliente, con su tipo y la magnitud que miden (presión, temperatura, etc.).
Órdenes de trabajo: núcleo del sistema. Cada ingreso genera una orden vinculada al cliente, con fechas de ingreso y cierre, administrativo que la dio de alta, técnico asignado e importe presupuestado (tomado automáticamente del precio del tipo de instrumento).
Facturación: emisión y anulación de facturas vinculadas a la orden y al cliente.
Personal: gestión de técnicos y administrativos por legajo.
 
Reglas de negocio que valida el sistema:

Solo se calibran órdenes aprobadas por el cliente.
Al finalizar, el técnico registra el resultado: apto o fuera de servicio.
Solo se facturan órdenes finalizadas, una única vez, sea cual sea el resultado (el trabajo se realizó igual).
Si se anula una factura, la orden vuelve a Finalizada para poder facturarse de nuevo.
Arquitectura

El código está organizado en 4 capas con responsabilidades separadas:

Capa	Responsabilidad	Ejemplos
Entidades	Clases de dominio puras: atributos privados, constructores, getters y setters. No acceden al disco ni al usuario.	Cliente, Instrumento, OrdenDeTrabajo, Factura, Empleado, Fecha, Direccion
Archivos	Persistencia en archivos binarios .dat con registros de tamaño fijo (fopen, fread, fwrite, fseek).	ClienteArchivo, OrdenDeTrabajoArchivo
Managers	Lógica de negocio: valida las reglas del laboratorio y coordina la carga de datos con la capa de archivos.	OrdenesDeTrabajoManager, FacturasManager
Menús	Interfaz de consola. Heredan de una clase base Menu y derivan cada opción al manager correspondiente.	ClientesMenu, FacturasMenu

Los estados de las órdenes y las magnitudes de los instrumentos se modelan con enum y se guardan en disco como enteros.

Salidas del sistema

Listados

Clientes (orden alfabético por razón social)
Instrumentos (agrupados por tipo) y tipos de instrumento (orden alfabético)
Órdenes de trabajo (por fecha de ingreso) y facturas (por fecha de emisión)
Empleados (por legajo)

Consultas

Instrumentos: por ID o por tipo.
Órdenes de trabajo: por cliente, estado, técnico asignado o rango de fechas.
Facturas: por cliente o rango de fechas.

Informes (todos por rango de fechas)

Instrumentos calibrados por mes.
Órdenes cerradas por cada técnico.
Resultados de calibración: aptos vs. rechazados.
Facturación del período (cantidad de facturas e importe total).
Presupuestos aceptados vs. rechazados vs. pendientes.
Tecnologías y conceptos aplicados


## Cómo compilarlo y ejecutarlo

Requisitos: compilador de C++ con soporte para C++17 (g++ / MinGW).
El programa está pensado para Windows (usa `cls` y `pause` en la consola).

**Con g++ (desde la carpeta del proyecto):**

```bash
g++ -std=c++17 -o calibraciones.exe *.cpp
calibraciones.exe
```

**Con CodeBlocks o ZinjaI:** crear un proyecto de consola, agregar todos los archivos `.cpp` y `.h`, y compilar con C++17.

Los datos se guardan en archivos `.dat` (`clientes.dat`, `ordenes.dat`, `facturas.dat`, etc.), que el programa crea automáticamente en la carpeta desde donde se ejecuta.

## Autor

**Néstor Camiolo** — [LinkedIn](https://www.linkedin.com/in/nestorcamiolo94) · [GitHub](https://github.com/profmik3)
C++ · programación orientada a objetos (encapsulamiento, herencia, composición)
Persistencia en archivos binarios con acceso directo
Enumeraciones para estados y magnitudes
Arquitectura en capas
