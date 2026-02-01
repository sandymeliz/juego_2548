#include <ncurses.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

// =====================================================
// ENUMERACIONES
// =====================================================
enum Dificultad { FACIL, MEDIO, DIFICIL };
enum Tema { CLASICO, NEON, MINIMAL };

// =====================================================
// CLASE BASE: Celda (uso de sobrecarga de operadores)
// =====================================================
class Celda {
protected:
    int valor;
    int fila;
    int columna;
    
public:
    Celda() : valor(0), fila(0), columna(0) {}
    Celda(int v, int f, int c) : valor(v), fila(f), columna(c) {}
    
    // Sobrecarga de operadores
    bool operator==(const Celda& otra) const {
        return valor == otra.valor;
    }
    
    bool operator!=(const Celda& otra) const {
        return valor != otra.valor;
    }
    
    bool operator<(const Celda& otra) const {
        return valor < otra.valor;
    }
    
    bool operator>(const Celda& otra) const {
        return valor > otra.valor;
    }
    
    Celda operator+(const Celda& otra) const {
        return Celda(valor + otra.valor, fila, columna);
    }
    
    // Getters y setters
    int getValor() const { return valor; }
    void setValor(int v) { valor = v; }
    int getFila() const { return fila; }
    int getColumna() const { return columna; }
    void setPosicion(int f, int c) { fila = f; columna = c; }
    
    bool estaVacia() const { return valor == 0; }
    
    virtual ~Celda() {}
};

// =====================================================
// CLASE DERIVADA: CeldaFibonacci (herencia)
// =====================================================
class CeldaFibonacci : public Celda {
private:
    static vector<int> secuenciaFib;
    bool recienFusionada;
    
public:
    CeldaFibonacci() : Celda(), recienFusionada(false) {
        if (secuenciaFib.empty()) {
            inicializarSecuencia();
        }
    }
    
    CeldaFibonacci(int v, int f, int c) : Celda(v, f, c), recienFusionada(false) {
        if (secuenciaFib.empty()) {
            inicializarSecuencia();
        }
    }
    
    static void inicializarSecuencia() {
        secuenciaFib.clear();
        int a = 1, b = 2;
        secuenciaFib.push_back(1);
        secuenciaFib.push_back(2);
        while (b < 10000) {
            int sig = a + b;
            secuenciaFib.push_back(sig);
            a = b;
            b = sig;
        }
    }
    
    bool esFibonacci() const {
        return find(secuenciaFib.begin(), secuenciaFib.end(), valor) != secuenciaFib.end();
    }
    
    bool puedesFusionarCon(const CeldaFibonacci& otra) const {
        if (valor == 0 || otra.valor == 0) return false;
        if (valor == 1 && otra.valor == 1) return true;
        
        auto itA = find(secuenciaFib.begin(), secuenciaFib.end(), valor);
        auto itB = find(secuenciaFib.begin(), secuenciaFib.end(), otra.valor);
        
        if (itA != secuenciaFib.end() && itB != secuenciaFib.end()) {
            int distancia = abs(distance(secuenciaFib.begin(), itA) - 
                               distance(secuenciaFib.begin(), itB));
            return distancia == 1;
        }
        return false;
    }
    
    CeldaFibonacci fusionarCon(const CeldaFibonacci& otra) {
        int nuevoValor = valor + otra.valor;
        CeldaFibonacci resultado(nuevoValor, fila, columna);
        resultado.marcarFusionada();
        return resultado;
    }
    
    void marcarFusionada() { recienFusionada = true; }
    void limpiarMarca() { recienFusionada = false; }
    bool fueRecienFusionada() const { return recienFusionada; }
    
    int obtenerIndiceFibonacci() const {
        auto it = find(secuenciaFib.begin(), secuenciaFib.end(), valor);
        if (it != secuenciaFib.end()) {
            return distance(secuenciaFib.begin(), it);
        }
        return -1;
    }
};

