**Implementacion en C algoritmo SRTF**

**Asignatura:** ITID452 — Sistemas Operativos

**Estudiante:** Christian Danilo Lema Navarrete

**Fecha:** 12/12/2026

## Descripcion

SRTF significa Shortest Remaining Time First. Es la version apropiativa de SJF: en cada unidad de tiempo evalua los procesos listos y ejecuta el que tenga menor rafaga restante. Si llega un proceso con una rafaga menor a la que le queda al proceso en ejecucion, expropia la CPU. En empates de rafaga restante se desempata por menor tiempo de llegada y luego por orden de ingreso; si no hay procesos listos, la CPU queda libre hasta la siguiente llegada.

## Como compilar y ejecutar

```bash
gcc -Wall -Wextra -std=c11 srtf.c -o app
./app
```
## Ejemplo modelo
|Proceso|Llegada|Rafaga|
|-------|-------|------|
|P1|0|7|
|P2|2|4|
|P3|4|1|
|P4|5|4|

Diagrama de Gantt:
P1[0-2] P2[2-4] P3[4-5] P2[5-7] P4[7-11] P1[11-16]

|Proceso   |Fin   |Espera   |Retorno   |Respuesta|
|----------|------|---------|----------|----------|
|P1        |16       |9       |16       |0|
|P2         |7       |1        |5       |2|
|P3         |5       |0        |1       |4|
|P4        |11       |2        |6       |7|

Espera promedio: 3.00

Retorno promedio: 7.00

Respuesta promedio: 3.25


## Ejemplo Propio
|Proceso|Llegada|Rafaga|
|-------|--------|------|
|P1|0|5|
|P2|1|3|
|P3|3|1|
|P4|4|6|
|P5|6|1|

Diagrama de Gantt:
P1[0-1] P2[1-4] P3[4-5] P1[5-6] P5[6-7] P1[7-10] P4[10-16]

|Proceso   |Fin   |Espera   |Retorno   |Respuesta|
|--------|---------|-----------|--------|--------|
|P1        |10       |5      | 10       |   0|
|P2         |4      |0       | 3         | 1|
|P3         |5       |1       | 2         | 4|
|P4        |16       |6       |12         |10|
|P5         |7       |0        |1         | 6|

Espera promedio: 2.40

Retorno promedio: 5.60

Respuesta promedio: 4.20

## Ejemplo Común
|Proceso|Llegada|Rafaga|
|-------|-------|------|
|P1|0|6|
|P2|2|2|
|P3|3|8|
|P4|5|3|
|P5|7|4|

Diagrama de Gantt:
P1[0-2] P2[2-4] P1[4-5] P4[5-8] P5[8-12] P1[12-15] P3[15-23]

|Proceso |  Fin |  Espera |  Retorno  | Respuesta |
|--------|---------|-----------|--------|--------|
P1     |   15     |  9  |     15       |   0
P2     |    4     |  0   |     2      |    2
P3      |  23    |  12    |   20     |    12
P4       |  8   |    0     |   3    |      5
P5     |  12   |    1      |  5    |      8

Espera promedio: 4.40

Retorno promedio: 9.00

Respuesta promedio: 5.40

## Conclusiones
1. SRTF mantiene bajos los tiempos de espera y retorno en cargas mixtas al priorizar las rafagas restantes mas cortas.
2. los procesos con rafagas largas pueden acumular esperas altas o sufrir inanicion si llegan trabajos cortos de forma continua.
3. La evaluacion continua en cada unidad de tiempo mejora el tiempo de respuesta de procesos cortos
