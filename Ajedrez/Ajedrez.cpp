#include <iostream>
#include <string>
#include <vector>
#include <format>

#ifdef _WIN32
#include <windows.h>
#endif

using std::string;
using std::cout;
using std::endl;
using std::format;
using std::cin;
using std::vector;

// posicion de una casilla
class Posicion
{
public:
    int fila;
    int columna;

    Posicion(int fil = -1, int col = -1)
    {
        this->fila = fil;
        this->columna = col;
    }

    bool esValida()
    {
        return this->fila >= 0 && this->fila < 8 && this->columna >= 0 && this->columna < 8;
    }

    string aNotacion()
    {
        if (!this->esValida()) return "??";
        return string(1, 'a' + this->columna) + std::to_string(8 - this->fila);
    }

    // posicion 7w7
    static Posicion desdeNotacion(string texto)
    {
        if (texto.size() < 2) return Posicion();
        char letra = tolower(texto[0]);
        char numero = texto[1];
        if (letra < 'a' || letra > 'h' || numero < '1' || numero > '8') return Posicion();
        int col = letra - 'a';
        int fil = 8 - (numero - '0');
        return Posicion(fil, col);
    }
};

// clase padre de las piezas, no se fue por leche 
class Pieza
{
protected:
    string color;
    Posicion pos;
    bool yaSeMovio = false;

public:
    Pieza(string color, int fil, int col)
    {
        this->color = color;
        this->pos = Posicion(fil, col);
    }

    virtual ~Pieza() {}

    string getColor() { return this->color; }
    Posicion getPos() { return this->pos; }
    bool seMovio() { return this->yaSeMovio; }

    void setPos(int fil, int col)
    {
        this->pos = Posicion(fil, col);
        this->yaSeMovio = true;
    }

    virtual string simbolo() { return "?"; }
    virtual string nombre() { return "Pieza"; }
    virtual bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero) { return false; }
};

// peon carne de cañon 
class Peon : public Pieza
{
public:
    Peon(string color, int fil, int col) : Pieza(color, fil, col) {}

    string simbolo()
    {
        if (this->color == "blanco") return "♙";
        return "♟";
    }

    string nombre() { return "Peon"; }

    bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero)
    {
        int direccion = (this->color == "blanco") ? -1 : 1;
        int diferenciaFila = hacia.fila - desde.fila;
        int diferenciaCol = std::abs(hacia.columna - desde.columna);

        // avanza una casilla
        if (diferenciaCol == 0 && diferenciaFila == direccion && tablero[hacia.fila][hacia.columna] == 0)
            return true;

        // avanza dos al inicio
        if (diferenciaCol == 0 && diferenciaFila == 2 * direccion && !this->yaSeMovio &&
            tablero[hacia.fila][hacia.columna] == 0 &&
            tablero[desde.fila + direccion][desde.columna] == 0)
            return true;

        // come en diagonal
        if (diferenciaCol == 1 && diferenciaFila == direccion && tablero[hacia.fila][hacia.columna] != 0 &&
            tablero[hacia.fila][hacia.columna]->getColor() != this->color)
            return true;

        return false;
    }
};

// torre pero no gemelas 
class Torre : public Pieza
{
public:
    Torre(string color, int fil, int col) : Pieza(color, fil, col) {}

    string simbolo()
    {
        if (this->color == "blanco") return "♖";
        return "♜";
    }

    string nombre() { return "Torre"; }

    bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero)
    {
        if (desde.fila != hacia.fila && desde.columna != hacia.columna) return false;

        int pasoFila = 0, pasoCol = 0;
        if (hacia.fila > desde.fila) pasoFila = 1;
        else if (hacia.fila < desde.fila) pasoFila = -1;
        if (hacia.columna > desde.columna) pasoCol = 1;
        else if (hacia.columna < desde.columna) pasoCol = -1;

        // revisa que no haya piezas en medio
        int filaActual = desde.fila + pasoFila;
        int colActual = desde.columna + pasoCol;
        while (filaActual != hacia.fila || colActual != hacia.columna)
        {
            if (tablero[filaActual][colActual] != 0) return false;
            filaActual += pasoFila;
            colActual += pasoCol;
        }
        return true;
    }
};

