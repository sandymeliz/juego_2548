# DOCUMENTACIÓN DETALLADA - CONCEPTOS DE POO

## 1. VECTORES (STL) - Uso Intensivo

### Vector de vectores (matriz bidimensional)
```cpp
class MatrizJuego {
private:
    vector<vector<CeldaFibonacci>> matriz;  // Vector 2D
```
**Beneficio**: Gestión automática de memoria, redimensionamiento dinámico

### Vector estático compartido
```cpp
class CeldaFibonacci : public Celda {
private:
    static vector<int> secuenciaFib;  // Compartido entre todas las instancias
```
**Beneficio**: Memoria eficiente - una sola copia para todas las celdas

### Vectores de uso general
```cpp
vector<pair<int, int>> obtenerCeldasVacias() const;
vector<int> historialPuntajes;
vector<string> contenido;  // En clase Pantalla
```

### Algoritmos STL utilizados
- `find()`: Búsqueda en secuencia Fibonacci
- `distance()`: Calcular índice en secuencia
- `push_back()`, `erase()`: Modificación de vectores


## 2. SOBRECARGA DE OPERADORES - Ejemplos Prácticos

### Operadores de Comparación
```cpp
class Celda {
public:
    // Comparar si dos celdas tienen el mismo valor
    bool operator==(const Celda& otra) const {
        return valor == otra.valor;
    }
    
    // Útil para saber si una celda cambió
    bool operator!=(const Celda& otra) const {
        return valor != otra.valor;
    }
    
    // Para ordenamiento de celdas
    bool operator<(const Celda& otra) const {
        return valor < otra.valor;
    }
    
    bool operator>(const Celda& otra) const {
        return valor > otra.valor;
    }
```

### Operador Aritmético
```cpp
    // Fusionar dos celdas
    Celda operator+(const Celda& otra) const {
        return Celda(valor + otra.valor, fila, columna);
    }
```

### Operador de Acceso []
```cpp
class MatrizJuego {
public:
    // Acceso directo: matriz[i][j]
    vector<CeldaFibonacci>& operator[](int indice) {
        return matriz[indice];
    }
    
    // Versión const para objetos constantes
    const vector<CeldaFibonacci>& operator[](int indice) const {
        return matriz[indice];
    }
```

**Uso práctico**:
```cpp
// En lugar de: matriz.obtener(i).obtener(j)
// Podemos hacer: matriz[i][j].getValor()
```


## 3. HERENCIA - Jerarquía Completa

### Jerarquía 1: Celdas
```
        ┌─────────┐
        │  Celda  │  <- Clase BASE
        └────┬────┘
             │ (hereda)
             │
    ┌────────▼────────────┐
    │ CeldaFibonacci      │  <- Clase DERIVADA
    │                     │
    │ + secuenciaFib      │  (miembro estático)
    │ + puedesFusionarCon()│  (método nuevo)
    │ + fusionarCon()     │  (método nuevo)
    │ + esFibonacci()     │  (método nuevo)
    └─────────────────────┘
```

**Código**:
```cpp
// Clase BASE
class Celda {
protected:  // Accesible en clases derivadas
    int valor;
    int fila;
    int columna;
public:
    virtual ~Celda() {}  // Destructor virtual
};

// Clase DERIVADA
class CeldaFibonacci : public Celda {
private:
    static vector<int> secuenciaFib;  // NUEVO miembro
    bool recienFusionada;              // NUEVO miembro
public:
    // NUEVOS métodos específicos de Fibonacci
    bool puedesFusionarCon(const CeldaFibonacci& otra) const;
    CeldaFibonacci fusionarCon(const CeldaFibonacci& otra);
    bool esFibonacci() const;
};
```

### Jerarquía 2: Pantallas
```
        ┌──────────┐
        │ Pantalla │  <- Clase BASE ABSTRACTA
        └────┬─────┘
             │
    ┌────────┼────────────┬─────────────────┐
    │        │            │                 │
┌───▼──────┐ ┌───▼────────┐ ┌─────▼────────┐
│Pantalla  │ │Pantalla    │ │Pantalla      │
│Inicio    │ │Victoria    │ │GameOver      │
└──────────┘ └────────────┘ └──────────────┘
```

**Código**:
```cpp
// Clase BASE
class Pantalla {
protected:
    vector<string> contenido;
    string nombreArchivo;
public:
    virtual bool cargar() { ... }      // Método VIRTUAL
    virtual void mostrar(...) const { ... }
    virtual ~Pantalla() {}             // Destructor VIRTUAL
};

// Clase DERIVADA
class PantallaInicio : public Pantalla {
public:
    PantallaInicio() : Pantalla("assets/inicio.txt") {}
    
    // SOBRESCRIBE el método virtual
    bool cargar() override {
        if (!Pantalla::cargar()) {
            generarDefault();  // Comportamiento específico
            return false;
        }
        return true;
    }
};
```


## 4. POLIMORFISMO - En Acción

### Métodos Virtuales
```cpp
class Pantalla {
public:
    // Método virtual puede ser sobrescrito
    virtual bool cargar() {
        // Implementación base
    }
    
    virtual ~Pantalla() {}  // Destructor virtual IMPORTANTE
};

class PantallaInicio : public Pantalla {
public:
    // Sobrescribe comportamiento
    bool cargar() override {
        // Implementación específica
    }
};
```

