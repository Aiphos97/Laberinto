# Laberinto
Reto 2 de Penguin Academy 
#  Laberinto Animado
![Texto alternativo](./2/Laberinto_tiempos.png)

##  Cómo generé el laberinto
El laberinto se representa como una matriz cuadrada donde:
- `'#'` → paredes
- `' '` → caminos libres  

Para generar los caminos utilicé **DFS (Depth First Search) recursivo**, creando caminos aleatorios y dejando paredes entre ellos. La generación se animaba paso a paso mostrando cómo se construía el laberinto.

##  Algoritmo de resolución
Para resolver el laberinto implementé **BFS (Breadth First Search)**, que:
- Recorre desde la entrada hasta la salida usando una cola
- Garantiza encontrar el camino más corto
- Reconstruye el camino desde la salida hacia la entrada
- Se muestra animado paso a paso

##  Observaciones sobre tiempos
- El tiempo de generación y resolución crece con el tamaño del laberinto.
- Laberintos pequeños son fluidos, laberintos grandes ralentizan la animación.
- Si midiera sin animación sería mucho menos 

###  Mejoras para la próxima vez
- Separar animación de la medición de tiempo real
- Añadir un modo “sin animación” para obtener estadísticas precisas
- Cuando el laberinto es muy grande imprime y resuelve 2 veces, lo cual no afecta el funcionamiento pero no es estético