// Inicialización del miembro estático
vector<int> CeldaFibonacci::secuenciaFib;

// =====================================================
// CLASE: MatrizJuego (manejo de vectores bidimensionales)
// =====================================================
class MatrizJuego {
private:
    vector<vector<CeldaFibonacci>> matriz;
    int dimension;
    
public:
    MatrizJuego(int dim = 4) : dimension(dim) {
        matriz.resize(dimension);
        for (int i = 0; i < dimension; i++) {
            matriz[i].resize(dimension);
            for (int j = 0; j < dimension; j++) {
                matriz[i][j] = CeldaFibonacci(0, i, j);
            }
        }
    }
    
    // Sobrecarga del operador []
    vector<CeldaFibonacci>& operator[](int indice) {
        return matriz[indice];
    }
    
    const vector<CeldaFibonacci>& operator[](int indice) const {
        return matriz[indice];
    }
    
    int getDimension() const { return dimension; }
    
    vector<pair<int, int>> obtenerCeldasVacias() const {
        vector<pair<int, int>> vacias;
        for (int i = 0; i < dimension; i++) {
            for (int j = 0; j < dimension; j++) {
                if (matriz[i][j].estaVacia()) {
                    vacias.push_back({i, j});
                }
            }
        }
        return vacias;
    }
    
    bool estaLlena() const {
        return obtenerCeldasVacias().empty();
    }
    
    void limpiarMarcasFusion() {
        for (int i = 0; i < dimension; i++) {
            for (int j = 0; j < dimension; j++) {
                matriz[i][j].limpiarMarca();
            }
        }
    }
    
    bool hayMovimientosPosibles() const {
        // Verificar celdas vacías
        if (!estaLlena()) return true;
        
        // Verificar fusiones posibles
        for (int i = 0; i < dimension; i++) {
            for (int j = 0; j < dimension; j++) {
                if (j < dimension - 1 && matriz[i][j].puedesFusionarCon(matriz[i][j + 1])) {
                    return true;
                }
                if (i < dimension - 1 && matriz[i][j].puedesFusionarCon(matriz[i + 1][j])) {
                    return true;
                }
            }
        }
        return false;
    }
    
    void reiniciar() {
        for (int i = 0; i < dimension; i++) {
            for (int j = 0; j < dimension; j++) {
                matriz[i][j].setValor(0);
                matriz[i][j].setPosicion(i, j);
            }
        }
    }
};

// =====================================================
// CLASE BASE: Pantalla (para cargar archivos)
// =====================================================
class Pantalla {
protected:
    vector<string> contenido;
    string nombreArchivo;
    
public:
    Pantalla(const string& archivo) : nombreArchivo(archivo) {}
    
    virtual bool cargar() {
        ifstream file(nombreArchivo);
        if (!file.is_open()) {
            return false;
        }
        
        contenido.clear();
        string linea;
        while (getline(file, linea)) {
            contenido.push_back(linea);
        }
        file.close();
        return true;
    }
    
    virtual void mostrar(int startY = 0, int colorPair = 1) const {
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        int y = startY;
        for (const auto& linea : contenido) {
            int x = (cols - linea.length()) / 2;
            if (x < 0) x = 0;
            
            attron(COLOR_PAIR(colorPair));
            mvprintw(y, x, "%s", linea.c_str());
            attroff(COLOR_PAIR(colorPair));
            y++;
            
            if (y >= rows) break;
        }
    }
    
    const vector<string>& getContenido() const { return contenido; }
    int getAltura() const { return contenido.size(); }
    
    virtual ~Pantalla() {}
};

// =====================================================
// CLASES DERIVADAS: Pantallas específicas (herencia)
// =====================================================
class PantallaInicio : public Pantalla {
public:
    PantallaInicio() : Pantalla("inicio.txt") {}
    
