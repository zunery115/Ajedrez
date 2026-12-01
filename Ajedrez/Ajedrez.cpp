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

using std::string;
using std::cout;
using std::endl;
using std::ostream;

// ============================================================
// POSICION
// Una casilla del tablero
// ============================================================
class Posicion {
public:
    int fila;   // de 0 a 7 (0 arriba, 7 abajo)
    int col;    // de 0 a 7 (0 = a, 7 = h)

    explicit Posicion(int f = -1, int c = -1) : fila(f), col(c) {}

    // ¿Está dentro del tablero?
    bool esValida() const { return fila >= 0 && fila < 8 && col >= 0 && col < 8; }

    // Convierte a notación tipo "e4"
    string aNotacion() const {
        if (!esValida()) return "??";
        return string(1, 'a' + col) + std::to_string(8 - fila);
    }

    // Convierte "e2" a una Posicion
    static Posicion desdeNotacion(const string& s) {
        if (s.size() < 2) return Posicion();
        char colc = std::tolower(s[0]);
        char filc = s[1];
        if (colc < 'a' || colc > 'h' || filc < '1' || filc > '8') return Posicion();
        int col = colc - 'a';
        int fila = 8 - (filc - '0');
        return Posicion(fila, col);
    }

    bool operator==(const Posicion& o) const { return fila == o.fila && col == o.col; }
    bool operator!=(const Posicion& o) const { return !(*this == o); }
    Posicion operator+(const std::pair<int, int>& d) const { return Posicion(fila + d.first, col + d.second); }

    friend ostream& operator<<(ostream& os, const Posicion& p) {
        return os << p.aNotacion();
    }
};

// Color de las piezas
enum class Color { Blanco, Negro };

class Tablero; // para que las piezas conozcan el tablero

// ============================================================
// PIEZA (clase base)
// Todas las piezas heredan de aquí
// ============================================================
class Pieza {
protected:
    Color color_;
    Posicion pos_;
    bool seMovio_ = false;  // para saber si el peón ya se movió

public:
    explicit Pieza(Color c, Posicion p) : color_(c), pos_(p) {}
    virtual ~Pieza() = default;

    Color color() const { return color_; }
    Posicion posicion() const { return pos_; }
    void setPosicion(Posicion p) { pos_ = p; seMovio_ = true; }
    bool seMovio() const { return seMovio_; }

    virtual string simbolo() const = 0;
    virtual string nombre() const = 0;
    virtual bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const = 0;

    static int piezasVivas;
};
int Pieza::piezasVivas = 0;

// ============================================================
// LAS 6 PIEZAS
// ============================================================
class Peon : public Pieza {
public:
    Peon(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♙" : "♟"; }
    string nombre() const override { return "Peon"; }
    bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const override;
};

class Torre : public Pieza {
public:
    Torre(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♖" : "♜"; }
    string nombre() const override { return "Torre"; }
    bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const override;
};

class Caballo : public Pieza {
public:
    Caballo(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♘" : "♞"; }
    string nombre() const override { return "Caballo"; }
    bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const override;
};

class Alfil : public Pieza {
public:
    Alfil(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♗" : "♝"; }
    string nombre() const override { return "Alfil"; }
    bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const override;
};

class Reina : public Pieza {
public:
    Reina(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♕" : "♛"; }
    string nombre() const override { return "Reina"; }
    bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const override;
};

class Rey : public Pieza {
public:
    Rey(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♔" : "♚"; }
    string nombre() const override { return "Rey"; }
    bool movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const override;
};

// ============================================================
// TABLERO
// Guarda las 64 casillas y las piezas
// ============================================================
class Tablero {
private:
    std::array<std::array<std::unique_ptr<Pieza>, 8>, 8> casillas_;

public:
    Tablero() = default;

