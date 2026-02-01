/* 
 * EJEMPLOS DE EXTENSIÓN - Fibonacci 2048
 * 
 * Este archivo muestra cómo el diseño orientado a objetos
 * permite extender fácilmente el juego.
 */

// ========================================
// EJEMPLO 1: Agregar nueva pantalla
// ========================================

class PantallaAyuda : public Pantalla {
public:
    PantallaAyuda() : Pantalla("assets/ayuda.txt") {}
    
    bool cargar() override {
        if (!Pantalla::cargar()) {
            generarDefault();
            return false;
        }
        return true;
    }
    
private:
    void generarDefault() {
        contenido = {
            "+------------------------------------------+",
            "| AYUDA - FIBONACCI 2048                   |",
            "+------------------------------------------+",
            "| La secuencia de Fibonacci:               |",
            "| 1, 1, 2, 3, 5, 8, 13, 21, 34, 55...      |",
            "|                                          |",
            "| Regla: Fn = F(n-1) + F(n-2)              |",
            "+------------------------------------------+"
        };
    }
};

// ========================================
// EJEMPLO 2: Nueva dificultad "Imposible"
// ========================================

enum Dificultad { 
    FACIL, 
    MEDIO, 
    DIFICIL, 
    IMPOSIBLE  // Nueva!
};

// En la función determinarValorNuevo():
int determinarValorNuevo() {
    int r = rand() % 100;
    
    switch (dificultad) {
        case FACIL:
            return (r < 90) ? 1 : 2;
        case MEDIO:
            return (r < 70) ? 1 : 2;
        case DIFICIL:
            if (r < 50) return 1;
            else if (r < 85) return 2;
            else return 3;
        case IMPOSIBLE:  // Nueva dificultad
            if (r < 30) return 1;
            else if (r < 60) return 2;
            else if (r < 85) return 3;
            else return 5;  // ¡Aparecen 5s!
    }
    return 1;
}

// ========================================
// EJEMPLO 3: Celda especial con poder
// ========================================

class CeldaConPoder : public CeldaFibonacci {
private:
    enum TipoPoder { NINGUNO, MULTIPLICADOR, BOMBA };
    TipoPoder poder;
    
public:
    CeldaConPoder() : CeldaFibonacci(), poder(NINGUNO) {}
    
    void asignarPoderAleatorio() {
        int r = rand() % 100;
        if (r < 5) poder = MULTIPLICADOR;      // 5% probabilidad
        else if (r < 10) poder = BOMBA;        // 5% probabilidad
        else poder = NINGUNO;
    }
    
    bool tienePoder() const {
        return poder != NINGUNO;
    }
    
    TipoPoder obtenerPoder() const {
        return poder;
    }
    
    // Aplicar poder
    int aplicarPoder(int valorBase) {
        switch (poder) {
            case MULTIPLICADOR:
                return valorBase * 2;  // Doble puntos
            case BOMBA:
                // Eliminar celdas adyacentes
                return valorBase;
            default:
                return valorBase;
        }
    }
};

// ========================================
// EJEMPLO 4: Estadísticas avanzadas
// ========================================

class EstadisticasAvanzadas : public Estadisticas {
private:
    vector<pair<string, int>> logMovimientos;  // Historial detallado
    int fusionesConsecutivas;
    int maxFusionesConsecutivas;
    
public:
    void registrarMovimiento(const string& direccion, int puntosGanados) {
        logMovimientos.push_back({direccion, puntosGanados});
    }
    
    void incrementarFusionesConsecutivas() {
        fusionesConsecutivas++;
        if (fusionesConsecutivas > maxFusionesConsecutivas) {
            maxFusionesConsecutivas = fusionesConsecutivas;
        }
    }
    
    void resetFusionesConsecutivas() {
        fusionesConsecutivas = 0;
    }
    
    int getMaxFusionesConsecutivas() const {
        return maxFusionesConsecutivas;
    }
    
    void exportarEstadisticas(const string& archivo) {
        ofstream file(archivo);
        file << "=== ESTADÍSTICAS DETALLADAS ===" << endl;
        file << "Movimientos totales: " << getMovimientos() << endl;
        file << "Fusiones totales: " << getFusiones() << endl;
        file << "Max fusiones consecutivas: " << maxFusionesConsecutivas << endl;
        file << endl << "=== HISTORIAL ===" << endl;
        for (const auto& mov : logMovimientos) {
            file << mov.first << " -> +" << mov.second << " puntos" << endl;
        }
        file.close();
    }
};

// ========================================
// EJEMPLO 5: Tema personalizado
// ========================================

enum Tema { 
    CLASICO, 
    NEON, 
    MINIMAL,
    ARCOIRIS  // Nuevo tema!
};

// En ConfiguracionVisual::inicializarColores():
case ARCOIRIS:
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_GREEN, COLOR_BLACK);
    init_pair(5, COLOR_CYAN, COLOR_BLACK);
    init_pair(6, COLOR_BLUE, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_WHITE, COLOR_BLACK);
    break;

// ========================================
// EJEMPLO 6: Matriz de diferente tamaño
// ========================================

class MatrizJuegoGrande : public MatrizJuego {
public:
    MatrizJuegoGrande() : MatrizJuego(5) {  // Tablero 5x5
        // Constructor llama a MatrizJuego con dimensión 5
    }
    