    bool cargar() override {
        if (!Pantalla::cargar()) {
            generarDefault();
            return false;
        }
        return true;
    }
    
private:
    void generarDefault() {
        contenido = {"NO HAY ARCHIVO!"};
    }
};

class PantallaVictoria : public Pantalla {
public:
    PantallaVictoria() : Pantalla("victoria.txt") {}
    
    bool cargar() override {
        if (!Pantalla::cargar()) {
            generarDefault();
            return false;
        }
        return true;
    }
    
private:
    void generarDefault() {
        contenido = {"NO HAY ARCHIVO!"};
    }
};

class PantallaGameOver : public Pantalla {
public:
    PantallaGameOver() : Pantalla("gameover.txt") {}
    
    bool cargar() override {
        if (!Pantalla::cargar()) {
            generarDefault();
            return false;
        }
        return true;
    }
    
private:
    void generarDefault() {
        contenido = {"NO HAY ARCHIVO!"};
    }
};

// =====================================================
// CLASE: Estadisticas (uso de vectores para historial)
// =====================================================
class Estadisticas {
private:
    int puntaje;
    int mejorPuntaje;
    int movimientos;
    int fusiones;
    steady_clock::time_point tiempoInicio;
    vector<int> historialPuntajes;
    
public:
    Estadisticas() : puntaje(0), mejorPuntaje(0), movimientos(0), fusiones(0) {
        cargarMejorPuntaje();
        tiempoInicio = steady_clock::now();
    }
    
    void reiniciar() {
        if (puntaje > 0) {
            historialPuntajes.push_back(puntaje);
        }
        puntaje = 0;
        movimientos = 0;
        fusiones = 0;
        tiempoInicio = steady_clock::now();
    }
    
    void agregarPuntos(int puntos) {
        puntaje += puntos;
        if (puntaje > mejorPuntaje) {
            mejorPuntaje = puntaje;
            guardarMejorPuntaje();
        }
    }
    
    void incrementarMovimientos() { movimientos++; }
    void incrementarFusiones() { fusiones++; }
    
    int getPuntaje() const { return puntaje; }
    int getMejorPuntaje() const { return mejorPuntaje; }
    int getMovimientos() const { return movimientos; }
    int getFusiones() const { return fusiones; }
    
    string getTiempoTranscurrido() const {
        auto ahora = steady_clock::now();
        int segundos = duration_cast<seconds>(ahora - tiempoInicio).count();
        int mins = segundos / 60;
        int secs = segundos % 60;
        
        stringstream ss;
        ss << setfill('0') << setw(2) << mins << ":" << setw(2) << secs;
        return ss.str();
    }
    
    vector<int> getHistorial() const { return historialPuntajes; }
    
    void setPuntaje(int p) { puntaje = p; }
    void setMovimientos(int m) { movimientos = m; }
    void setFusiones(int f) { fusiones = f; }
    
private:
    void cargarMejorPuntaje() {
        ifstream file("mejor_puntaje.dat");
        if (file.is_open()) {
            file >> mejorPuntaje;
            file.close();
        }
    }
    
    void guardarMejorPuntaje() {
        ofstream file("mejor_puntaje.dat");
        if (file.is_open()) {
            file << mejorPuntaje;
            file.close();
        }
    }
};

// =====================================================
// CLASE: ConfiguracionVisual (manejo de temas)
// =====================================================
class ConfiguracionVisual {
private:
    Tema temaActual;
    
public:
    ConfiguracionVisual(Tema tema = CLASICO) : temaActual(tema) {}
    