### Uso Polimórfico
```cpp
// En JuegoFibonacci:
PantallaInicio pantallaInicio;     // Objeto de clase derivada
PantallaVictoria pantallaVictoria; // Objeto de clase derivada
PantallaGameOver pantallaGameOver; // Objeto de clase derivada

// Cada uno tiene su propio cargar()
pantallaInicio.cargar();    // Llama a PantallaInicio::cargar()
pantallaVictoria.cargar();  // Llama a PantallaVictoria::cargar()
pantallaGameOver.cargar();  // Llama a PantallaGameOver::cargar()
```


## 5. ENCAPSULACIÓN - Niveles de Acceso

### Private (Privado)
```cpp
class Celda {
private:
    int valor;      // Solo accesible dentro de Celda
    int fila;
    int columna;
```
**NO se puede hacer**: `celda.valor = 10;`  ❌

### Protected (Protegido)
```cpp
class Celda {
protected:
    int valor;      // Accesible en Celda Y en clases derivadas
};

class CeldaFibonacci : public Celda {
public:
    void metodo() {
        valor = 5;  // ✓ OK - puede acceder a 'valor' porque es protected
    }
};
```

### Public (Público)
```cpp
class Celda {
public:
    int getValor() const { return valor; }  // Interfaz pública
    void setValor(int v) { valor = v; }     // Interfaz pública
};
```
**Uso correcto**: `celda.setValor(10);`  ✓


## 6. COMPOSICIÓN - Clases que Contienen Clases

```cpp
class JuegoFibonacci {
private:
    MatrizJuego tablero;              // TIENE-UN tablero
    Estadisticas stats;               // TIENE-UN objeto de estadísticas
    ConfiguracionVisual config;       // TIENE-UN configuración visual
    
    PantallaInicio pantallaInicio;    // TIENE-UN pantalla inicio
    PantallaVictoria pantallaVictoria;
    PantallaGameOver pantallaGameOver;
```

**Relación HAS-A (TIENE-UN)**:
- JuegoFibonacci TIENE-UN tablero
- JuegoFibonacci TIENE-UN sistema de estadísticas
- JuegoFibonacci TIENE-UN configuración visual


## 7. MIEMBROS ESTÁTICOS - Compartidos

```cpp
class CeldaFibonacci : public Celda {
private:
    static vector<int> secuenciaFib;  // UNA SOLA copia para TODAS las instancias
```

**Inicialización** (fuera de la clase):
```cpp
vector<int> CeldaFibonacci::secuenciaFib;
```

**Beneficio**:
- Si creamos 1000 celdas, NO se crean 1000 copias de secuenciaFib
- Solo existe UNA copia compartida por todas
- Ahorro de memoria significativo


## 8. GESTIÓN DE ARCHIVOS - Persistencia

### Lectura de Archivos de Texto
```cpp
bool Pantalla::cargar() {
    ifstream file(nombreArchivo);
    if (!file.is_open()) {
        return false;  // Manejo de error
    }
    
    contenido.clear();
    string linea;
    while (getline(file, linea)) {
        contenido.push_back(linea);  // Cargar en vector
    }
    file.close();
    return true;
}
```

### Escritura de Datos Binarios
```cpp
void guardarMejorPuntaje() {
    ofstream file("mejor_puntaje.dat");
    if (file.is_open()) {
        file << mejorPuntaje;
        file.close();
    }
}
```

### Guardar Estado del Juego
```cpp
void guardarPartida() {
    ofstream file("partida.sav");
    file << (int)dificultad << endl;
    file << stats.getPuntaje() << endl;
    file << stats.getMovimientos() << endl;
    file << stats.getFusiones() << endl;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            file << tablero[i][j].getValor() << " ";
        }
        file << endl;
    }
    file.close();
}
```


## 9. CONSTRUCTORES - Inicialización

### Constructor con Lista de Inicialización
```cpp
JuegoFibonacci(Dificultad dif, Tema tema) 
    : tablero(4),              // Inicializa tablero con tamaño 4
      config(tema),            // Inicializa config con tema
      dificultad(dif),         // Inicializa dificultad
      juegoTerminado(false),   // Inicializa flag
      victoria(false),         // Inicializa flag
      mostrarInstrucciones(true)
{
    // Cuerpo del constructor
    CeldaFibonacci::inicializarSecuencia();
    inicializarNcurses();
    iniciarJuego();
}
```

**Ventaja**: Inicialización directa, más eficiente que asignación


## 10. DESTRUCTORES VIRTUALES - Importancia

```cpp
class Pantalla {
public:
    virtual ~Pantalla() {}  // DEBE ser virtual
};
```

**¿Por qué virtual?**
```cpp
Pantalla* p = new PantallaInicio();
delete p;  // Si ~Pantalla() NO es virtual, solo se llama ~Pantalla()
           // Si ~Pantalla() ES virtual, se llama ~PantallaInicio() y luego ~Pantalla()
```


## RESUMEN DE CONCEPTOS POO APLICADOS

✓ **Abstracción**: Modelado de conceptos del juego (Celda, Tablero, Pantalla)
✓ **Encapsulación**: Datos privados/protegidos con interfaz pública
✓ **Herencia**: Jerarquías de clases (Celda→CeldaFibonacci, Pantalla→Pantallas específicas)
✓ **Polimorfismo**: Métodos virtuales con comportamiento específico
✓ **Sobrecarga**: Operadores (==, !=, <, >, +, [])
✓ **Composición**: Clases conteniendo otras clases
✓ **Miembros estáticos**: Datos compartidos entre instancias
✓ **Vectores STL**: Contenedores dinámicos
✓ **Gestión de archivos**: Persistencia de datos
✓ **Constructores/Destructores**: Inicialización y limpieza adecuadas
