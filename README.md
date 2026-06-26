# 📦 PFSP Genetic Algorithm Solver

Implementación de un **Algoritmo Genético (AG)** en C++ para resolver el **Permutation Flow Shop Scheduling Problem (PFSP)**, con soporte para evaluación de makespan, exportación de datos para Gantt y generación de logs de convergencia para análisis experimental.

---

# 🧠 ¿Qué hace este proyecto?

Este programa resuelve el problema PFSP, donde:

* Hay **N trabajos (jobs)**
* Hay **M máquinas**
* Cada trabajo debe pasar por todas las máquinas en orden
* El objetivo es encontrar el **orden de trabajos que minimiza el makespan** (tiempo total de finalización)

Se usa un **Algoritmo Genético** para buscar buenas soluciones:

* Representación: permutación de jobs
* Selección: torneo
* Cruce: OX (Order Crossover)
* Mutación: swap
* Elitismo: sí
* Evaluación: makespan real del flow shop

---

# 📁 Estructura del proyecto

```
/project
│
├── proyectoADA.cpp
├── FlowShopProblem.h / FlowShopProblem.cpp
├── Individual.h / Individual.cpp
├── GeneticAlgorithm.h / GeneticAlgorithm.cpp
├── Utils.h / Utils.cpp
│
├── instancia.txt
│
├── logs_convergencia.txt   (output)
└── gantt_data.txt          (output)
```

---

# 📌 ¿Qué hace cada archivo?

## 🧩 `proyectoADA.cpp`

Es el punto de entrada del programa.

### Hace esto:

* Carga la instancia del problema
* Configura los parámetros del algoritmo genético
* Ejecuta el algoritmo
* Muestra resultados en consola:

  * mejor secuencia
  * makespan
  * tiempo de ejecución
* Genera archivos de salida:

  * `logs_convergencia.txt`
  * `gantt_data.txt`

👉 Si tienes que correr el proyecto, **solo tocas este archivo o ejecutas el compilado**.

---

## 🏭 `FlowShopProblem`

### 🎯 Responsable del problema PFSP

Hace todo lo relacionado al problema en sí (NO al algoritmo genético).

### Funciones principales:

* `loadFromFile()`

  * Lee la instancia del archivo `.txt`

* `computeMakespan()`

  * Calcula el tiempo total de una secuencia

* `evaluatePermutation()`

  * Calcula:

    * start times
    * finish times
    * makespan completo

* `exportGanttData()`

  * Genera archivo para diagramas de Gantt

📌 Aquí está la “simulación real del taller/producción”.

---

## 👤 `Individual`

### 🎯 Representa una solución

Cada individuo es una posible secuencia de jobs.

Contiene:

* Permutación de trabajos
* Makespan
* Fitness (auxiliar)

📌 No tiene lógica del problema, solo “guarda soluciones”.

---

## 🧬 `GeneticAlgorithm`

### 🎯 El cerebro del sistema

Implementa toda la metaheurística.

### Hace:

#### 🔹 Inicialización

* Genera población aleatoria

#### 🔹 Evaluación

* Calcula makespan de cada individuo

#### 🔹 Selección

* Torneo (elige los mejores candidatos)

#### 🔹 Cruce (OX)

* Mezcla dos soluciones manteniendo orden válido

#### 🔹 Mutación

* Intercambia dos jobs aleatoriamente

#### 🔹 Elitismo

* Mantiene las mejores soluciones intactas

#### 🔹 Evolución

* Repite por generaciones

---

### 📊 También guarda:

* Mejor solución por generación
* Mejor solución global
* Logs de convergencia

---

## 🧰 `Utils`

Funciones auxiliares:

* Convertir permutación a string
* Validar soluciones

📌 Es un “cajón de herramientas”.

---

# 🚀 Ejecución del proyecto

Este proyecto está desarrollado en C++ y requiere compilación antes de su ejecución.

## ⚠️ Importante

Los archivos .cpp no se ejecutan directamente.
Es necesario compilar todo el proyecto para generar un ejecutable.

## 💻 Opción recomendada: Visual Studio

El proyecto puede abrirse directamente con Visual Studio:

Abrir el archivo .slnx
Seleccionar configuración Release o Debug
Agregar todos los archivos .cpp a los archivos de recursos y los .h a los archivos de encabezado
Ejecutar con el botón ▶️ o "ctrl + f5"

Visual Studio compila automáticamente todos los archivos y genera el ejecutable.

##🧪 Ejecución por terminal (g++)

Si se desea ejecutar manualmente:

Compilación:
g++ -std=c++17 -O2 main.cpp FlowShopProblem.cpp Individual.cpp GeneticAlgorithm.cpp Utils.cpp -o pfsp
Ejecución:
./pfsp instancia.txt

# 📥 Formato de entrada (INSTANCIA)

El archivo debe tener este formato:

```
numJobs numMachines
machine time machine time machine time ...
machine time machine time machine time ...
...
```

Ejemplo:

```
5 3
0 3 1 2 2 4
0 2 1 1 2 3
0 4 1 3 2 2
0 3 1 2 2 1
0 1 1 4 2 3
```

---

# 📤 Salidas del programa

## 📊 1. Consola

Ejemplo:

```
Best sequence: 3 1 0 2 4
Best makespan: 257
Execution time: 0.02s
```

---

## 📈 2. `logs_convergencia.txt`

Formato:

```
Generation BestOfGeneration BestSoFar
0 350 350
1 330 330
2 325 325
...
```

👉 Sirve para:

* Gráfica de convergencia
* Análisis del algoritmo

---

## 📉 3. `gantt_data.txt`

Formato:

```
job machine start finish
```

Ejemplo:

```
3 0 0 7
3 1 7 12
1 0 7 11
...
```

👉 Sirve para:

* Diagrama de Gantt del schedule final

---

# 📊 Cómo generar resultados para el informe

## 🔁 1. Ejecutar varias veces (OBLIGATORIO para el paper/informe)

El PDF pide **experimentos**, no solo una ejecución.

Se recomienda:

* 3 instancias distintas
* 10 ejecuciones por instancia

---

## 📌 Método simple (manual)

Ejecutar varias veces cambiando seed en `main.cpp`:

```cpp
params.randomSeed = 1;
params.randomSeed = 2;
params.randomSeed = 3;
...
```

---

## 📊 Qué debes registrar

Para cada instancia:

| Métrica | Descripción         |
| ------- | ------------------- |
| Best    | mejor makespan      |
| Worst   | peor makespan       |
| Average | promedio            |
| Std Dev | desviación estándar |
| Time    | tiempo promedio     |

---

## 📈 2. Gráficas del informe

### 🔵 Convergencia

Usa:

```
logs_convergencia.txt
```

Gráfica:

* X = generación
* Y = makespan

---

### 🟢 Gantt

Usa:

```
gantt_data.txt
```

---

## 📌 3. Comparación con heurística base (para exposición)

Puedes comparar contra:

* Permutación aleatoria
* Mejor de 100 random solutions

Esto NO está en el código, pero puedes simularlo fácilmente.

---

# 🧠 Parámetros del algoritmo

En `main.cpp`:

```cpp
populationSize = 100
maxGenerations = 500
crossoverRate = 0.9
mutationRate = 0.2
tournamentSize = 2
eliteCount = 1
```

---

# ⚠️ Cosas importantes (para evitar errores en sustentación)

* El algoritmo trabaja con **permutaciones válidas siempre**
* No hay jobs repetidos ni perdidos
* Makespan es la métrica principal
* Fitness es solo auxiliar
* El problema es **NP-hard**, no se espera óptimo exacto

---

# 🎯 Resumen mental del sistema

```
Instancia
   ↓
FlowShopProblem (evalúa makespan real)
   ↓
GeneticAlgorithm (busca buenas permutaciones)
   ↓
Individual (guarda soluciones)
   ↓
main.cpp (orquesta todo)
   ↓
outputs:
   - convergencia
   - gantt
   - mejor solución
```

---

# 🧪 Resultado esperado

El algoritmo debe:

* Mejorar progresivamente el makespan
* Converger a buenas soluciones
* Generar schedules válidos
* Producir gráficos para el informe

---

# 💡 Si queremos mejorar nota (opcional)

Pueden agregar:

* NEH heurístico como baseline
* Reinicio si converge demasiado
* Mejor inicialización híbrida
* Más estadísticas automáticas