    void inicializarColores() {
        if (!has_colors()) return;
        
        start_color();
        
        switch (temaActual) {
            case NEON:
                init_pair(1, COLOR_BLACK, COLOR_BLACK);
                init_pair(2, COLOR_CYAN, COLOR_BLACK);
                init_pair(3, COLOR_BLUE, COLOR_BLACK);
                init_pair(4, COLOR_GREEN, COLOR_BLACK);
                init_pair(5, COLOR_YELLOW, COLOR_BLACK);
                init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
                init_pair(7, COLOR_RED, COLOR_BLACK);
                init_pair(8, COLOR_WHITE, COLOR_BLACK);
                break;
                
            case MINIMAL:
                init_pair(1, COLOR_WHITE, COLOR_BLACK);
                init_pair(2, COLOR_WHITE, COLOR_BLACK);
                init_pair(3, COLOR_WHITE, COLOR_BLACK);
                init_pair(4, COLOR_WHITE, COLOR_BLACK);
                init_pair(5, COLOR_WHITE, COLOR_BLACK);
                init_pair(6, COLOR_WHITE, COLOR_BLACK);
                init_pair(7, COLOR_WHITE, COLOR_BLACK);
                init_pair(8, COLOR_WHITE, COLOR_BLACK);
                break;
                
            default: // CLASICO
                init_pair(1, COLOR_WHITE, COLOR_BLACK);
                init_pair(2, COLOR_CYAN, COLOR_BLACK);
                init_pair(3, COLOR_BLUE, COLOR_BLACK);
                init_pair(4, COLOR_GREEN, COLOR_BLACK);
                init_pair(5, COLOR_YELLOW, COLOR_BLACK);
                init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
                init_pair(7, COLOR_RED, COLOR_BLACK);
                init_pair(8, COLOR_WHITE, COLOR_BLACK);
                break;
        }
    }
    
    int obtenerColorParaCelda(int valor) const {
        if (valor == 0) return 1;
        if (valor == 1) return 2;
        if (valor == 2) return 3;
        if (valor == 3) return 4;
        if (valor == 5) return 5;
        if (valor == 8) return 6;
        if (valor >= 13) return 7;
        return 8;
    }
    
    void cambiarTema() {
        temaActual = (Tema)((temaActual + 1) % 3);
        inicializarColores();
    }
    
    Tema getTemaActual() const { return temaActual; }
    string getNombreTema() const {
        switch (temaActual) {
            case NEON: return "NEON";
            case MINIMAL: return "MINIMAL";
            default: return "CLASICO";
        }
    }
};

// =====================================================
// CLASE PRINCIPAL: JuegoFibonacci
// =====================================================
class JuegoFibonacci {
private:
    MatrizJuego tablero;
    Estadisticas stats;
    ConfiguracionVisual config;
    Dificultad dificultad;
    
    PantallaInicio pantallaInicio;
    PantallaVictoria pantallaVictoria;
    PantallaGameOver pantallaGameOver;
    
    bool juegoTerminado;
    bool victoria;
    bool mostrarInstrucciones;
    
public:
    JuegoFibonacci(Dificultad dif, Tema tema) 
        : tablero(4), config(tema), dificultad(dif),
          juegoTerminado(false), victoria(false), mostrarInstrucciones(true) {
        
        CeldaFibonacci::inicializarSecuencia();
        
        // Cargar pantallas
        pantallaInicio.cargar();
        pantallaVictoria.cargar();
        pantallaGameOver.cargar();
        
        inicializarNcurses();
        iniciarJuego();
    }
    
    ~JuegoFibonacci() {
        endwin();
    }
    
    void inicializarNcurses() {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
        config.inicializarColores();
    }
    
    void iniciarJuego() {
        tablero.reiniciar();
        stats.reiniciar();
        juegoTerminado = false;
        victoria = false;
        
        agregarNumeroAleatorio();
        agregarNumeroAleatorio();
    }
    