// caballo, umamusume referencia :v
class Caballo : public Pieza
{
public:
    Caballo(string color, int fil, int col) : Pieza(color, fil, col) {}

    string simbolo()
    {
        if (this->color == "blanco") return "♘";
        return "♞";
    }

    string nombre() { return "Caballo"; }

    bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero)
    {
        int diferenciaFila = std::abs(hacia.fila - desde.fila);
        int diferenciaCol = std::abs(hacia.columna - desde.columna);
        return (diferenciaFila == 2 && diferenciaCol == 1) || (diferenciaFila == 1 && diferenciaCol == 2);
    }
};

// alfil
class Alfil : public Pieza
{
public:
    Alfil(string color, int fil, int col) : Pieza(color, fil, col) {}

    string simbolo()
    {
        if (this->color == "blanco") return "♗";
        return "♝";
    }

    string nombre() { return "Alfil"; }

    bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero)
    {
        if (std::abs(hacia.fila - desde.fila) != std::abs(hacia.columna - desde.columna)) return false;

        int pasoFila = (hacia.fila > desde.fila) ? 1 : -1;
        int pasoCol = (hacia.columna > desde.columna) ? 1 : -1;
        int filaActual = desde.fila + pasoFila;
        int colActual = desde.columna + pasoCol;
        while (filaActual != hacia.fila || colActual != hacia.columna)
        {
            if (tablero[filaActual][colActual] != 0) return false;
            filaActual += pasoFila;
            colActual += pasoCol;
        }
        return true;
    }
};

// reina lo top global 
class Reina : public Pieza
{
public:
    Reina(string color, int fil, int col) : Pieza(color, fil, col) {}

    string simbolo()
    {
        if (this->color == "blanco") return "♕";
        return "♛";
    }

    string nombre() { return "Reina"; }

    bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero)
    {
        bool recto = (desde.fila == hacia.fila || desde.columna == hacia.columna);
        bool diagonal = std::abs(hacia.fila - desde.fila) == std::abs(hacia.columna - desde.columna);
        if (!recto && !diagonal) return false;

        int pasoFila = 0, pasoCol = 0;
        if (hacia.fila > desde.fila) pasoFila = 1;
        else if (hacia.fila < desde.fila) pasoFila = -1;
        if (hacia.columna > desde.columna) pasoCol = 1;
        else if (hacia.columna < desde.columna) pasoCol = -1;

        int filaActual = desde.fila + pasoFila;
        int colActual = desde.columna + pasoCol;
        while (filaActual != hacia.fila || colActual != hacia.columna)
        {
            if (tablero[filaActual][colActual] != 0) return false;
            filaActual += pasoFila;
            colActual += pasoCol;
        }
        return true;
    }
};

// rey, pero jamas el suyo qwq
class Rey : public Pieza
{
public:
    Rey(string color, int fil, int col) : Pieza(color, fil, col) {}

    string simbolo()
    {
        if (this->color == "blanco") return "♔";
        return "♚";
    }

    string nombre() { return "Rey"; }

    bool puedeMover(Posicion desde, Posicion hacia, vector<vector<Pieza*>>& tablero)
    {
        int diferenciaFila = std::abs(hacia.fila - desde.fila);
        int diferenciaCol = std::abs(hacia.columna - desde.columna);
        return diferenciaFila <= 1 && diferenciaCol <= 1;
    }
};

// tablero
class Tablero
{
public:
    vector<vector<Pieza*>> casillas;
    string femboy = "femboy";

    Tablero()
    {
        // tablero 8x8
        casillas.resize(8);
        for (int fila = 0; fila < 8; fila++)
        {
            casillas[fila].resize(8, 0);
        }
    }