    // Pone las 32 piezas en su lugar inicial
    void inicializar() {
        for (auto& fila : casillas_)
            for (auto& c : fila)
                c.reset();

        // Peones
        for (int c = 0; c < 8; ++c) {
            casillas_[1][c] = std::make_unique<Peon>(Color::Negro, Posicion(1, c));
            casillas_[6][c] = std::make_unique<Peon>(Color::Blanco, Posicion(6, c));
        }

        // Piezas negras (arriba)
        casillas_[0][0] = std::make_unique<Torre>(Color::Negro, Posicion(0, 0));
        casillas_[0][1] = std::make_unique<Caballo>(Color::Negro, Posicion(0, 1));
        casillas_[0][2] = std::make_unique<Alfil>(Color::Negro, Posicion(0, 2));
        casillas_[0][3] = std::make_unique<Reina>(Color::Negro, Posicion(0, 3));
        casillas_[0][4] = std::make_unique<Rey>(Color::Negro, Posicion(0, 4));
        casillas_[0][5] = std::make_unique<Alfil>(Color::Negro, Posicion(0, 5));
        casillas_[0][6] = std::make_unique<Caballo>(Color::Negro, Posicion(0, 6));
        casillas_[0][7] = std::make_unique<Torre>(Color::Negro, Posicion(0, 7));

        // Piezas blancas (abajo)
        casillas_[7][0] = std::make_unique<Torre>(Color::Blanco, Posicion(7, 0));
        casillas_[7][1] = std::make_unique<Caballo>(Color::Blanco, Posicion(7, 1));
        casillas_[7][2] = std::make_unique<Alfil>(Color::Blanco, Posicion(7, 2));
        casillas_[7][3] = std::make_unique<Reina>(Color::Blanco, Posicion(7, 3));
        casillas_[7][4] = std::make_unique<Rey>(Color::Blanco, Posicion(7, 4));
        casillas_[7][5] = std::make_unique<Alfil>(Color::Blanco, Posicion(7, 5));
        casillas_[7][6] = std::make_unique<Caballo>(Color::Blanco, Posicion(7, 6));
        casillas_[7][7] = std::make_unique<Torre>(Color::Blanco, Posicion(7, 7));

        Pieza::piezasVivas = 32;
    }

    bool hayPieza(Posicion p) const {
        if (!p.esValida()) return false;
        return casillas_[p.fila][p.col] != nullptr;
    }

    Color colorEn(Posicion p) const {
        return casillas_[p.fila][p.col]->color();
    }

    Pieza* piezaEn(Posicion p) const {
        return casillas_[p.fila][p.col].get();
    }

    // Revisa si hay piezas en el camino (torre, alfil, reina)
    bool caminoLibre(Posicion origen, Posicion destino) const {
        int df = destino.fila - origen.fila;
        int dc = destino.col - origen.col;
        int stepF = (df == 0) ? 0 : (df > 0 ? 1 : -1);
        int stepC = (dc == 0) ? 0 : (dc > 0 ? 1 : -1);

        Posicion actual = origen;
        while (true) {
            actual = actual + std::make_pair(stepF, stepC);
            if (actual == destino) break;
            if (hayPieza(actual)) return false;
        }
        return true;
    }

    bool colocar(std::unique_ptr<Pieza> pieza, Posicion p) {
        if (!p.esValida() || hayPieza(p)) return false;
        pieza->setPosicion(p);
        casillas_[p.fila][p.col] = std::move(pieza);
        return true;
    }

    std::unique_ptr<Pieza> retirar(Posicion p) {
        if (!hayPieza(p)) return nullptr;
        return std::move(casillas_[p.fila][p.col]);
    }