    void agregarNumeroAleatorio() {
        vector<pair<int, int>> vacias = tablero.obtenerCeldasVacias();
        if (vacias.empty()) return;
        
        int idx = rand() % vacias.size();
        int valor = determinarValorNuevo();
        
        tablero[vacias[idx].first][vacias[idx].second].setValor(valor);
    }
    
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
        }
        return 1;
    }
    
    bool mover(int direccion) {
        if (juegoTerminado || victoria) return false;
        
        bool huboMovimiento = false;
        tablero.limpiarMarcasFusion();
        
        switch (direccion) {
            case KEY_UP:
            case 'w':
            case 'W':
                huboMovimiento = moverArriba();
                break;
            case KEY_DOWN:
            case 's':
            case 'S':
                huboMovimiento = moverAbajo();
                break;
            case KEY_LEFT:
            case 'a':
            case 'A':
                huboMovimiento = moverIzquierda();
                break;
            case KEY_RIGHT:
            case 'd':
            case 'D':
                huboMovimiento = moverDerecha();
                break;
        }
        
        if (huboMovimiento) {
            stats.incrementarMovimientos();
            agregarNumeroAleatorio();
            verificarEstadoJuego();
        }
        
        return huboMovimiento;
    }
    
    bool moverIzquierda() {
        bool movio = false;
        for (int i = 0; i < 4; i++) {
            vector<CeldaFibonacci> linea = procesarLinea(tablero[i]);
            for (int j = 0; j < 4; j++) {
                if (tablero[i][j].getValor() != linea[j].getValor()) {
                    movio = true;
                }
                tablero[i][j].setValor(linea[j].getValor());
            }
        }
        return movio;
    }
    
    bool moverDerecha() {
        bool movio = false;
        for (int i = 0; i < 4; i++) {
            vector<CeldaFibonacci> linea;
            for (int j = 3; j >= 0; j--) {
                linea.push_back(tablero[i][j]);
            }
            linea = procesarLinea(linea);
            for (int j = 0; j < 4; j++) {
                if (tablero[i][3 - j].getValor() != linea[j].getValor()) {
                    movio = true;
                }
                tablero[i][3 - j].setValor(linea[j].getValor());
            }
        }
        return movio;
    }
    
    bool moverArriba() {
        bool movio = false;
        for (int j = 0; j < 4; j++) {
            vector<CeldaFibonacci> columna;
            for (int i = 0; i < 4; i++) {
                columna.push_back(tablero[i][j]);
            }
            columna = procesarLinea(columna);
            for (int i = 0; i < 4; i++) {
                if (tablero[i][j].getValor() != columna[i].getValor()) {
                    movio = true;
                }
                tablero[i][j].setValor(columna[i].getValor());
            }
        }
        return movio;
    }
    
    bool moverAbajo() {
        bool movio = false;
        for (int j = 0; j < 4; j++) {
            vector<CeldaFibonacci> columna;
            for (int i = 3; i >= 0; i--) {
                columna.push_back(tablero[i][j]);
            }
            columna = procesarLinea(columna);
            for (int i = 0; i < 4; i++) {
                if (tablero[3 - i][j].getValor() != columna[i].getValor()) {
                    movio = true;
                }
                tablero[3 - i][j].setValor(columna[i].getValor());
            }
        }
        return movio;
    }
    
    vector<CeldaFibonacci> procesarLinea(vector<CeldaFibonacci>& linea) {
        // Compactar (eliminar vacíos)
        vector<CeldaFibonacci> compactada;
        for (auto& celda : linea) {
            if (!celda.estaVacia()) {
                compactada.push_back(celda);
            }
        }
        
        // Fusionar
        for (size_t i = 0; i < compactada.size(); i++) {
            if (i + 1 < compactada.size()) {
                if (compactada[i].puedesFusionarCon(compactada[i + 1])) {
                    int nuevoValor = compactada[i].getValor() + compactada[i + 1].getValor();
                    compactada[i].setValor(nuevoValor);
                    compactada[i].marcarFusionada();
                    stats.agregarPuntos(nuevoValor);
                    stats.incrementarFusiones();
                    
                    if (nuevoValor == 2584) {
                        victoria = true;
                    }
                    
                    compactada.erase(compactada.begin() + i + 1);
                }
            }
        }
        
        // Rellenar con vacíos
        while (compactada.size() < 4) {
            compactada.push_back(CeldaFibonacci(0, 0, 0));
        }
        
        return compactada;
    }
    
    void verificarEstadoJuego() {
        if (!tablero.hayMovimientosPosibles()) {
            juegoTerminado = true;
        }
    }
    
    void dibujar() {
        erase();
        
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        if (mostrarInstrucciones) {
            pantallaInicio.mostrar(2, 2);
            
            attron(COLOR_PAIR(5));
            string msg = "Nivel: " + obtenerNombreDificultad() + " | Tema: " + config.getNombreTema();
            mvprintw(rows - 2, (cols - msg.length()) / 2, "%s", msg.c_str());
            attroff(COLOR_PAIR(5));
            
            refresh();
            return;
        }
        
        if (victoria) {
            pantallaVictoria.mostrar(5, 4);
            mostrarEstadisticasFinales(15);
            refresh();
            return;
        }
        
        if (juegoTerminado) {
            pantallaGameOver.mostrar(5, 7);
            mostrarEstadisticasFinales(15);
            refresh();
            return;
        }
        
        // Dibujar interfaz de juego
        dibujarInterfazJuego();
        refresh();
    }
    
    void dibujarInterfazJuego() {
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        // Título
        attron(COLOR_PAIR(5));
        string titulo = "==== F I B - 48 ====";
        mvprintw(1, (cols - titulo.length()) / 2, "%s", titulo.c_str());
        attroff(COLOR_PAIR(5));
        
        // Estadísticas
        int statY = 3;
        attron(COLOR_PAIR(2));
        mvprintw(statY, 2, "Puntaje: %d", stats.getPuntaje());
        mvprintw(statY + 1, 2, "Record:  %d", stats.getMejorPuntaje());
        mvprintw(statY + 2, 2, "Tiempo:  %s", stats.getTiempoTranscurrido().c_str());
        mvprintw(statY + 3, 2, "Movs:    %d", stats.getMovimientos());
        mvprintw(statY + 4, 2, "Fusiones:%d", stats.getFusiones());
        attroff(COLOR_PAIR(2));
        
        // Tablero
        int boardY = (rows - 17) / 2;
        int boardX = (cols - 33) / 2;
        
        dibujarTablero(boardY, boardX);
        
        // Controles
        int ctrlY = boardY + 18;
        attron(COLOR_PAIR(1));
        mvprintw(ctrlY, (cols - 40) / 2, "Flechas/WASD:Mover | G:Guardar | C:Cargar");
        mvprintw(ctrlY + 1, (cols - 40) / 2, "R:Reiniciar | T:Tema | Q:Salir");
        attroff(COLOR_PAIR(1));
    }
    
    void dibujarTablero(int startY, int startX) {
        // Marco superior
        attron(COLOR_PAIR(1));
        mvprintw(startY, startX, "+-------+-------+-------+-------+");
        
        for (int i = 0; i < 4; i++) {
            // Fila de celdas
            for (int row = 0; row < 3; row++) {
                mvprintw(startY + 1 + i * 4 + row, startX, "|");
                for (int j = 0; j < 4; j++) {
                    int valor = tablero[i][j].getValor();
                    int color = config.obtenerColorParaCelda(valor);
                    
                    if (row == 1 && valor != 0) {
                        attron(COLOR_PAIR(color) | A_BOLD);
                        mvprintw(startY + 1 + i * 4 + row, startX + 1 + j * 8, " %5d ", valor);
                        attroff(COLOR_PAIR(color) | A_BOLD);
                    } else {
                        mvprintw(startY + 1 + i * 4 + row, startX + 1 + j * 8, "       ");
                    }
                    
                    attron(COLOR_PAIR(1));
                    mvprintw(startY + 1 + i * 4 + row, startX + 8 + j * 8, "|");
                }
            }
            
            // Separador
            if (i < 3) {
                mvprintw(startY + 4 + i * 4, startX, "+-------+-------+-------+-------+");
            }
        }
        
        // Marco inferior
        mvprintw(startY + 16, startX, "+-------+-------+-------+-------+");
        attroff(COLOR_PAIR(1));
    }
    
    void mostrarEstadisticasFinales(int startY) {
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        attron(COLOR_PAIR(3));
        string stat1 = "Puntaje: " + to_string(stats.getPuntaje());
        string stat2 = "Movimientos: " + to_string(stats.getMovimientos());
        string stat3 = "Tiempo: " + stats.getTiempoTranscurrido();
        
        mvprintw(startY, (cols - stat1.length()) / 2, "%s", stat1.c_str());
        mvprintw(startY + 1, (cols - stat2.length()) / 2, "%s", stat2.c_str());
        mvprintw(startY + 2, (cols - stat3.length()) / 2, "%s", stat3.c_str());
        
        if (stats.getPuntaje() == stats.getMejorPuntaje() && stats.getPuntaje() > 0) {
            attron(A_BOLD);
            string record = "*** NUEVO RECORD ***";
            mvprintw(startY + 4, (cols - record.length()) / 2, "%s", record.c_str());
            attroff(A_BOLD);
        }
        attroff(COLOR_PAIR(3));
    }
    
    string obtenerNombreDificultad() const {
        switch (dificultad) {
            case FACIL: return "Aprendiz";
            case MEDIO: return "Matematico";
            case DIFICIL: return "Caos";
        }
        return "Desconocido";
    }
    
    void guardarPartida() {
        ofstream file("partida.sav");
        if (!file.is_open()) return;
        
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
        
        mostrarNotificacion("Partida guardada!");
    }
    
    void cargarPartida() {
        ifstream file("partida.sav");
        if (!file.is_open()) {
            mostrarNotificacion("No hay partida guardada");
            return;
        }
        
        int dif, punt, movs, fus;
        file >> dif >> punt >> movs >> fus;
        
        dificultad = (Dificultad)dif;
        stats.setPuntaje(punt);
        stats.setMovimientos(movs);
        stats.setFusiones(fus);
        
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                int val;
                file >> val;
                tablero[i][j].setValor(val);
            }
        }
        file.close();
        
        juegoTerminado = false;
        victoria = false;
        
        mostrarNotificacion("Partida cargada!");
    }
    
    void mostrarNotificacion(const string& mensaje) {
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        attron(COLOR_PAIR(4) | A_BOLD);
        mvprintw(rows - 1, (cols - mensaje.length()) / 2, "%s", mensaje.c_str());
        attroff(COLOR_PAIR(4) | A_BOLD);
        refresh();
        napms(1000);
    }
    
    void procesarTecla(int ch) {
        if (mostrarInstrucciones) {
            if (ch == 10 || ch == ' ') { // ENTER o ESPACIO
                mostrarInstrucciones = false;
            } else if (ch == 'q' || ch == 'Q') {
                juegoTerminado = true;
            }
            return;
        }
        
        if (victoria || juegoTerminado) {
            if (ch == 'r' || ch == 'R') {
                iniciarJuego();
            } else if (ch == 'q' || ch == 'Q') {
                // Mantener terminado para salir
            }
            return;
        }
        
        switch (ch) {
            case 'g':
            case 'G':
                guardarPartida();
                break;
            case 'c':
            case 'C':
                cargarPartida();
                break;
            case 't':
            case 'T':
                config.cambiarTema();
                mostrarNotificacion("Tema: " + config.getNombreTema());
                break;
            case 'r':
            case 'R':
                iniciarJuego();
                break;
            case 'q':
            case 'Q':
                juegoTerminado = true;
                break;
            default:
                mover(ch);
                break;
        }
    }
    
    bool debeTerminar() const {
        return juegoTerminado && !victoria;
    }
    
    void ejecutar() {
        while (true) {
            dibujar();
            int ch = getch();
            
            procesarTecla(ch);
            
            if (ch == 'q' || ch == 'Q') {
                if (!mostrarInstrucciones && (victoria || juegoTerminado)) {
                    break;
                } else if (mostrarInstrucciones) {
                    break;
                }
            }
        }
    }
};

