# GUÍA DE INICIO RÁPIDO - FIBONACCI 2048

## 🚀 Instalación y Ejecución

### Opción 1: Script automático (recomendado)
```bash
chmod +x instalar.sh
./instalar.sh
./fibonacci
```

### Opción 2: Make
```bash
make
make run
```

### Opción 3: Compilación manual
```bash
g++ -o fibonacci fibonacci_poo.cpp -lncurses -std=c++11
./fibonacci
```

## 📁 Estructura de Archivos

```
fibonacci_poo/
├── fibonacci_poo.cpp       # Código fuente principal
├── Makefile                # Para compilar con 'make'
├── instalar.sh             # Script de instalación
├── README.md               # Documentación completa
├── CONCEPTOS_POO.md        # Explicación detallada de POO
├── EJEMPLOS_EXTENSION.cpp  # Ejemplos de extensión
└── assets/
    ├── inicio.txt          # Pantalla de instrucciones
    ├── victoria.txt        # Pantalla de victoria
    └── gameover.txt        # Pantalla de game over
```

## 🎮 Cómo Jugar

1. **Objetivo**: Alcanzar el número 2584
2. **Reglas**: 
   - Solo puedes fusionar números consecutivos de Fibonacci
   - Ejemplos: 1+1=2, 1+2=3, 2+3=5, 3+5=8, etc.
3. **Controles**:
   - Flechas o WASD: Mover
   - G: Guardar partida
   - C: Cargar partida
   - R: Reiniciar
   - T: Cambiar tema
   - Q: Salir

## 🎯 Para tu Evaluación

### Vectores (STL)
- **Líneas 25-31**: Vector bidimensional para la matriz
- **Línea 34**: Vector estático compartido (secuenciaFib)
- **Líneas 97-110**: Uso de vectores con algoritmos STL (find, distance)
- **Líneas 238-246**: Vector de pantallas cargadas desde archivos

### Sobrecarga de Operadores
- **Líneas 15-41**: Operadores ==, !=, <, >, + en clase Celda
- **Líneas 139-148**: Operador [] en MatrizJuego

### Herencia
- **Líneas 7-41**: Celda (base) → CeldaFibonacci (derivada)
- **Líneas 188-255**: Pantalla (base) → PantallaInicio, PantallaVictoria, PantallaGameOver

### Polimorfismo
- **Línea 195**: Método virtual cargar()
- **Línea 210**: Destructor virtual
- **Líneas 217, 229, 241**: Override del método virtual en clases derivadas

### Clases y Encapsulación
- Todas las clases usan private/protected/public apropiadamente
- Getters y setters para acceso controlado
- **Clase MatrizJuego (líneas 107-186)**: Encapsula toda la lógica del tablero
- **Clase Estadisticas (líneas 260-324)**: Maneja stats independientemente

### Carga de Archivos
- **Líneas 200-210**: Método cargar() en clase Pantalla
- **Líneas 300-310**: Guardar/cargar mejor puntaje
- **Líneas 750-780**: Guardar/cargar partida completa
- **Archivos .txt**: inicio.txt, victoria.txt, gameover.txt

## 💡 Características Destacadas para POO

1. **Composición**: JuegoFibonacci contiene MatrizJuego, Estadisticas, ConfiguracionVisual
2. **Miembro Estático**: secuenciaFib compartida entre todas las CeldaFibonacci
3. **Constructores con lista de inicialización**: Línea 401
4. **Destructores virtuales**: Líneas 210, 408
5. **Métodos const**: Para objetos inmutables
6. **Referencias**: Evitar copias innecesarias

## 🔧 Modificaciones Fáciles

### Cambiar tamaño del tablero
```cpp
// Línea 400
MatrizJuego tablero;
// Cambiar a:
MatrizJuego tablero(5);  // Tablero 5x5
```

### Agregar nueva dificultad
```cpp
// Línea 2
enum Dificultad { FACIL, MEDIO, DIFICIL, IMPOSIBLE };

// Línea 451
case IMPOSIBLE:
    return (rand() % 100 < 20) ? 1 : 3;
```

### Crear nuevo tema
```cpp
// Línea 3
enum Tema { CLASICO, NEON, MINIMAL, RETRO };

// En ConfiguracionVisual::inicializarColores()
case RETRO:
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    // ... más colores
```

## 📚 Documentación

- **README.md**: Visión general del proyecto
- **CONCEPTOS_POO.md**: Explicación detallada de cada concepto
- **EJEMPLOS_EXTENSION.cpp**: Código de ejemplo para extender

## 🐛 Solución de Problemas

### Error: "ncurses not found"
```bash
# Ubuntu/Debian
sudo apt-get install libncurses5-dev

# Fedora
sudo dnf install ncurses-devel

# macOS
brew install ncurses
```

### Error: "g++ not found"
```bash
# Ubuntu/Debian
sudo apt-get install g++

# macOS
xcode-select --install
```

### Pantalla no se ve bien
- Asegúrate de tener una terminal de al menos 80x24 caracteres
- Prueba diferentes temas con la tecla 'T'
- El tema MINIMAL es el más compatible

## 🎓 Conceptos POO Evaluados

✅ **Vectores**: Vector de vectores, vectores estáticos, algoritmos STL
✅ **Sobrecarga**: 6 operadores sobrecargados
✅ **Herencia**: 2 jerarquías de clases
✅ **Polimorfismo**: Métodos virtuales con override
✅ **Encapsulación**: Private/protected/public, getters/setters
✅ **Archivos**: Lectura/escritura de .txt y .dat
✅ **Composición**: Clases conteniendo otras clases
✅ **Miembros estáticos**: Datos compartidos
✅ **Constructores**: Lista de inicialización
✅ **Destructores virtuales**: Para jerarquías

## 📊 Archivos Generados al Jugar

- `mejor_puntaje.dat`: Tu récord personal
- `partida.sav`: Partida guardada con 'G'

## 🎉 ¡Listo para Jugar!

El código está completamente comentado y organizado para facilitar su comprensión y evaluación. Cada concepto de POO está claramente implementado y documentado.

¡Buena suerte! 🍀