    void imprimir() const {
        cout << "\n   a b c d e f g h\n";
        for (int f = 0; f < 8; ++f) {
            cout << 8 - f << "  ";
            for (int c = 0; c < 8; ++c) {
                if (casillas_[f][c])
                    cout << casillas_[f][c]->simbolo() << " ";
                else
                    cout << ". ";
            }
            cout << " " << 8 - f << "\n";
        }
        cout << "   a b c d e f g h\n";
    }
};

// ============================================================
// MOVIMIENTOS DE CADA PIEZA
// ============================================================
bool Peon::movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const {
    if (!destino.esValida()) return false;
    int dir = (color_ == Color::Blanco) ? -1 : 1; // blancas van hacia arriba
    int df = destino.fila - origen.fila;
    int dc = std::abs(destino.col - origen.col);

    // avanza 1
    if (dc == 0 && df == dir && !tablero.hayPieza(destino)) return true;

    // avanza 2 desde inicio
    if (dc == 0 && df == 2 * dir && !seMovio_ && !tablero.hayPieza(destino) &&
        !tablero.hayPieza(Posicion(origen.fila + dir, origen.col))) return true;

    // captura en diagonal
    if (dc == 1 && df == dir && tablero.hayPieza(destino) && tablero.colorEn(destino) != color_) return true;

    return false;
}

bool Torre::movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const {
    if (!destino.esValida() || origen == destino) return false;
    if (origen.fila != destino.fila && origen.col != destino.col) return false;
    return tablero.caminoLibre(origen, destino);
}

bool Caballo::movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const {
    if (!destino.esValida()) return false;
    int df = std::abs(destino.fila - origen.fila);
    int dc = std::abs(destino.col - origen.col);
    return (df == 2 && dc == 1) || (df == 1 && dc == 2);
}

bool Alfil::movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const {
    if (!destino.esValida() || origen == destino) return false;
    if (std::abs(destino.fila - origen.fila) != std::abs(destino.col - origen.col)) return false;
    return tablero.caminoLibre(origen, destino);
}

bool Reina::movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const {
    if (!destino.esValida() || origen == destino) return false;
    bool recto = (origen.fila == destino.fila || origen.col == destino.col);
    bool diagonal = std::abs(destino.fila - origen.fila) == std::abs(destino.col - origen.col);
    if (!recto && !diagonal) return false;
    return tablero.caminoLibre(origen, destino);
}

bool Rey::movimientoValido(Posicion origen, Posicion destino, const Tablero& tablero) const {
    if (!destino.esValida() || origen == destino) return false;
    int df = std::abs(destino.fila - origen.fila);
    int dc = std::abs(destino.col - origen.col);
    return df <= 1 && dc <= 1;
}

// ============================================================
// PARTIDA
// Controla turnos, jaque y mate
// ============================================================
class Partida {
private:
    Tablero tablero_;
    Color turno_ = Color::Blanco;
    bool terminada_ = false;
    string ganador_;

public:
    Partida() { tablero_.inicializar(); }

    // ¿El rey de ese color está en jaque?
    bool estaEnJaque(Color color) const {
        Posicion posRey(-1, -1);
        for (int f = 0; f < 8; ++f) {
            for (int c = 0; c < 8; ++c) {
                Posicion p(f, c);
                if (tablero_.hayPieza(p) && tablero_.piezaEn(p)->nombre() == "Rey" &&
                    tablero_.colorEn(p) == color) {
                    posRey = p;
                    break;
                }
            }
            if (posRey.esValida()) break;
        }
        if (!posRey.esValida()) return true;

        Color enemigo = (color == Color::Blanco) ? Color::Negro : Color::Blanco;
        for (int f = 0; f < 8; ++f) {
            for (int c = 0; c < 8; ++c) {
                Posicion p(f, c);
                if (tablero_.hayPieza(p) && tablero_.colorEn(p) == enemigo) {
                    if (tablero_.piezaEn(p)->movimientoValido(p, posRey, tablero_))
                        return true;
                }
            }
        }
        return false;
    }

    // ¿Es jaque mate?
    bool esJaqueMate(Color color) {
        if (!estaEnJaque(color)) return false;

        for (int f = 0; f < 8; ++f) {
            for (int c = 0; c < 8; ++c) {
                Posicion orig(f, c);
                if (!tablero_.hayPieza(orig) || tablero_.colorEn(orig) != color) continue;

                for (int df = 0; df < 8; ++df) {
                    for (int dc = 0; dc < 8; ++dc) {
                        Posicion dest(df, dc);
                        if (orig == dest) continue;
                        if (!tablero_.piezaEn(orig)->movimientoValido(orig, dest, tablero_)) continue;

                        // simula el movimiento
                        auto capturada = tablero_.retirar(dest);
                        auto pieza = tablero_.retirar(orig);
                        tablero_.colocar(std::move(pieza), dest);

                        bool sigueEnJaque = estaEnJaque(color);

                        // regresa todo a como estaba
                        auto p = tablero_.retirar(dest);
                        tablero_.colocar(std::move(p), orig);
                        if (capturada)
                            tablero_.colocar(std::move(capturada), dest);

                        if (!sigueEnJaque) return false;
                    }
                }
            }
        }
        return true;
    }

