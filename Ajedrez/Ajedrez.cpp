#include <iostream>
#include <string>
#include <memory>
#include <array>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <format>

#ifdef _WIN32
#include <windows.h>
#endif

using std::string;
using std::cout;
using std::endl;
using std::ostream;
using std::format;

// posicion de una casilla
class Posicion {
public:
    int fila;
    int col;

    explicit Posicion(int f = -1, int c = -1) : fila(f), col(c) {}

    bool esValida() const { return fila >= 0 && fila < 8 && col >= 0 && col < 8; }

    string aNotacion() const {
        if (!esValida()) return "??";
        return string(1, 'a' + col) + std::to_string(8 - fila);
    }

    static Posicion desdeNotacion(const string& s) {
        if (s.size() < 2) return Posicion();
        char letra = std::tolower(s[0]);
        char num = s[1];
        if (letra < 'a' || letra > 'h' || num < '1' || num > '8') return Posicion();
        int columna = letra - 'a';
        int fila = 8 - (num - '0');
        return Posicion(fila, columna);
    }

    bool operator==(const Posicion& otra) const { return fila == otra.fila && col == otra.col; }
    bool operator!=(const Posicion& otra) const { return !(*this == otra); }
    Posicion operator+(const std::pair<int, int>& d) const { return Posicion(fila + d.first, col + d.second); }

    friend ostream& operator<<(ostream& os, const Posicion& p) {
        return os << p.aNotacion();
    }
};

enum class Color { Blanco, Negro };

class Tablero;

// clase base de las piezas
class Pieza {
protected:
    Color color_;
    Posicion pos_;
    bool yaSeMovio = false;

public:
    explicit Pieza(Color c, Posicion p) : color_(c), pos_(p) {}
    virtual ~Pieza() = default;

    Color color() const { return color_; }
    Posicion posicion() const { return pos_; }
    void setPosicion(Posicion p) { pos_ = p; yaSeMovio = true; }
    bool seMovio() const { return yaSeMovio; }

    virtual string simbolo() const = 0;
    virtual string nombre() const = 0;
    virtual bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const = 0;

    static int piezasVivas;
};
int Pieza::piezasVivas = 0;

class Peon : public Pieza {
public:
    Peon(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♙" : "♟"; }
    string nombre() const override { return "Peon"; }
    bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const override;
};

class Torre : public Pieza {
public:
    Torre(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♖" : "♜"; }
    string nombre() const override { return "Torre"; }
    bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const override;
};

class Caballo : public Pieza {
public:
    Caballo(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♘" : "♞"; }
    string nombre() const override { return "Caballo"; }
    bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const override;
};

class Alfil : public Pieza {
public:
    Alfil(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♗" : "♝"; }
    string nombre() const override { return "Alfil"; }
    bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const override;
};

class Reina : public Pieza {
public:
    Reina(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♕" : "♛"; }
    string nombre() const override { return "Reina"; }
    bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const override;
};

class Rey : public Pieza {
public:
    Rey(Color c, Posicion p) : Pieza(c, p) {}
    string simbolo() const override { return color_ == Color::Blanco ? "♔" : "♚"; }
    string nombre() const override { return "Rey"; }
    bool movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const override;
};

// el tablero
class Tablero {
private:
    std::array<std::array<std::unique_ptr<Pieza>, 8>, 8> casillas;

public:
    Tablero() = default;

    void inicializar() {
        for (auto& fila : casillas)
            for (auto& casilla : fila)
                casilla.reset();

        // peones
        for (int c = 0; c < 8; ++c) {
            casillas[1][c] = std::make_unique<Peon>(Color::Negro, Posicion(1, c));
            casillas[6][c] = std::make_unique<Peon>(Color::Blanco, Posicion(6, c));
        }

        // negras arriba
        casillas[0][0] = std::make_unique<Torre>(Color::Negro, Posicion(0, 0));
        casillas[0][1] = std::make_unique<Caballo>(Color::Negro, Posicion(0, 1));
        casillas[0][2] = std::make_unique<Alfil>(Color::Negro, Posicion(0, 2));
        casillas[0][3] = std::make_unique<Reina>(Color::Negro, Posicion(0, 3));
        casillas[0][4] = std::make_unique<Rey>(Color::Negro, Posicion(0, 4));
        casillas[0][5] = std::make_unique<Alfil>(Color::Negro, Posicion(0, 5));
        casillas[0][6] = std::make_unique<Caballo>(Color::Negro, Posicion(0, 6));
        casillas[0][7] = std::make_unique<Torre>(Color::Negro, Posicion(0, 7));

        // blancas abajo
        casillas[7][0] = std::make_unique<Torre>(Color::Blanco, Posicion(7, 0));
        casillas[7][1] = std::make_unique<Caballo>(Color::Blanco, Posicion(7, 1));
        casillas[7][2] = std::make_unique<Alfil>(Color::Blanco, Posicion(7, 2));
        casillas[7][3] = std::make_unique<Reina>(Color::Blanco, Posicion(7, 3));
        casillas[7][4] = std::make_unique<Rey>(Color::Blanco, Posicion(7, 4));
        casillas[7][5] = std::make_unique<Alfil>(Color::Blanco, Posicion(7, 5));
        casillas[7][6] = std::make_unique<Caballo>(Color::Blanco, Posicion(7, 6));
        casillas[7][7] = std::make_unique<Torre>(Color::Blanco, Posicion(7, 7));

        Pieza::piezasVivas = 32;
    }

