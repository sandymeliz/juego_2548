#!/bin/bash

# Script de instalación para Fibonacci 2048

echo "=================================="
echo "  FIBONACCI 2048 - Instalación"
echo "=================================="
echo ""

# Verificar si ncurses está instalado
echo "Verificando dependencias..."
if ! ldconfig -p | grep -q libncurses; then
    echo "ERROR: ncurses no está instalado"
    echo "Instala ncurses con:"
    echo "  Ubuntu/Debian: sudo apt-get install libncurses5-dev"
    echo "  Fedora: sudo dnf install ncurses-devel"
    echo "  macOS: brew install ncurses"
    exit 1
fi

echo "✓ ncurses detectado"
echo ""

# Verificar compilador
if ! command -v g++ &> /dev/null; then
    echo "ERROR: g++ no está instalado"
    echo "Instala g++ con:"
    echo "  Ubuntu/Debian: sudo apt-get install g++"
    echo "  Fedora: sudo dnf install gcc-c++"
    echo "  macOS: xcode-select --install"
    exit 1
fi

echo "✓ g++ detectado"
echo ""

# Compilar
echo "Compilando Fibonacci 2048..."
if g++ -std=c++11 -Wall -Wextra -o fibonacci fibonacci_poo.cpp -lncurses; then
    echo "✓ Compilación exitosa"
    echo ""
    echo "=================================="
    echo "  Instalación completada"
    echo "=================================="
    echo ""
    echo "Para jugar, ejecuta:"
    echo "  ./fibonacci"
    echo ""
    echo "Archivos generados:"
    echo "  - fibonacci (ejecutable)"
    echo "  - mejor_puntaje.dat (tu récord)"
    echo "  - partida.sav (partida guardada)"
    echo ""
else
    echo "✗ Error en la compilación"
    exit 1
fi
