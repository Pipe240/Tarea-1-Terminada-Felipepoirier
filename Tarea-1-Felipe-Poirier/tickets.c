#include "tdas/list.h"
#include "tdas/extra.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define DESC_MAX 256 //tamaño maximo fijo 

//prioridades
typedef enum {
  PRIO_ALTO = 0,
  PRIO_MEDIO = 1,
  PRIO_BAJO = 2
} Prioridad;
//estructura de el ticket
typedef struct {
  int id;
  char desc[DESC_MAX];
  Prioridad prio;
  time_t creado;
} Ticket;

//Menu principal
static void mostrarMenu(void) {
  limpiarPantalla();
  puts("========================================");
  puts("   Sistema de Gestion de Tickets");
  puts("========================================");
  puts("1) Registrar ticket (ID, descripcion)");
  puts("2) Asignar prioridad a ticket (ID, prioridad)");
  puts("3) Mostrar lista de tickets pendientes");
  puts("4) Procesar siguiente ticket");
  puts("5) Buscar ticket por ID y mostrar detalles");
  puts("6) Salir");
}



//Prototipos de operaciones
static void registrar_ticket(List *alto, List *medio, List *bajo);
static void asignar_prioridad(List *alto, List *medio, List *bajo);
static void mostrar_pendientes(List *alto, List *medio, List *bajo);
static void procesar_siguiente(List *alto, List *medio, List *bajo);
static void buscar_por_id(List *alto, List *medio, List *bajo);

static void limpiar_stdin(void); //este es prototipo de helper

//Helpers
static const char* str_prioridad(Prioridad p){
  return (p==PRIO_ALTO) ? "Alto" : (p==PRIO_MEDIO) ? "Medio" : "Bajo";
}

static void formatear_hora(time_t t, char *buf, size_t n){
  struct tm *tm_info = localtime(&t);
  if (tm_info) strftime(buf, n, "%Y-%m-%d %H:%M:%S", tm_info);
  else snprintf(buf, n, "-");
}
//imprime un ticket y en sola una linea
static void imprimir_ticket(const Ticket* t){
  char when[32];
  formatear_hora(t->creado, when, sizeof(when));
  printf("ID:%d | %s | Prio:%s | %s\n", t->id, when, str_prioridad(t->prio), t->desc);
}
//recorre y devuelve el ticket con el id indicado o NULL
static Ticket* buscar_en_lista_por_id(List *lst, int id){
  for (Ticket *t = list_first(lst); t; t = list_next(lst))
    if (t->id == id) return t;
  return NULL;
}
//quita el salto de linea final si viene de fgets
static void quitar_newline(char *s){
  size_t n = strlen(s);
  if (n && s[n-1]=='\n') s[n-1]=0;
}
//Lee la prioridad como "Alto", "Medio" o "Bajo"
static int leer_prioridad(Prioridad *out){
  char buf[16];
  printf("Nueva prioridad (Alto/Medio/Bajo): ");
  if (!fgets(buf, sizeof(buf), stdin)) return 0;
  quitar_newline(buf);
  for (char *p=buf; *p; ++p) *p=(char)tolower((unsigned char)*p);
  if (strcmp(buf,"alto")==0)  { *out=PRIO_ALTO;  return 1; }
  if (strcmp(buf,"medio")==0) { *out=PRIO_MEDIO; return 1; }
  if (strcmp(buf,"bajo")==0)  { *out=PRIO_BAJO;  return 1; }
  return 0;
}
//Revisa si hay duplicados
static int existe_id(List *alto, List *medio, List *bajo, int id){
  if (buscar_en_lista_por_id(alto, id))  return 1;
  if (buscar_en_lista_por_id(medio, id)) return 1;
  if (buscar_en_lista_por_id(bajo, id))  return 1;
  return 0;
}
//saca un ticket por ID y mantiene orden 
static Ticket* extraer_por_id(List *lst, int id){
  List *tmp = list_create();
  Ticket *found = NULL, *x;
  while ((x = (Ticket*)list_popFront(lst)) != NULL){
    if (!found && x->id == id) found = x;
    else list_pushBack(tmp, x);
  }
  while ((x = (Ticket*)list_popFront(tmp)) != NULL) list_pushBack(lst, x);
  list_clean(tmp); //Lo destruimos ya que es una lista temporal
  return found;
}

static void limpiar_stdin(void){
  int c; while ((c = getchar()) != '\n' && c != EOF);
}



//MAIN
int main(void) {
  List *cola_alto  = list_create();
  List *cola_medio = list_create();
  List *cola_bajo  = list_create();

  char opcion;
  do {
    mostrarMenu();
    printf("Ingrese su opcion: ");
    if (scanf(" %c", &opcion) != 1) opcion = '6';
        limpiar_stdin();

    switch (opcion) {
      case '1': registrar_ticket(cola_alto, cola_medio, cola_bajo); break;
      case '2': asignar_prioridad(cola_alto, cola_medio, cola_bajo); break;
      case '3': mostrar_pendientes(cola_alto, cola_medio, cola_bajo); break;
      case '4': procesar_siguiente(cola_alto, cola_medio, cola_bajo); break;
      case '5': buscar_por_id(cola_alto, cola_medio, cola_bajo); break;
      case '6': puts("Saliendo..."); break;
      default:  puts("Opcion no valida.");
    }
    presioneTeclaParaContinuar();
  } while (opcion != '6');
  //importatne limpiar la memoria tras terminar
  list_clean(cola_alto);
  list_clean(cola_medio);
  list_clean(cola_bajo);
  return 0;
}