    // El juego principal
    void jugar() {
        string entrada;
        cout << "=== AJEDREZ · CHECKMATE (POO) ===\n";
        cout << "Entrada: e2e4\n";
        cout << "Comando: rendirse\n\n";

        while (!terminada_) {
            tablero_.imprimir();
            cout << "\nTurno: " << (turno_ == Color::Blanco ? "Blancas" : "Negras") << "\n";
            cout << "Jugada > ";
            std::getline(std::cin, entrada);

            entrada.erase(std::remove_if(entrada.begin(), entrada.end(), ::isspace), entrada.end());
            if (entrada.empty()) continue;

            if (entrada == "rendirse" || entrada == "abandonar") {
                ganador_ = (turno_ == Color::Blanco) ? "Negras" : "Blancas";
                terminada_ = true;
                cout << ganador_ << " ganan por abandono.\n";
                break;
            }

            if (entrada.size() != 4) {
                cout << "Formato inválido. Ejemplo: e2e4\n";
                continue;
            }

            Posicion origen = Posicion::desdeNotacion(entrada.substr(0, 2));
            Posicion destino = Posicion::desdeNotacion(entrada.substr(2, 2));

            if (!origen.esValida() || !destino.esValida()) {
                cout << "Casillas inválidas.\n";
                continue;
            }

            if (!tablero_.hayPieza(origen) || tablero_.colorEn(origen) != turno_) {
                cout << "No es tu pieza.\n";
                continue;
            }

            // No capturar pieza propia
            if (tablero_.hayPieza(destino) && tablero_.colorEn(destino) == turno_) {
                cout << "No puedes capturar tu propia pieza.\n";
                continue;
            }

            Pieza* pieza = tablero_.piezaEn(origen);
            if (!pieza->movimientoValido(origen, destino, tablero_)) {
                cout << "Movimiento ilegal.\n";
                continue;
            }

            // Simula para ver si deja al rey en jaque
            auto capturada = tablero_.retirar(destino);
            auto movida = tablero_.retirar(origen);
            tablero_.colocar(std::move(movida), destino);

            bool dejaEnJaque = estaEnJaque(turno_);

            if (dejaEnJaque) {
                auto p = tablero_.retirar(destino);
                tablero_.colocar(std::move(p), origen);
                if (capturada) tablero_.colocar(std::move(capturada), destino);
                cout << "Esa jugada deja a tu rey en jaque.\n";
                continue;
            }

            // Cambia de turno
            turno_ = (turno_ == Color::Blanco) ? Color::Negro : Color::Blanco;

            // Revisa jaque o mate al oponente
            if (estaEnJaque(turno_)) {
                if (esJaqueMate(turno_)) {
                    terminada_ = true;
                    ganador_ = (turno_ == Color::Blanco) ? "Negras" : "Blancas";
                    cout << "\n¡¡¡ JAQUE MATE !!! Ganan las " << ganador_ << ".\n";
                }
                else {
                    cout << "¡Jaque!\n";
                }
            }
        }

        tablero_.imprimir();
        cout << "\nPartida terminada.\n";
    }
};

// ============================================================
// MAIN
// ============================================================
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Partida partida;
    partida.jugar();

    return 0;
}

// ============================================================
// EXPLICACIÓN DE VARIABLES (para entender el código)
// ============================================================
/*
o     = origen (casilla de donde sale la pieza)
d     = destino (casilla a donde quiere ir)
p     = posición (una casilla cualquiera)
f     = fila (número de fila 0-7)
c     = columna (número de columna 0-7)
df    = diferencia de fila (destino.fila - origen.fila)
dc    = diferencia de columna (destino.col - origen.col)
dir   = dirección (1 o -1, según si es blanca o negra)
stepF = paso en fila (1, -1 o 0)
stepC = paso en columna (1, -1 o 0)
os    = ostream (para imprimir con <<)
*/