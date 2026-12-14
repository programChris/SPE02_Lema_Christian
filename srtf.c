#include <stdio.h>
#include <string.h>

#define MAX_PROC 10
#define MAX_NAME 16
#define MAX_GANTT 1000

typedef struct {
    char id[MAX_NAME];
    int inicio;
    int fin;
} TramoGantt;

int main(void) {
    int n;
    char nombre[MAX_PROC][MAX_NAME];
    int llegada[MAX_PROC];
    int rafaga[MAX_PROC];
    int restante[MAX_PROC];
    int fin[MAX_PROC];
    int respuesta[MAX_PROC];
    int iniciado[MAX_PROC];
    int completados_proc[MAX_PROC];

    TramoGantt gantt[MAX_GANTT];
    int num_tramos = 0;

    printf("Ingrese el numero de procesos (1 a 10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROC) {
        printf("Error: n debe ser un entero entre 1 y 10.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\nProceso %d:\n", i + 1);
        printf("  ID/Nombre (ej. P%d): ", i + 1);
        if (scanf("%15s", nombre[i]) != 1) {
            return 1;
        }

        printf("  Tiempo de llegada (TL >= 0): ");
        if (scanf("%d", &llegada[i]) != 1 || llegada[i] < 0) {
            printf("Error: llegada debe ser un entero no negativo.\n");
            return 1;
        }

        printf("  Rafaga de CPU (R >= 1): ");
        if (scanf("%d", &rafaga[i]) != 1 || rafaga[i] < 1) {
            printf("Error: rafaga debe ser un entero positivo.\n");
            return 1;
        }

        restante[i] = rafaga[i];
        fin[i] = 0;
        respuesta[i] = 0;
        iniciado[i] = 0;
        completados_proc[i] = 0;
    }

    int tiempo = 0;
    int completados = 0;

    while (completados < n) {
        int elegido = -1;

        for (int i = 0; i < n; i++) {
            if (!completados_proc[i] && llegada[i] <= tiempo && restante[i] > 0) {
                if (elegido == -1) {
                    elegido = i;
                } else {
                    if (restante[i] < restante[elegido]) {
                        elegido = i;
                    } else if (restante[i] == restante[elegido]) {
                        if (llegada[i] < llegada[elegido]) {
                            elegido = i;
                        }
                        /* Si llegada[i] == llegada[elegido], se conserva 'elegido'
                           porque aparece antes en la tabla de entrada (orden i). */
                    }
                }
            }
        }

        if (elegido == -1) {
            if (num_tramos > 0 && strcmp(gantt[num_tramos - 1].id, "IDLE") == 0) {
                gantt[num_tramos - 1].fin = tiempo + 1;
            } else if (num_tramos < MAX_GANTT) {
                snprintf(gantt[num_tramos].id, MAX_NAME, "IDLE");
                gantt[num_tramos].inicio = tiempo;
                gantt[num_tramos].fin = tiempo + 1;
                num_tramos++;
            }
            tiempo++;
            continue;
        }

        if (!iniciado[elegido]) {
            respuesta[elegido] = tiempo - llegada[elegido];
            iniciado[elegido] = 1;
        }

        /* Fusionar con el tramo anterior si es el mismo proceso */
        if (num_tramos > 0 && strcmp(gantt[num_tramos - 1].id, nombre[elegido]) == 0 &&
            gantt[num_tramos - 1].fin == tiempo) {
            gantt[num_tramos - 1].fin = tiempo + 1;
        } else if (num_tramos < MAX_GANTT) {
            snprintf(gantt[num_tramos].id, MAX_NAME, "%s", nombre[elegido]);
            gantt[num_tramos].inicio = tiempo;
            gantt[num_tramos].fin = tiempo + 1;
            num_tramos++;
        }

        restante[elegido]--;
        tiempo++;

        if (restante[elegido] == 0) {
            fin[elegido] = tiempo;
            completados_proc[elegido] = 1;
            completados++;
        }
    }

    printf("\n=== Diagrama de Gantt (SRTF) ===\n");
    for (int i = 0; i < num_tramos; i++) {
        printf("%s[%d-%d]", gantt[i].id, gantt[i].inicio, gantt[i].fin);
        if (i < num_tramos - 1) {
            printf(" ");
        }
    }
    printf("\n");

    double suma_tr = 0.0;
    double suma_te = 0.0;
    double suma_tresp = 0.0;

    printf("\n%-8s %-4s %-4s %-4s %-4s %-4s %-6s\n",
           "Proc", "TL", "R", "TF", "TR", "TE", "TResp");
    printf("------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        int tr = fin[i] - llegada[i];
        int te = tr - rafaga[i];
        int tresp = respuesta[i];

        suma_tr += tr;
        suma_te += te;
        suma_tresp += tresp;

        printf("%-8s %-4d %-4d %-4d %-4d %-4d %-6d\n",
               nombre[i], llegada[i], rafaga[i], fin[i], tr, te, tresp);
    }

    printf("\nPromedios:\n");
    printf("  Tiempo de Retorno promedio (TR):   %.2f\n", suma_tr / n);
    printf("  Tiempo de Espera promedio (TE):    %.2f\n", suma_te / n);
    printf("  Tiempo de Respuesta promedio (TR): %.2f\n", suma_tresp / n);

    return 0;
}