    // Podemos sobrescribir métodos si es necesario
    vector<pair<int, int>> obtenerEsquinasVacias() const {
        vector<pair<int, int>> esquinas;
        int dim = getDimension();
        
        if ((*this)[0][0].estaVacia()) 
            esquinas.push_back({0, 0});
        if ((*this)[0][dim-1].estaVacia()) 
            esquinas.push_back({0, dim-1});
        if ((*this)[dim-1][0].estaVacia()) 
            esquinas.push_back({dim-1, 0});
        if ((*this)[dim-1][dim-1].estaVacia()) 
            esquinas.push_back({dim-1, dim-1});
            
        return esquinas;
    }
};

// ========================================
// EJEMPLO 7: Sistema de logros
// ========================================

class SistemaLogros {
private:
    struct Logro {
        string nombre;
        string descripcion;
        bool desbloqueado;
        int requisito;
    };
    
    vector<Logro> logros;
    
public:
    SistemaLogros() {
        logros.push_back({"Principiante", "Alcanza 100 puntos", false, 100});
        logros.push_back({"Experto", "Alcanza 500 puntos", false, 500});
        logros.push_back({"Maestro", "Alcanza 1000 puntos", false, 1000});
        logros.push_back({"Leyenda", "Alcanza el 2584", false, 2584});
        logros.push_back({"Velocista", "Gana en menos de 5 minutos", false, 0});
        logros.push_back({"Eficiente", "Gana con menos de 200 movimientos", false, 0});
    }
    
    vector<string> verificarLogros(int puntaje, int tiempo, int movimientos, bool victoria) {
        vector<string> nuevosLogros;
        
        for (auto& logro : logros) {
            if (!logro.desbloqueado) {
                bool desbloquear = false;
                
                if (logro.nombre == "Principiante" && puntaje >= 100)
                    desbloquear = true;
                else if (logro.nombre == "Experto" && puntaje >= 500)
                    desbloquear = true;
                else if (logro.nombre == "Maestro" && puntaje >= 1000)
                    desbloquear = true;
                else if (logro.nombre == "Leyenda" && victoria)
                    desbloquear = true;
                else if (logro.nombre == "Velocista" && victoria && tiempo < 300)
                    desbloquear = true;
                else if (logro.nombre == "Eficiente" && victoria && movimientos < 200)
                    desbloquear = true;
                
                if (desbloquear) {
                    logro.desbloqueado = true;
                    nuevosLogros.push_back(logro.nombre + ": " + logro.descripcion);
                }
            }
        }
        
        return nuevosLogros;
    }
    
    void guardarLogros() {
        ofstream file("logros.dat");
        for (const auto& logro : logros) {
            file << logro.nombre << "|" 
                 << logro.descripcion << "|" 
                 << logro.desbloqueado << endl;
        }
        file.close();
    }
};

// ========================================
// EJEMPLO 8: Modo multijugador (turnos)
// ========================================

class Jugador {
private:
    string nombre;
    int puntaje;
    int turnosJugados;
    
public:
    Jugador(const string& n) : nombre(n), puntaje(0), turnosJugados(0) {}
    
    void agregarPuntos(int puntos) { puntaje += puntos; }
    void incrementarTurnos() { turnosJugados++; }
    
    string getNombre() const { return nombre; }
    int getPuntaje() const { return puntaje; }
    int getTurnos() const { return turnosJugados; }
    
    // Sobrecarga de operador para comparar jugadores
    bool operator>(const Jugador& otro) const {
        return puntaje > otro.puntaje;
    }
};

class ModoMultijugador {
private:
    vector<Jugador> jugadores;
    int jugadorActual;
    int turnosPorJugador;
    
public:
    ModoMultijugador(const vector<string>& nombres, int turnos = 3) 
        : jugadorActual(0), turnosPorJugador(turnos) {
        
        for (const auto& nombre : nombres) {
            jugadores.push_back(Jugador(nombre));
        }
    }
    
    void siguienteTurno() {
        jugadorActual = (jugadorActual + 1) % jugadores.size();
    }
    
    Jugador& getJugadorActual() {
        return jugadores[jugadorActual];
    }
    
    vector<Jugador> obtenerClasificacion() {
        vector<Jugador> clasificacion = jugadores;
        sort(clasificacion.begin(), clasificacion.end(), 
             [](const Jugador& a, const Jugador& b) {
                 return a.getPuntaje() > b.getPuntaje();
             });
        return clasificacion;
    }
};

// ========================================
// VENTAJAS DEL DISEÑO ORIENTADO A OBJETOS:
// ========================================

/*
1. EXTENSIBILIDAD:
   - Añadir nuevas pantallas heredando de Pantalla
   - Crear nuevos tipos de celdas heredando de Celda
   - Agregar nuevas dificultades sin modificar código base

2. REUTILIZACIÓN:
   - Toda la lógica base se hereda automáticamente
   - Sobrescribir solo lo que necesita cambiar
   - Composición de clases para funcionalidad compleja

3. MANTENIBILIDAD:
   - Cambios en una clase no afectan otras (encapsulación)
   - Código organizado en unidades lógicas
   - Fácil de debugear y testear

4. POLIMORFISMO:
   - Tratar objetos de diferentes clases de manera uniforme
   - Métodos virtuales permiten comportamiento específico
   - Interfaces consistentes

5. SOBRECARGA:
   - Operadores intuitivos (==, +, [], etc.)
   - Múltiples constructores según necesidad
   - Código más legible y natural
*/