    void inicializar() // inicializa todo (que dios nos ampare)
    {
        // peones
        for (int columna = 0; columna < 8; columna++)
        {
            this->casillas[1][columna] = new Peon("negro", 1, columna);
            this->casillas[6][columna] = new Peon("blanco", 6, columna);
        }

        // piezas negras D: ni---
        this->casillas[0][0] = new Torre("negro", 0, 0);
        this->casillas[0][1] = new Caballo("negro", 0, 1);
        this->casillas[0][2] = new Alfil("negro", 0, 2);
        this->casillas[0][3] = new Reina("negro", 0, 3);
        this->casillas[0][4] = new Rey("negro", 0, 4);
        this->casillas[0][5] = new Alfil("negro", 0, 5);
        this->casillas[0][6] = new Caballo("negro", 0, 6);
        this->casillas[0][7] = new Torre("negro", 0, 7);

        // piezas blancas :D
        this->casillas[7][0] = new Torre("blanco", 7, 0);
        this->casillas[7][1] = new Caballo("blanco", 7, 1);
        this->casillas[7][2] = new Alfil("blanco", 7, 2);
        this->casillas[7][3] = new Reina("blanco", 7, 3);
        this->casillas[7][4] = new Rey("blanco", 7, 4);
        this->casillas[7][5] = new Alfil("blanco", 7, 5);
        this->casillas[7][6] = new Caballo("blanco", 7, 6);
        this->casillas[7][7] = new Torre("blanco", 7, 7);
    }

    void imprimir()
    {
        cout << "\n   a b c d e f g h\n";
        for (int fila = 0; fila < 8; fila++)
        {
            cout << 8 - fila << "  ";
            for (int columna = 0; columna < 8; columna++)
            {
                if (this->casillas[fila][columna])
                    cout << this->casillas[fila][columna]->simbolo() << " ";
                else
                    cout << ". ";
            }
            cout << endl;
        }
        cout << "   a b c d e f g h\n";
    }

    // revisa si el rey esta sufriendo (jaque)
    bool estaEnJaque(string color)
    {
        int reyFila = -1, reyColumna = -1;
        for (int fila = 0; fila < 8; fila++)
        {
            for (int columna = 0; columna < 8; columna++)
            {
                if (this->casillas[fila][columna] && this->casillas[fila][columna]->nombre() == "Rey" && this->casillas[fila][columna]->getColor() == color)
                {
                    reyFila = fila;
                    reyColumna = columna;
                }
            }
        }
        if (reyFila == -1) return true;

        string enemigo = (color == "blanco") ? "negro" : "blanco";
        for (int fila = 0; fila < 8; fila++)
        {
            for (int columna = 0; columna < 8; columna++)
            {
                if (this->casillas[fila][columna] && this->casillas[fila][columna]->getColor() == enemigo)
                {
                    if (this->casillas[fila][columna]->puedeMover(Posicion(fila, columna), Posicion(reyFila, reyColumna), this->casillas))
                        return true;
                }
            }
        }
        return false;
    }

    // forma de salir del jaque ? uwu
    bool tieneMovimientoValido(string color)
    {
        bool encontro = false;

        for (int fila = 0; fila < 8; fila++)
        {
            for (int columna = 0; columna < 8; columna++)
            {
                if (this->casillas[fila][columna] == 0) continue;
                if (this->casillas[fila][columna]->getColor() != color) continue;

                for (int filaDestino = 0; filaDestino < 8; filaDestino++)
                {
                    for (int colDestino = 0; colDestino < 8; colDestino++)
                    {
                        if (fila == filaDestino && columna == colDestino) continue;

                        bool puede = this->casillas[fila][columna]->puedeMover(Posicion(fila, columna), Posicion(filaDestino, colDestino), this->casillas);
                        if (!puede) continue;

                        if (this->casillas[filaDestino][colDestino] != 0)
                        {
                            if (this->casillas[filaDestino][colDestino]->getColor() == color) continue;
                        }

                        // movimiento
                        Pieza* temp = this->casillas[filaDestino][colDestino];
                        this->casillas[filaDestino][colDestino] = this->casillas[fila][columna];
                        this->casillas[fila][columna] = 0;

                        bool jaque = this->estaEnJaque(color);

                        // deshace el movimiento
                        this->casillas[fila][columna] = this->casillas[filaDestino][colDestino];
                        this->casillas[filaDestino][colDestino] = temp;

                        if (!jaque)
                        {
                            encontro = true;
                        }
                    }
                }
            }
        }

        return encontro;
    }
};