    bool hayPieza(Posicion p) const {
        if (!p.esValida()) return false;
        return casillas[p.fila][p.col] != nullptr;
    }

    Color colorEn(Posicion p) const {
        return casillas[p.fila][p.col]->color();
    }

    Pieza* piezaEn(Posicion p) const {
        return casillas[p.fila][p.col].get();
    }

    // mira si el camino esta libre
    bool caminoLibre(Posicion desde, Posicion hacia) const {
        int difFila = hacia.fila - desde.fila;
        int difCol = hacia.col - desde.col;
        int pasoF = (difFila == 0) ? 0 : (difFila > 0 ? 1 : -1);
        int pasoC = (difCol == 0) ? 0 : (difCol > 0 ? 1 : -1);

        Posicion actual = desde;
        while (true) {
            actual = actual + std::make_pair(pasoF, pasoC);
            if (actual == hacia) break;
            if (hayPieza(actual)) return false;
        }
        return true;
    }

    bool colocar(std::unique_ptr<Pieza> pieza, Posicion p) {
        if (!p.esValida() || hayPieza(p)) return false;
        pieza->setPosicion(p);
        casillas[p.fila][p.col] = std::move(pieza);
        return true;
    }

    std::unique_ptr<Pieza> retirar(Posicion p) {
        if (!hayPieza(p)) return nullptr;
        return std::move(casillas[p.fila][p.col]);
    }

    void imprimir() const {
        cout << "\n   a b c d e f g h\n";
        for (int f = 0; f < 8; ++f) {
            cout << 8 - f << "  ";
            for (int c = 0; c < 8; ++c) {
                if (casillas[f][c])
                    cout << casillas[f][c]->simbolo() << " ";
                else
                    cout << ". ";
            }
            cout << " " << 8 - f << "\n";
        }
        cout << "   a b c d e f g h\n";
    }
};

// movimientos
bool Peon::movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const {
    if (!hacia.esValida()) return false;
    int direccion = (color_ == Color::Blanco) ? -1 : 1;
    int difFila = hacia.fila - desde.fila;
    int difCol = std::abs(hacia.col - desde.col);

    // una casilla
    if (difCol == 0 && difFila == direccion && !tab.hayPieza(hacia)) return true;

    // dos casillas al inicio
    if (difCol == 0 && difFila == 2 * direccion && !yaSeMovio && !tab.hayPieza(hacia) &&
        !tab.hayPieza(Posicion(desde.fila + direccion, desde.col))) return true;

    // captura
    if (difCol == 1 && difFila == direccion && tab.hayPieza(hacia) && tab.colorEn(hacia) != color_) return true;

    return false;
}

bool Torre::movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const {
    if (!hacia.esValida() || desde == hacia) return false;
    if (desde.fila != hacia.fila && desde.col != hacia.col) return false;
    return tab.caminoLibre(desde, hacia);
}

bool Caballo::movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const {
    if (!hacia.esValida()) return false;
    int difFila = std::abs(hacia.fila - desde.fila);
    int difCol = std::abs(hacia.col - desde.col);
    return (difFila == 2 && difCol == 1) || (difFila == 1 && difCol == 2);
}

bool Alfil::movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const {
    if (!hacia.esValida() || desde == hacia) return false;
    if (std::abs(hacia.fila - desde.fila) != std::abs(hacia.col - desde.col)) return false;
    return tab.caminoLibre(desde, hacia);
}

bool Reina::movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const {
    if (!hacia.esValida() || desde == hacia) return false;
    bool recto = (desde.fila == hacia.fila || desde.col == hacia.col);
    bool diagonal = std::abs(hacia.fila - desde.fila) == std::abs(hacia.col - desde.col);
    if (!recto && !diagonal) return false;
    return tab.caminoLibre(desde, hacia);
}

bool Rey::movimientoValido(Posicion desde, Posicion hacia, const Tablero& tab) const {
    if (!hacia.esValida() || desde == hacia) return false;
    int difFila = std::abs(hacia.fila - desde.fila);
    int difCol = std::abs(hacia.col - desde.col);
    return difFila <= 1 && difCol <= 1;
}

// la partida
class Partida {
private:
    Tablero tablero;
    Color turno = Color::Blanco;
    bool terminada = false;
    string ganador;

public:
    Partida() { tablero.inicializar(); }

