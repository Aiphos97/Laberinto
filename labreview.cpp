#include <iostream>   // Biblioteca para entrada y salida estándar (cin, cout)
#include <vector>     // Biblioteca para usar vectores dinámicos (listas 2D)
#include <queue>      // Biblioteca para usar colas (estructura FIFO)
#include <algorithm>  // Biblioteca con funciones útiles como shuffle
#include <random>     // Biblioteca para generar números aleatorios
#include <cstdlib>    // Biblioteca estándar de utilidades (ej: srand, rand)
#include <thread>     // Biblioteca para usar sleep_for (pausas)
#include <chrono>     // Biblioteca para especificar duración de pausas

using namespace std; // Para no tener que escribir std:: antes de todo

// Estructura para representar una celda del laberinto
struct Celda {
    int x, y; // Coordenadas de la celda (x = horizontal, y = vertical)
};

// Arrays para moverse en las 4 direcciones: izquierda, derecha, arriba, abajo
int dir_eje_x[4] = {-1, 1, 0, 0};  // Cambios en X (horizontal)
int dir_eje_y[4] = {0, 0, -1, 1};  // Cambios en Y (vertical)

// Función para imprimir el laberinto con colores y mostrar entrada/salida
void imprimirLaberinto(const vector<vector<char>>& laberinto, int x_inicial, int y_inicial, int salida_x, int salida_y){
    for(int y = 0; y < laberinto.size(); y++){              // Recorrer cada fila
        for(int x = 0; x < laberinto.size(); x++){          // Recorrer cada columna en la fila
            if(x == x_inicial && y == y_inicial)           // Si es la entrada
                cout << "\033[92mE \033[0m";              // Mostrar 'E' en verde
            else if(x == salida_x && y == salida_y)        // Si es la salida
                cout << "\033[91mS \033[0m";              // Mostrar 'S' en rojo
            else if(laberinto[y][x] == '#')               // Si es pared
                cout << "\033[96m##\033[0m";              // Mostrar pared en cian
            else if(laberinto[y][x] == '*')               // Si es camino resuelto
                cout << "\033[95m**\033[0m";              // Mostrar camino en magenta
            else                                           // Si es espacio vacío
                cout << "  ";                              // Mostrar espacio
        }
        cout << "\n";                                      // Salto de línea al final de la fila
    }
}

// Función recursiva para generar el laberinto usando DFS (Depth First Search)
bool generarLaberintoDFS(vector<vector<char>>& laberinto, int x, int y, int salida_x, int salida_y){
    laberinto[y][x] = ' ';                               // Marcar la celda actual como camino
    vector<int> dirs = {0,1,2,3};                         // Representar direcciones: izquierda, derecha, arriba, abajo
    random_device rd;                                     // Obtener semilla aleatoria del sistema
    mt19937 generar(rd());                                // Inicializar generador Mersenne Twister

    shuffle(dirs.begin(), dirs.end(), generar);          // Mezclar direcciones aleatoriamente para variar el laberinto

    bool llegoSalida = (x == salida_x && y == salida_y); // Verificar si ya llegamos a la salida

    for(int i : dirs){                                   // Recorrer cada dirección
        int nueva_x = x + dir_eje_x[i]*2;               // Calcular nueva X (saltando una celda para dejar paredes)
        int nueva_y = y + dir_eje_y[i]*2;               // Calcular nueva Y (saltando una celda para dejar paredes)

        // Verificar que la nueva celda esté dentro del laberinto y sea una pared
        if(nueva_x > 0 && nueva_y > 0 && nueva_x < laberinto.size()-1 
           && nueva_y < laberinto.size()-1 && laberinto[nueva_y][nueva_x]=='#') 
        {
            laberinto[y + dir_eje_y[i]][x + dir_eje_x[i]] = ' '; // Abrir camino intermedio
            laberinto[nueva_y][nueva_x] = ' ';                  // Abrir nueva celda

            // --- Animación paso a paso de generación ---
            system("clear");                                    // Limpiar pantalla (Linux/macOS, usar "cls" en Windows)
            imprimirLaberinto(laberinto, 1, 0, salida_x, salida_y); // Mostrar laberinto en el paso actual
            this_thread::sleep_for(chrono::milliseconds(50));  // Pausa 50ms para animación
            // ---------------------------------------------

            // Llamada recursiva: si desde esta celda se llega a la salida, actualizar llegoSalida
            if(generarLaberintoDFS(laberinto, nueva_x, nueva_y, salida_x, salida_y)) 
                llegoSalida = true;
        }
    }

    return llegoSalida; // Retornar si se llegó a la salida
}