int main()
{
#ifdef _WIN32 //para las piezas bonitas yei
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Tablero tablero;
    tablero.inicializar();

    string turno = "blanco";
    bool terminada = false;
    string ganador = "";
    string femboy = tablero.femboy; // porque sí

    cout << "AJEDREZ" << endl;
    cout << "Escribe la jugada tipo e2e4" << endl;
    cout << format("o rendirse para salir\n\n");

    while (!terminada)
    {
        tablero.imprimir();
        cout << "\nTurno: " << turno << endl;
        cout << format("Jugada > ");

        string entrada;
        getline(cin, entrada);

        // quita espacios (la gente escribe raro)
        string limpia = "";
        for (char caracter : entrada)
        {
            if (caracter != ' ') limpia += caracter;
        }
        entrada = limpia;

        bool jugadaValida = true;

        if (entrada == "rendirse")
        {
            if (turno == "blanco")
                ganador = "Negras";
            else
                ganador = "Blancas";

            cout << ganador << " ganan por abandono" << endl;
            break;
        }

        if (entrada.size() != 4)
        {
            cout << "formato mal, ejemplo e2e4" << endl;
            jugadaValida = false;
        }

        if (jugadaValida)
        {
            Posicion desde = Posicion::desdeNotacion(entrada.substr(0, 2));
            Posicion hacia = Posicion::desdeNotacion(entrada.substr(2, 2));

            if (!desde.esValida() || !hacia.esValida())
            {
                cout << "casilla invalida" << endl;
                jugadaValida = false;
            }

            if (jugadaValida)
            {
                Pieza* pieza = tablero.casillas[desde.fila][desde.columna];
                if (!pieza || pieza->getColor() != turno)
                {
                    cout << "no es tu pieza" << endl; //(ni lo intentes) te dije que es mi pieza leo
                    jugadaValida = false;
                }

                // no comer pieza propia, canibal 
                if (jugadaValida && tablero.casillas[hacia.fila][hacia.columna] &&
                    tablero.casillas[hacia.fila][hacia.columna]->getColor() == turno)
                {
                    cout << "no puedes comer tu propia pieza" << endl;
                    jugadaValida = false;
                }

                if (jugadaValida && !pieza->puedeMover(desde, hacia, tablero.casillas))
                {
                    cout << "movimiento no valido" << endl;
                    jugadaValida = false;
                }

                if (jugadaValida)
                {
                    // deja en jaque?
                    Pieza* comida = tablero.casillas[hacia.fila][hacia.columna];
                    tablero.casillas[hacia.fila][hacia.columna] = pieza;
                    tablero.casillas[desde.fila][desde.columna] = 0;

                    bool dejaEnJaque = tablero.estaEnJaque(turno);

                    // deshace el movimiento
                    tablero.casillas[desde.fila][desde.columna] = pieza;
                    tablero.casillas[hacia.fila][hacia.columna] = comida;

                    if (dejaEnJaque)
                    {
                        cout << "tu rey queda en jaque" << endl;
                        jugadaValida = false;
                    }

                    if (jugadaValida)
                    {
                        // movimiento 
                        delete tablero.casillas[hacia.fila][hacia.columna];
                        tablero.casillas[hacia.fila][hacia.columna] = pieza;
                        tablero.casillas[desde.fila][desde.columna] = 0;
                        pieza->setPos(hacia.fila, hacia.columna);

                        // cambia turno (ahora te toca sufrir)
                        if (turno == "blanco")
                            turno = "negro";
                        else
                            turno = "blanco";

                        // revisa jaque y jaque mate, libertad de este codigo 
                        if (tablero.estaEnJaque(turno))
                        {
                            if (!tablero.tieneMovimientoValido(turno))
                            {
                                terminada = true;
                                if (turno == "blanco")
                                    ganador = "Negras";
                                else
                                    ganador = "Blancas";

                                cout << format("jaque mate! ganan las {}\n", ganador);
                            }
                            else
                            {
                                cout << "jaque!" << endl;
                            }
                        }
                    }
                }
            }
        }
    }

    tablero.imprimir();
    cout << "\nfin de la partida" << endl;
    return 0;
}