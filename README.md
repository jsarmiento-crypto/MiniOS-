# MiniOS-Sim: Simulador de Núcleo de Sistema Operativo

## Descripción

**MiniOS-Sim** es un simulador de planificación de procesos desarrollado en **C++** como parte del proyecto final de Sistemas Operativos.

El proyecto tiene como objetivo simular el funcionamiento del módulo de **Gestión de Procesos (CPU)** de un sistema operativo, permitiendo ejecutar diferentes algoritmos de planificación y comparar su rendimiento mediante métricas como tiempo de retorno, tiempo de espera, tiempo de respuesta y throughput.

## Objetivos

* Implementar un Bloque de Control de Procesos (PCB).
* Simular los estados de los procesos.
* Implementar diferentes algoritmos de planificación de CPU.
* Calcular métricas de rendimiento.
* Comparar los resultados obtenidos por cada algoritmo.
* Generar una recomendación del algoritmo más conveniente según el tiempo de espera y respuesta.

## Tecnologías utilizadas

* **Lenguaje:** C++
* **IDE:** Visual Studio 2022
* **Control de versiones:** Git
* **Repositorio:** GitHub

## Algoritmos implementados

El simulador implementa los siguientes algoritmos:

### 1. FCFS — First-Come, First-Served

Atiende los procesos según su orden de llegada.

### 2. SJF — Shortest Job First

Implementación **no apropiativa**, seleccionando el proceso disponible con menor tiempo de ráfaga.

### 3. SRTF — Shortest Remaining Time First

Versión apropiativa de SJF. En cada unidad de tiempo se selecciona el proceso disponible con menor tiempo restante.

### 4. Round Robin

Utiliza una cola de procesos listos y permite configurar el valor del **quantum**.

### 5. Prioridades sin Aging

Selecciona el proceso disponible con mayor prioridad. En este simulador, un número de prioridad menor representa una prioridad mayor.

### 6. Prioridades con Aging

Incluye un mecanismo de **aging** que permite aumentar progresivamente la prioridad de los procesos que permanecen esperando.

## Estructura del PCB

Cada proceso cuenta con información como:

* PID
* Tiempo de llegada
* Tiempo de ráfaga
* Tiempo restante
* Prioridad
* Prioridad inicial
* Tiempo de inicio
* Tiempo de finalización
* Tiempo de espera
* Tiempo de retorno
* Tiempo de respuesta
* Tiempo acumulado en la cola de listos
* Estado actual del proceso

Los estados utilizados son:

`NEW`, `READY`, `RUNNING` y `TERMINATED`.

## Métricas de rendimiento

El programa calcula las siguientes métricas:

### Tiempo de Retorno — TAT

Representa el tiempo transcurrido desde la llegada del proceso hasta su finalización.

### Tiempo de Espera — WT

Representa el tiempo que el proceso permanece esperando para utilizar la CPU.

### Tiempo de Respuesta — RT

Representa el tiempo transcurrido desde la llegada del proceso hasta su primera ejecución.

### Throughput

Representa la cantidad de procesos completados por unidad de tiempo.

El programa muestra tanto las métricas individuales de cada proceso como los promedios generales para cada algoritmo.

## Funcionamiento del programa

Al iniciar el simulador se presentan tres opciones:

1. **Ingresar procesos manualmente**
2. **Generar procesos automáticamente**
3. **Utilizar datos predeterminados de prueba**

Cuando se ingresan procesos manualmente, se solicita:

* Tiempo de llegada
* Tiempo de ráfaga
* Prioridad

Para la generación automática se utilizan valores aleatorios para el tiempo de llegada, ráfaga y prioridad.

También se solicita el valor del **quantum** utilizado por Round Robin.

## Comparación de algoritmos

Después de ejecutar la simulación, el programa evalúa todos los algoritmos implementados y almacena sus resultados.

Finalmente, el sistema determina:

* El algoritmo recomendado para minimizar el **tiempo promedio de espera**.
* El algoritmo recomendado para obtener el mejor **tiempo promedio de respuesta**.

Esto permite realizar una comparación entre los diferentes métodos de planificación.

## Arquitectura

El proyecto utiliza una arquitectura basada en el patrón de diseño **Strategy**.

Se define una interfaz común:

`ISchedulerStrategy`

A partir de esta interfaz se implementan los diferentes planificadores:

* `FCFSScheduler`
* `SJFNonPreemptive`
* `SRTFScheduler`
* `RoundRobinScheduler`
* `PriorityAgingScheduler`

Esto permite ejecutar diferentes estrategias de planificación utilizando una estructura común.

## Ejemplo de datos predeterminados

El programa incluye un conjunto de cuatro procesos de prueba:

| PID | Llegada | Ráfaga | Prioridad |
| --- | ------: | -----: | --------: |
| P1  |       0 |      5 |         2 |
| P2  |       1 |      3 |         1 |
| P3  |       2 |      8 |         4 |
| P4  |       3 |      6 |         3 |

Estos datos pueden utilizarse para comparar el comportamiento de los diferentes algoritmos.

## Requisitos

Para ejecutar el proyecto se necesita:

* Windows
* Visual Studio 2022
* Soporte para desarrollo con C++
* Compilador MSVC

## Instalación y ejecución

1. Clonar el repositorio:

```bash
git clone https://github.com/USUARIO/MiniOS-Sim.git
```

2. Abrir la solución del proyecto en **Visual Studio 2022**.

3. Seleccionar la configuración de compilación.

4. Compilar el proyecto utilizando:

`Build → Build Solution`

5. Ejecutar utilizando:

`Debug → Start Without Debugging`

6. Seleccionar una de las opciones disponibles e ingresar los datos solicitados.

## Ejemplo de funcionamiento

Al ejecutar el programa se muestra un menú similar a:

```text
=========================================
 SIMULADOR DE PLANIFICACION DE PROCESOS
=========================================
1. Ingresar procesos Manualmente
2. Generar procesos Automaticamente (Aleatorio)
3. Usar datos predeterminados de prueba
Seleccione una opcion (1-3):
```

Posteriormente se solicita el quantum para Round Robin y se ejecutan los diferentes algoritmos.

## Resultados

Para cada algoritmo se muestra información de los procesos y las métricas calculadas:

```text
PID | Llegada | Rafaga | Fin | Retorno(TAT) | Espera(WT) | Resp(RT)
```

También se muestran los promedios de:

* TAT
* WT
* RT
* Throughput

Finalmente, el sistema presenta una recomendación basada en los resultados obtenidos.

## Proyecto académico

Este proyecto corresponde al proyecto final de **Sistemas Operativos** y está orientado a la simulación de mecanismos de planificación de procesos.

### Integrantes

Justin Sarmiento
Anel Monar
Gabriel Cevallos 

### Curso

**Sistemas Operativos**

### Proyecto

**MiniOS-Sim: Simulador de Núcleo de Sistema Operativo**

## Estado del proyecto

* [x] Gestión de procesos
* [x] PCB
* [x] FCFS
* [x] SJF no apropiativo
* [x] SRTF
* [x] Round Robin
* [x] Prioridades sin Aging
* [x] Prioridades con Aging
* [x] Cálculo de métricas
* [x] Comparación de algoritmos
* [x] Recomendación final del sistema
* [ ] Gestión de memoria
* [ ] Gestión de almacenamiento/disco
* [ ] Gráficas de resultados
* [ ] Manual de usuario completo