// =====================================================
// MENÚ PRINCIPAL
// =====================================================
pair<Dificultad, Tema> mostrarMenuPrincipal() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    start_color();
    
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_CYAN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    
    int opcionDif = 0;
    int opcionTema = 0;
    int pantalla = 0;
    
    while (true) {
        erase();
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        attron(COLOR_PAIR(3) | A_BOLD);
        string titulo = "==== F I B - 48 ====";
        mvprintw(2, (cols - titulo.length()) / 2, "%s", titulo.c_str());
        attroff(COLOR_PAIR(3) | A_BOLD);
        
        if (pantalla == 0) {
            attron(COLOR_PAIR(2));
            mvprintw(5, (cols - 30) / 2, "Selecciona Dificultad:");
            attroff(COLOR_PAIR(2));
            
            if (opcionDif == 0) attron(A_REVERSE);
            mvprintw(7, (cols - 30) / 2, "  > Aprendiz (Facil)");
            if (opcionDif == 0) attroff(A_REVERSE);
            
            if (opcionDif == 1) attron(A_REVERSE);
            mvprintw(8, (cols - 30) / 2, "  > Matematico (Medio)");
            if (opcionDif == 1) attroff(A_REVERSE);
            
            if (opcionDif == 2) attron(A_REVERSE);
            mvprintw(9, (cols - 30) / 2, "  > Caos (Dificil)");
            if (opcionDif == 2) attroff(A_REVERSE);
            
            mvprintw(12, (cols - 40) / 2, "ENTER para continuar");
        } else {
            attron(COLOR_PAIR(2));
            mvprintw(5, (cols - 30) / 2, "Selecciona Tema:");
            attroff(COLOR_PAIR(2));
            
            if (opcionTema == 0) attron(A_REVERSE);
            mvprintw(7, (cols - 30) / 2, "  > Clasico");
            if (opcionTema == 0) attroff(A_REVERSE);
            
            if (opcionTema == 1) attron(A_REVERSE);
            mvprintw(8, (cols - 30) / 2, "  > Neon");
            if (opcionTema == 1) attroff(A_REVERSE);
            
            if (opcionTema == 2) attron(A_REVERSE);
            mvprintw(9, (cols - 30) / 2, "  > Minimal");
            if (opcionTema == 2) attroff(A_REVERSE);
            
            mvprintw(12, (cols - 40) / 2, "ENTER: Jugar | ESC: Volver");
        }
        
        refresh();
        int ch = getch();
        
        if (pantalla == 0) {
            if (ch == KEY_UP && opcionDif > 0) opcionDif--;
            else if (ch == KEY_DOWN && opcionDif < 2) opcionDif++;
            else if (ch == 10) pantalla = 1;
        } else {
            if (ch == KEY_UP && opcionTema > 0) opcionTema--;
            else if (ch == KEY_DOWN && opcionTema < 2) opcionTema++;
            else if (ch == 10) break;
            else if (ch == 27) pantalla = 0;
        }
    }
    
    endwin();
    
    Dificultad dif = (Dificultad)opcionDif;
    Tema tema = (Tema)opcionTema;
    
    return {dif, tema};
}

// =====================================================
// MAIN
// =====================================================
int main() {
    srand(time(0));
    
    auto config = mostrarMenuPrincipal();
    
    JuegoFibonacci juego(config.first, config.second);
    juego.ejecutar();
    
    return 0;
}
