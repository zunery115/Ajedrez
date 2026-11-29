#include <iostream>
#include <string>
#include <memory>
#include <array>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif


// CLASE POSICION
class Posicion {
public:
    int fila;   
    int col;   

    // Constructor explícito 
    explicit Posicion(int f = -1, int c = -1) : fila(f), col(c) {}

    // Comprueba si la posición está dentro del tablero
    bool esValida() const { return fila >= 0 && fila < 8 && col >= 0 && col < 8; }

    // Convierte la posición a notación algebraica 
    std::string aNotacion() const {
        if (!esValida()) return "??";
        return std::string(1, 'a' + col) + std::to_string(8 - fila);
    }

    // Convierte una notación a una Posicion
    static Posicion desdeNotacion(const std::string& s) {
        if (s.size() < 2) return Posicion();
        char colc = std::tolower(s[0]);
        char filc = s[1];
        if (colc < 'a' || colc > 'h' || filc < '1' || filc > '8') return Posicion();
        int col = colc - 'a';
        int fila = 8 - (filc - '0');
        return Posicion(fila, col);
    }

    // Operadores sobrecargados 
    bool operator==(const Posicion& o) const { return fila == o.fila && col == o.col; }
    bool operator!=(const Posicion& o) const { return !(*this == o); }
    Posicion operator+(const std::pair<int, int>& d) const { return Posicion(fila + d.first, col + d.second); }

    // Friend para poder imprimir la posición
    friend std::ostream& operator<<(std::ostream& os, const Posicion& p) {
        return os << p.aNotacion();
    }
};

int main() {

    return 0;
}
