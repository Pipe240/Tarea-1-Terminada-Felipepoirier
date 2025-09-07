Sistema de Gestión de Tickets

Aplicación en C que administra tickets de soporte técnico usando colas por prioridad (Alto, Medio, Bajo).
Cada ticket tiene ID, descripción, prioridad y hora de registro.
El orden de atención es Alto → Medio → Bajo y, dentro de cada nivel, FIFO (orden de llegada).

Requisitos:
-Compilador C (GCC o equivalente).

Estructura del proyecto:
.
├─ tickets.c
└─ tdas/
   ├─ list.h
   ├─ list.c
   ├─ extra.h
   └─ extra.c

Los TDAs provienen del material del curso (Con algunas pequeñas alteraciones), mientras que la lógica de la aplicación (tickets.c) fue desarrollada para esta tarea.

Cómo compilar:

Windows (PowerShell):
gcc .\tdas\list.c .\tdas\extra.c .\tickets.c -std=c99 -Wall -Wextra -Wno-unused-result -o .\tickets.exe

Linux / macOS:
gcc tdas/list.c tdas/extra.c tickets.c -std=c99 -Wall -Wextra -Wno-unused-result -o tickets


Cómo ejecutar:

Windows: .\tickets.exe

Linux/macOS: ./tickets



Funcionalidades:

Registrar ticket (ID, descripción)

Crea el ticket con prioridad inicial: Bajo y hora actual.

Bloquea IDs duplicados.

Asignar prioridad a ticket (ID → Alto/Medio/Bajo)

Mueve el ticket entre colas manteniendo FIFO.

Mostrar lista de tickets pendientes

Orden: Alto → Medio → Bajo; FIFO dentro de cada cola.

Procesar siguiente ticket

Atiende y elimina el más urgente (y más antiguo en su nivel).

Buscar ticket por ID

Muestra ID, descripción, prioridad y hora. Si no existe, avisa.



Ejemplo de interacción
========================================
   Sistema de Gestion de Tickets
========================================
1) Registrar ticket (ID, descripcion)
2) Asignar prioridad a ticket (ID, prioridad)
3) Mostrar lista de tickets pendientes
4) Procesar siguiente ticket
5) Buscar ticket por ID y mostrar detalles
6) Salir

Ingrese su opcion: 1
ID: 10
Descripcion: no imprime
Ticket registrado con prioridad BAJO.

Ingrese su opcion: 2
ID del ticket: 10
Nueva prioridad (Alto/Medio/Bajo): Alto
Prioridad actualizada.

Ingrese su opcion: 3
---- Tickets pendientes ----
[ALTO]
ID:10 | 2025-09-07 02:07:26 | Prio:Alto | no imprime
[MEDIO]
[BAJO]

Ingrese su opcion: 4
Procesando ticket:
ID:10 | 2025-09-07 02:07:26 | Prio:Alto | no imprime



Qué funciona:
-Implementadas las 5 funcionalidades solicitadas.
-IDs duplicados bloqueados al registrar.

Limitaciones:
-Los datos están solo en memoria (no se guardan en archivo).

Notas de plataforma:
-Limpieza de pantalla: extra.c usa cls en Windows y clear en Linux/macOS.
-Si PowerShell dice que no encuentra tickets.exe, recompila usando -o .\tickets.exe y ejecuta desde la misma carpeta.