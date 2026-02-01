# FIBONACCI 2048 - Implementación Orientada a Objetos

## Características Principales del Código

### 1. USO DE VECTORES (STL)
- **Vector bidimensional**: `vector<vector<CeldaFibonacci>>` para la matriz del juego
- **Vector estático**: `static vector<int> secuenciaFib` para almacenar la secuencia de Fibonacci
- **Vectores dinámicos**: Para almacenar celdas vacías, historial de puntajes, contenido de archivos
- **Algoritmos STL**: `find()`, `distance()`, `push_back()`, `erase()`

### 2. SOBRECARGA DE OPERADORES
La clase `Celda` implementa múltiples operadores sobrecargados:
- `operator==` : Comparación de igualdad entre celdas
- `operator!=` : Comparación de desigualdad
- `operator<`  : Comparación menor que
- `operator>`  : Comparación mayor que
- `operator+`  : Suma de valores de celdas
- `operator[]` : Acceso a elementos de la matriz (en MatrizJuego)

### 3. HERENCIA Y POLIMORFISMO

#### Jerarquía de Clases:
```
Celda (clase base)
  └── CeldaFibonacci (clase derivada)
      - Añade lógica específica de Fibonacci
      - Sobrescribe comportamiento base

Pantalla (clase base abstracta)
  ├── PantallaInicio (derivada)
  ├── PantallaVictoria (derivada)
  └── PantallaGameOver (derivada)
      - Cada una implementa su propio contenido
      - Método virtual cargar() sobrescrito
```

#### Características de Herencia:
- **Métodos virtuales**: `virtual bool cargar()` y `virtual ~Clase()`
- **Polimorfismo**: Diferentes pantallas heredan de clase base `Pantalla`
- **Encapsulación**: Miembros `protected` para acceso en clases derivadas

### 4. CLASES Y ENCAPSULACIÓN

#### Clase `Celda` y `CeldaFibonacci`
- Atributos privados con getters/setters
- Lógica encapsulada para validación de fusiones

#### Clase `MatrizJuego`
- Encapsula la gestión completa del tablero 4x4
- Operaciones: obtener celdas vacías, verificar tablero lleno, etc.

#### Clase `Estadisticas`
- Gestiona puntajes, movimientos, tiempo, historial
- Persistencia de datos (guardar/cargar mejor puntaje)

#### Clase `ConfiguracionVisual`
- Maneja temas de colores
- Sistema de paletas intercambiables

#### Clase `Pantalla` (abstracta)
- Carga de archivos de texto
- Sistema extensible para diferentes pantallas

### 5. CARGA DE ARCHIVOS
- **Archivos de texto**: inicio.txt, victoria.txt, gameover.txt
- **Archivos de datos**: mejor_puntaje.dat, partida.sav
- **Streams**: `ifstream` y `ofstream` para lectura/escritura
- **Manejo de errores**: Validación de apertura de archivos
- **Contenido fallback**: Genera contenido por defecto si no encuentra archivos

### 6. MIEMBROS ESTÁTICOS
- `static vector<int> secuenciaFib` en `CeldaFibonacci`
- Compartida entre todas las instancias
- Inicializada una sola vez con `inicializarSecuencia()`

### 7. CONSTRUCTORES Y DESTRUCTORES
- Constructores con parámetros por defecto
- Inicialización en lista de miembros
- Destructores virtuales para clases base
- Destructor que libera recursos de ncurses

## Estructura de Archivos

```
fibonacci_poo/
├── fibonacci_poo.cpp      (código principal)
├── assets/
│   ├── inicio.txt         (pantalla de instrucciones)
│   ├── victoria.txt       (pantalla de victoria)
│   └── gameover.txt       (pantalla de game over)
├── mejor_puntaje.dat      (generado: récord del jugador)
└── partida.sav            (generado: partida guardada)
```

## Compilación y Ejecución

### Requisitos:
- Compilador C++ (g++)
- Biblioteca ncurses

### Compilar:
```bash
g++ -o fibonacci fibonacci_poo.cpp -lncurses -std=c++11
```

### Ejecutar:
```bash
./fibonacci
```

## Conceptos de POO Implementados

1. **Abstracción**: Clases que representan conceptos del dominio (Celda, Matriz, Pantalla)
2. **Encapsulación**: Atributos privados/protegidos con interfaz pública
3. **Herencia**: Jerarquías de clases con reutilización de código
4. **Polimorfismo**: Métodos virtuales con comportamiento específico en derivadas
5. **Sobrecarga**: Operadores y métodos sobrecargados
6. **Composición**: Clases que contienen otras clases (JuegoFibonacci contiene Matriz, Stats, etc.)

## Características Adicionales

- **Portabilidad**: Compatible con terminales básicas, sin caracteres especiales complejos
- **Gestión de memoria**: Uso de contenedores STL (vectores) en lugar de memoria dinámica manual
- **Separación de responsabilidades**: Cada clase tiene una función específica y bien definida
- **Extensibilidad**: Fácil añadir nuevos temas, pantallas o niveles de dificultad

## Reglas del Juego

- Combina números **consecutivos** de la secuencia de Fibonacci
- Secuencia: 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 377, 610, 987, 1597, 2584...
- Ejemplos de fusiones válidas:
  - 1 + 1 = 2
  - 1 + 2 = 3
  - 2 + 3 = 5
  - 3 + 5 = 8
  - etc.

## Niveles de Dificultad

- **Aprendiz**: 90% probabilidad de 1, 10% de 2
- **Matemático**: 70% probabilidad de 1, 30% de 2
- **Caos**: 50% de 1, 35% de 2, 15% de 3

## Temas Visuales

- **Clásico**: Colores tradicionales variados
- **Neón**: Estilo cyberpunk con colores brillantes
- **Minimal**: Monocromático simple