    bool estaEnJaque(Color color) const {
        Posicion posRey(-1, -1);
        for (int f = 0; f < 8; ++f) {
            for (int c = 0; c < 8; ++c) {
                Posicion p(f, c);
                if (tablero.hayPieza(p) && tablero.piezaEn(p)->nombre() == "Rey" &&
                    tablero.colorEn(p) == color) {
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
                if (tablero.hayPieza(p) && tablero.colorEn(p) == enemigo) {
                    if (tablero.piezaEn(p)->movimientoValido(p, posRey, tablero))
                        return true;
                }
            }
        }
        return false;
    }

    bool esJaqueMate(Color color) {
        if (!estaEnJaque(color)) return false;

        for (int f = 0; f < 8; ++f) {
            for (int c = 0; c < 8; ++c) {
                Posicion orig(f, c);
                if (!tablero.hayPieza(orig) || tablero.colorEn(orig) != color) continue;

                for (int df = 0; df < 8; ++df) {
                    for (int dc = 0; dc < 8; ++dc) {
                        Posicion dest(df, dc);
                        if (orig == dest) continue;
                        if (!tablero.piezaEn(orig)->movimientoValido(orig, dest, tablero)) continue;

                        auto capturada = tablero.retirar(dest);
                        auto pieza = tablero.retirar(orig);
                        tablero.colocar(std::move(pieza), dest);

                        bool sigueEnJaque = estaEnJaque(color);

                        auto p = tablero.retirar(dest);
                        tablero.colocar(std::move(p), orig);
                        if (capturada)
                            tablero.colocar(std::move(capturada), dest);

                        if (!sigueEnJaque) return false;
                    }
                }
            }
        }
        return true;
    }

    void jugar() {
        string entrada;
        cout << "=== AJEDREZ ===\n";
        cout << "escribe la jugada tipo e2e4\n";
        cout << "o rendirse para salir\n\n";

        while (!terminada) {
            tablero.imprimir();

            // uso de format (lo vimos en clase)
            string turnoTexto = (turno == Color::Blanco) ? "Blancas" : "Negras";
            cout << format("\nTurno: {}\n", turnoTexto);
            cout << "Jugada > ";
            std::getline(std::cin, entrada);

            // quita espacios
            entrada.erase(std::remove_if(entrada.begin(), entrada.end(), ::isspace), entrada.end());
            if (entrada.empty()) continue;

            if (entrada == "rendirse" || entrada == "abandonar") {
                ganador = (turno == Color::Blanco) ? "Negras" : "Blancas";
                terminada = true;
                cout << format("{} ganan por abandono\n", ganador);
                break;
            }

            if (entrada.size() != 4) {
                cout << "formato mal, ejemplo e2e4\n";
                continue;
            }

            Posicion desde = Posicion::desdeNotacion(entrada.substr(0, 2));
            Posicion hacia = Posicion::desdeNotacion(entrada.substr(2, 2));

            if (!desde.esValida() || !hacia.esValida()) {
                cout << "casilla invalida\n";
                continue;
            }

            if (!tablero.hayPieza(desde) || tablero.colorEn(desde) != turno) {
                cout << "no es tu pieza\n";
                continue;
            }

            // no capturar propia
            if (tablero.hayPieza(hacia) && tablero.colorEn(hacia) == turno) {
                cout << "no puedes comer tu propia pieza\n";
                continue;
            }

            Pieza* pieza = tablero.piezaEn(desde);
            if (!pieza->movimientoValido(desde, hacia, tablero)) {
                cout << "movimiento no valido\n";
                continue;
            }

            // prueba si deja en jaque
            auto capturada = tablero.retirar(hacia);
            auto movida = tablero.retirar(desde);
            tablero.colocar(std::move(movida), hacia);

            bool dejaEnJaque = estaEnJaque(turno);

            if (dejaEnJaque) {
                auto p = tablero.retirar(hacia);
                tablero.colocar(std::move(p), desde);
                if (capturada) tablero.colocar(std::move(capturada), hacia);
                cout << "tu rey queda en jaque\n";
                continue;
            }

            // cambia turno
            turno = (turno == Color::Blanco) ? Color::Negro : Color::Blanco;

            if (estaEnJaque(turno)) {
                if (esJaqueMate(turno)) {
                    terminada = true;
                    ganador = (turno == Color::Blanco) ? "Negras" : "Blancas";
                    cout << format("\njaque mate! ganan las {}\n", ganador);
                }
                else {
                    cout << "jaque!\n";
                }
            }
        }

        tablero.imprimir();
        cout << "\nfin de la partida\n";
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Partida partida;
    partida.jugar();

    return 0;
}

// notas rapidas de variables
// desde / hacia = casilla de salida y llegada
// p = posicion
// f / c = fila y columna
// difFila / difCol = diferencia de fila y columna
// pasoF / pasoC = cuanto avanza en cada paso