// Implementar operaciones

//La primera operacion registra la prioridad incial siempre como Bajo mas la hora 
static void registrar_ticket(List *alto, List *medio, List *bajo) {
  (void)alto; (void)medio;

  Ticket *t = (Ticket*)malloc(sizeof(Ticket));
  if (!t) { puts("Error: sin memoria."); return; }

  printf("ID: ");
  if (scanf("%d", &t->id) != 1) {
    puts("ID invalido.");
    free(t);
    limpiar_stdin();
    return;
  }
  limpiar_stdin(); 
//revisa si uno va a ingresar un ID que ya existe
  if (existe_id(alto, medio, bajo, t->id)) {
  puts("Error: ya existe un ticket con ese ID.");
  free(t);
  return;
  }

  printf("Descripcion: ");
  if (!fgets(t->desc, DESC_MAX, stdin)) {
    puts("Error leyendo descripcion.");
    free(t);
    return;
  }
  size_t n = strlen(t->desc);
  if (n && t->desc[n-1] == '\n') t->desc[n-1] = '\0';

  t->prio   = PRIO_BAJO;
  t->creado = time(NULL);

  list_pushBack(bajo, t);
  puts("Ticket registrado con prioridad BAJO.");
}


//La segunda operacion asigna otra prioridad a un ticket ya existente y siempre mantiene el orden FIFO
static void asignar_prioridad(List *alto, List *medio, List *bajo) {
  int id;
  printf("ID del ticket: ");
  if (scanf("%d", &id) != 1){ puts("ID invalido."); limpiar_stdin(); return; }
  limpiar_stdin();

  
  Ticket *ref = buscar_en_lista_por_id(alto, id);
  if (!ref) ref = buscar_en_lista_por_id(medio, id);
  if (!ref) ref = buscar_en_lista_por_id(bajo, id);
  if (!ref){ puts("No existe un ticket con ese ID."); return; }

  Prioridad nueva;
  if (!leer_prioridad(&nueva)){ puts("Prioridad invalida."); return; }

  if (nueva == ref->prio){ puts("El ticket ya tiene esa prioridad. Sin cambios."); return; }

  
  Ticket *t = extraer_por_id(alto, id);
  if (!t) t = extraer_por_id(medio, id);
  if (!t) t = extraer_por_id(bajo, id);

  if (!t){ puts("No se pudo mover el ticket."); return; }

  t->prio = nueva;
  if (nueva == PRIO_ALTO) list_pushBack(alto, t);
  else if (nueva == PRIO_MEDIO) list_pushBack(medio, t);
  else list_pushBack(bajo, t);

  puts("Prioridad actualizada.");
}


//La tercera operacion muestra los tickes pendientes en orden de prioridad y FIFO
static void mostrar_pendientes(List *alto, List *medio, List *bajo) {
  int total = 0;
  Ticket *it;

  puts("---- Tickets pendientes ----");

  puts("[ALTO]");
  for (it = list_first(alto); it; it = list_next(alto)) { imprimir_ticket(it); total++; }

  puts("[MEDIO]");
  for (it = list_first(medio); it; it = list_next(medio)) { imprimir_ticket(it); total++; }

  puts("[BAJO]");
  for (it = list_first(bajo); it; it = list_next(bajo)) { imprimir_ticket(it); total++; }

  if (total == 0) puts("No hay tickets pendientes.");
}


//La cuarta operacion procesa el siguiente ticket en orden de prioridad y FIFO
static void procesar_siguiente(List *alto, List *medio, List *bajo) {
  Ticket *t = NULL;

  if (list_first(alto)) {
    t = (Ticket*)list_popFront(alto);
  } else if (list_first(medio)) {
    t = (Ticket*)list_popFront(medio);
  } else if (list_first(bajo)) {
    t = (Ticket*)list_popFront(bajo);
  }

  if (!t) {
    puts("No hay tickets pendientes.");
    return;
  }

  puts("Procesando ticket:");
  imprimir_ticket(t);
  free(t); // siempre liberar despues de procesar
}


//La quinta operacion busca un ticket por su ID y muestra sus detalles
static void buscar_por_id(List *alto, List *medio, List *bajo) {
  int id;
  printf("Ingrese ID a buscar: ");
  if (scanf("%d", &id) != 1){ puts("ID invalido."); limpiar_stdin(); return; }
  limpiar_stdin();

  Ticket *t = NULL;
  if (!t) t = buscar_en_lista_por_id(alto, id);
  if (!t) t = buscar_en_lista_por_id(medio, id);
  if (!t) t = buscar_en_lista_por_id(bajo, id);

  if (t) {
    puts("Ticket encontrado:");
    imprimir_ticket(t);
  } else {
    puts("No existe un ticket con ese ID.");
  }
}