// Función para resolver el laberinto usando BFS (Breadth First Search)
bool ResolverLaberintoBFS(vector<vector<char>>& laberinto, int x_inicial, int y_inicial, int salida_x, int salida_y){
    int N = laberinto.size();                                  // Obtener tamaño del laberinto
    vector<vector<bool>> visited(N, vector<bool>(N,false));     // Matriz de celdas visitadas
    vector<vector<Celda>> parent(N, vector<Celda>(N,{-1,-1})); // Matriz de padres de cada celda
    queue<Celda> cola;                                          // Cola para BFS
    cola.push({x_inicial, y_inicial});                          // Agregar celda inicial a la cola
    visited[y_inicial][x_inicial] = true;                       // Marcar inicio como visitado

    while(!cola.empty()){                                       // Mientras la cola no esté vacía
        Celda celda_actual = cola.front();                      // Tomar celda del frente
        cola.pop();                                             // Sacarla de la cola

        if(celda_actual.x == salida_x && celda_actual.y == salida_y){ // Si llegamos a la salida
            // Reconstruir el camino desde la entrada hacia la salida
            vector<Celda> camino;                               // Vector para almacenar el camino
            Celda cursor = celda_actual;                        // Empezar desde la salida
            while(cursor.x != -1 && cursor.y != -1){            // Mientras el cursor sea válido
                camino.push_back(cursor);                       // Guardar la celda actual
                cursor = parent[cursor.y][cursor.x];           // Mover al padre
            }

            reverse(camino.begin(), camino.end());             // Invertir el camino para que vaya de entrada a salida

            // Animación paso a paso de resolución
            for(Celda c : camino){                              // Recorrer cada celda en el camino
                if((c.x == x_inicial && c.y == y_inicial) || (c.x == salida_x && c.y == salida_y))
                    continue;                                   // No sobreescribir entrada ni salida
                laberinto[c.y][c.x] = '*';                     // Marcar celda como parte del camino resuelto
                system("clear");                                // Limpiar pantalla
                imprimirLaberinto(laberinto, x_inicial, y_inicial, salida_x, salida_y); // Mostrar paso
                this_thread::sleep_for(chrono::milliseconds(50)); // Pausa 50ms
            }

            return true;                                        // Retornar true porque se resolvió
        }

        // Explorar las 4 direcciones posibles
        for(int i = 0; i < 4; i++){                             // Para cada dirección
            int nueva_x = celda_actual.x + dir_eje_x[i];        // Calcular nueva X
            int nueva_y = celda_actual.y + dir_eje_y[i];        // Calcular nueva Y
            if(nueva_x >= 0 && nueva_y >= 0 && nueva_x < N && nueva_y < N // Verificar límites
               && laberinto[nueva_y][nueva_x] == ' '           // Solo si es camino libre
               && !visited[nueva_y][nueva_x]){                 // Y no visitado
                visited[nueva_y][nueva_x] = true;             // Marcar visitado
                parent[nueva_y][nueva_x] = celda_actual;      // Guardar padre
                cola.push({nueva_x, nueva_y});                // Agregar a la cola
            }
        }
    }
    return false;                                             // Retornar false si no se encontró solución
}
// Vector global para historial (tamaño del laberinto, tiempo en segundos)
vector<pair<int,double>> historial;

// Función para imprimir historial actualizado
void logTiempo(int size, double segundos){
    historial.push_back({size, segundos});
    cout << "\n=== Historial de laberintos ===\n";
    for(auto &entry : historial){
        cout << "Tamaño: " << entry.first << ", tomó " << entry.second << " segundos\n";
    }
}

int main() {
    // ===== PRIMER LABERINTO FIJO (SHOWCASE) =====
    int Numero = 11;  // Tamaño inicial fijo

    // Crear laberinto como matriz llena de paredes
    vector<vector<char>> laberinto(Numero, vector<char>(Numero,'#')); 

    // Coordenadas de entrada y salida
    int x_inicial = 1, y_inicial = 0;                          
    int salida_x = Numero-2, salida_y = Numero-1;              

    // Abrir entrada y salida
    laberinto[y_inicial][x_inicial] = ' ';                       
    laberinto[salida_y][salida_x] = ' ';                         

    // Generar y resolver laberinto fijo (animado)
    auto start = chrono::high_resolution_clock::now();  // Inicia cronómetro
    generarLaberintoDFS(laberinto, 1, 1, salida_x, salida_y);   
    ResolverLaberintoBFS(laberinto, x_inicial, y_inicial, salida_x, salida_y);
    auto end = chrono::high_resolution_clock::now();    // Termina cronómetro
    chrono::duration<double> duracion = end - start;    // Duración en segundos

    // Guardar y mostrar historial
    logTiempo(Numero, duracion.count());
    cout << "\nPresiona Enter para continuar...\n";
    cin.ignore();
    cin.get(); 

    // Mantener el primer laberinto en pantalla
    cout << "\n=== Laberinto showcase completo ===\n";

    // ===== INTERACTIVO =====
    while (true) {
        cout << "\nIngresa el tamaño del laberinto, 0 para salir (número impar recomendado): ";
        cin >> Numero;

        if (Numero <= 0) break;
        if (Numero % 2 == 0) Numero++;

        laberinto.assign(Numero, vector<char>(Numero,'#'));
        x_inicial = 1; y_inicial = 0;
        salida_x = Numero-2; salida_y = Numero-1;
        laberinto[y_inicial][x_inicial] = ' ';  
        laberinto[salida_y][salida_x] = ' ';  

        auto start = chrono::high_resolution_clock::now();
        generarLaberintoDFS(laberinto, 1, 1, salida_x, salida_y);   
        ResolverLaberintoBFS(laberinto, x_inicial, y_inicial, salida_x, salida_y);
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> duracion = end - start;

        logTiempo(Numero, duracion.count());
        cout << "\nPresiona Enter para continuar...\n";
        cin.ignore();
        cin.get();

        cout << "\n=== Laberinto generado y resuelto ===\n";
    }

    return 0;
}
