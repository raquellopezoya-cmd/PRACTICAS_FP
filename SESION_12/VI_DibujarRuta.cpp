/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XII
//
/*
En este ejercicio deberá reescribir la solución del ejercicio 44 para dibujar 
puntos en un tablero usando, al menos, las clases:
	a) Punto2D
	b) SecuenciaPunto2D
	c) Tablero
Es posible que tenga que emplear las clases Lector y ManipuladorString.
Finalidad: Métodos que reciben objetos. Dificultad Media
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cmath>
#include <cctype>
using namespace std;

// Clase ManipuladorString

class ManipuladorString {
private:
    string cadena;

public:
    ManipuladorString() {
        cadena = "";
    }

    ManipuladorString(string la_cadena) {
        cadena = la_cadena;
    }

    void SetCadena(string la_cadena) {
        cadena = la_cadena;
    }

    string GetCadena() const {
        return cadena;
    }

    void EliminaPrimerosSeparadores() {
    	
        int i = 0;
        int longitud = cadena.length();

        while (i < longitud &&
               (cadena.at(i) == ' ' || cadena.at(i) == '\t')) {
            i++;
        }

        cadena = cadena.substr(i);
    }

    void EliminaUltimosSeparadores() {
    	
        int i = cadena.length() - 1;

        while (i >= 0 &&
               (cadena.at(i) == ' ' || cadena.at(i) == '\t')) {
            i--;
        }

        if (i < 0)
            cadena = "";
        else
            cadena = cadena.substr(0, i + 1);
    }

    void EliminaPrimerosYUltimosSeparadores() {
        EliminaPrimerosSeparadores();
        EliminaUltimosSeparadores();
    }

    void ConvierteAMayusculas() {
    	
        int longitud = cadena.length();

        for (int i = 0; i < longitud; i++) {
            cadena.at(i) = toupper(cadena.at(i));
        }
    }

    void ConvierteAMinusculas() {
    	
        int longitud = cadena.length();

        for (int i = 0; i < longitud; i++) {
            cadena.at(i) = tolower(cadena.at(i));
        }
    }
};

// Clase Lector

class Lector {
private:
    string titulo;

    string LeeTexto() const {
    	
        string entrada;

        cout << titulo;
        getline(cin, entrada);

        ManipuladorString manipulador(entrada);
        manipulador.EliminaPrimerosYUltimosSeparadores();

        return manipulador.GetCadena();
    }

    bool EsEntero(string entrada) const {
    	
        int longitud = entrada.length();

        if (longitud == 0) {
            return false;
        }

        int i = 0;

        if (entrada.at(0) == '+' || entrada.at(0) == '-') {
            i++;
        }

        if (i == longitud) {
            return false;
        }

        for (; i < longitud; i++) {
            if (entrada.at(i) < '0' || entrada.at(i) > '9') {
                return false;
            }
        }

        return true;
    }

    bool EsReal(string entrada) const {
    	
        int longitud = entrada.length();

        if (longitud == 0) {
            return false;
        }

        int i = 0;
        bool hay_digito = false;
        bool hay_punto = false;

        if (entrada.at(0) == '+' || entrada.at(0) == '-') {
            i++;
        }

        for (; i < longitud; i++) {
            if (entrada.at(i) >= '0' && entrada.at(i) <= '9') {
                hay_digito = true;
            }
            else if (entrada.at(i) == '.' && !hay_punto) {
                hay_punto = true;
            }
            else {
                return false;
            }
        }

        return hay_digito;
    }

public:
    Lector(string t = "") {
        titulo = t;
    }

    void SetTitulo(string t) {
        titulo = t;
    }

    bool ValidaEnteroEnRango(string entrada, int menor, 
	                         int mayor, int & valor) const {
	                         	
        if (!EsEntero(entrada)) {
            return false;
        }

        valor = stoi(entrada);
        return (valor >= menor && valor <= mayor);
    }

    int LeeEntero() const {
    	
        string entrada;

        do {
            entrada = LeeTexto();

            if (!EsEntero(entrada)) {
                cout << "Valor incorrecto. Introduzca un entero." << endl;
            }

        } while (!EsEntero(entrada));

        return stoi(entrada);
    }

    int LeeEnteroEnRango(int menor, int mayor) const {
    	
        int valor;

        do {
            valor = LeeEntero();

            if (valor < menor || valor > mayor) {
                cout << "Valor fuera del rango permitido ["
                     << menor << ", " << mayor << "]." << endl;
            }

        } while (valor < menor || valor > mayor);

        return valor;
    }

    int LeeEnteroMayorOIgual(int referencia) const {
    	
        int valor;

        do {
            valor = LeeEntero();

            if (valor < referencia) {
                cout << "El valor debe ser mayor o igual que "
                     << referencia << "." << endl;
            }

        } while (valor < referencia);

        return valor;
    }

    double LeeReal() const {
    	
        string entrada;

        do {
            entrada = LeeTexto();

            if (!EsReal(entrada)) {
                cout << "Valor incorrecto. Introduzca un real." << endl;
            }

        } while (!EsReal(entrada));

        return stod(entrada);
    }

    double LeeRealEnRango(double menor, double mayor) const {
    	
        double valor;

        do {
            valor = LeeReal();

            if (valor < menor || valor > mayor) {
                cout << "Valor fuera del rango permitido." << endl;
            }

        } while (valor < menor || valor > mayor);

        return valor;
    }

    double LeeRealMayorOIgual(double referencia) const {
    	
        double valor;

        do {
            valor = LeeReal();

            if (valor < referencia) {
                cout << "El valor debe ser mayor o igual que "
                     << referencia << "." << endl;
            }

        } while (valor < referencia);

        return valor;
    }
};

// Clase Punto2D

class Punto2D {
private:
    int x;
    int y;

public:
    Punto2D() {
        x = 0;
        y = 0;
    }

    Punto2D(int abscisa, int ordenada) {
        x = abscisa;
        y = ordenada;
    }

    void SetX(int nueva_x) {
        x = nueva_x;
    }

    void SetY(int nueva_y) {
        y = nueva_y;
    }

    int GetX() const {
        return x;
    }

    int GetY() const {
        return y;
    }

    double DistanciaA(const Punto2D & otro) const {
        double dx = x - otro.x;
        double dy = y - otro.y;
        return sqrt(dx * dx + dy * dy);
    }

    bool EsIgual(const Punto2D & otro) const {
        return (x == otro.x) && (y == otro.y);
    }

    string ToString() const {
        return "(" + to_string(x) + ", " + to_string(y) + ")";
    }
};

// Clase SecuenciaPunto2D

class SecuenciaPunto2D {
private:
    static const int TAMANIO = 100;
    Punto2D vector_privado[TAMANIO];
    int total_utilizados;

public:
    SecuenciaPunto2D() {
        total_utilizados = 0;
    }

    int TotalUtilizados() const {
        return total_utilizados;
    }

    int Capacidad() const {
        return TAMANIO;
    }

    void Aniade(const Punto2D & nuevo) {
    	
        if (total_utilizados < TAMANIO) {
            vector_privado[total_utilizados] = nuevo;
            total_utilizados++;
        }
    }

    Punto2D Elemento(int indice) const {
        return vector_privado[indice];
    }

    double DistanciaTotal() const {
    	
        double total = 0.0;
        for (int i = 0; i < total_utilizados - 1; i++) {
            total += vector_privado[i].DistanciaA(vector_privado[i + 1]);
        }
        return total;
    }

    string ToString() const {
    	
        string cad;
        for (int i = 0; i < total_utilizados; i++) {
            cad += vector_privado[i].ToString();
            if (i < total_utilizados - 1) {
                cad += " -> ";
            }
        }
        return cad;
    }
};

// Clase Tablero

class Tablero {
private:
    static const int NUM_FILAS = 31;
    static const int NUM_COLS = 61;

    char tablero[NUM_FILAS][NUM_COLS];

    int filas_utilizadas;
    int cols_utilizadas;

    static const char PUNTO = 'O';
    static const char TRAZO = 'X';
    static const char HUECO = '.';

    int ToColumna(const Punto2D & p) const {
        return p.GetX();
    }

    int ToFila(const Punto2D & p) const {
        return filas_utilizadas - 1 - p.GetY();
    }

    bool PuntoEnRango(const Punto2D & p) const {
        return (p.GetX() >= 0 && p.GetX() < cols_utilizadas &&
                p.GetY() >= 0 && p.GetY() < filas_utilizadas);
    }
    
    void DibujaSegmento(const Punto2D & inicio, const Punto2D & fin) {
    	
        int x0 = inicio.GetX();
        int y0 = inicio.GetY();
        int x1 = fin.GetX();
        int y1 = fin.GetY();

        int dx = x1 - x0;
        if (dx < 0) dx = -dx;

        int dy = y1 - y0;
        if (dy < 0) dy = -dy;

        int sx = (x0 < x1) ? 1 : -1;
        int sy = (y0 < y1) ? 1 : -1;
        int err = dx - dy;

        while (true) {
        	
            Punto2D actual(x0, y0);
            
            if (PuntoEnRango(actual)) {
            	
                int fila = ToFila(actual);
                int col = ToColumna(actual);
                if (tablero[fila][col] != PUNTO) {
                    tablero[fila][col] = TRAZO;
                }
            }

            if (x0 == x1 && y0 == y1) {
                break;
            }

            int e2 = 2 * err;
            if (e2 > -dy) {
                err -= dy;
                x0 += sx;
            }
            if (e2 < dx) {
                err += dx;
                y0 += sy;
            }
        }
    }

public:
    Tablero() {
        filas_utilizadas = NUM_FILAS;
        cols_utilizadas = NUM_COLS;
        RellenaTablero(HUECO);
    }

    Tablero(int las_filas, int las_cols, char caracter_inicial) {
    	
        if (las_filas > 0 && las_filas <= NUM_FILAS)
            filas_utilizadas = las_filas;
        else
            filas_utilizadas = NUM_FILAS;

        if (las_cols > 0 && las_cols <= NUM_COLS)
            cols_utilizadas = las_cols;
        else
            cols_utilizadas = NUM_COLS;

        RellenaTablero(caracter_inicial);
    }

    int CapacidadFilas() const {
        return NUM_FILAS;
    }

    int CapacidadColumnas() const {
        return NUM_COLS;
    }

    int FilasUtilizadas() const {
        return filas_utilizadas;
    }

    int ColumnasUtilizadas() const {
        return cols_utilizadas;
    }

    char ObtenerPunto() const {
        return PUNTO;
    }

    char ObtenerTrazo() const {
        return TRAZO;
    }

    char ObtenerHueco() const {
        return HUECO;
    }

    char LeeCasilla(int fila, int col) const {
        return tablero[fila][col];
    }

    void ModificaCasilla(const Punto2D & p, char nuevo_valor = TRAZO) {
    	
        if (PuntoEnRango(p)) {
            int fila = ToFila(p);
            int col = ToColumna(p);
            tablero[fila][col] = nuevo_valor;
        }
    }

    void RellenaTablero(char nuevo_valor) {
    	
        for (int i = 0; i < filas_utilizadas; i++) {
            for (int j = 0; j < cols_utilizadas; j++) {
                tablero[i][j] = nuevo_valor;
            }
        }
    }

    void Marco(char nuevo_valor) {
    	
        for (int j = 0; j < cols_utilizadas; j++) {
            tablero[0][j] = nuevo_valor;
            tablero[filas_utilizadas - 1][j] = nuevo_valor;
        }

        for (int i = 0; i < filas_utilizadas; i++) {
            tablero[i][0] = nuevo_valor;
            tablero[i][cols_utilizadas - 1] = nuevo_valor;
        }
    }

    void DibujaRuta(const SecuenciaPunto2D & ruta) {
    	
        int n = ruta.TotalUtilizados();

        for (int i = 0; i < n - 1; i++) {
            DibujaSegmento(ruta.Elemento(i), ruta.Elemento(i + 1));
        }

        for (int i = 0; i < n; i++) {
            ModificaCasilla(ruta.Elemento(i), PUNTO);
        }
    }

    string ToString() const {
    	
        string resultado = "";

        for (int i = 0; i < filas_utilizadas; i++) {
            for (int j = 0; j < cols_utilizadas; j++) {
                resultado.push_back(tablero[i][j]);
            }
            resultado.push_back('\n');
        }

        return resultado;
    }
};

int main() {
	
    Tablero tablero(21, 36, '.');
    SecuenciaPunto2D ruta;
    Lector lector;

    int max_x = tablero.ColumnasUtilizadas() - 1;
    int max_y = tablero.FilasUtilizadas() - 1;

    cout << "Introduzca puntos para la ruta (x en [0, " << max_x
         << "], y en [0, " << max_y << "])." << endl;
    cout << "Escriba FIN en la coordenada x para terminar." << endl;

    while (ruta.TotalUtilizados() < ruta.Capacidad()) {
        string raw_x;
        cout << "Coordenada x (o FIN): ";
        getline(cin, raw_x);

        ManipuladorString manip(raw_x);
        manip.EliminaPrimerosYUltimosSeparadores();
        manip.ConvierteAMayusculas();
        string entrada_x = manip.GetCadena();

        if (entrada_x == "FIN") {
            break;
        }

        int x;
        if (!lector.ValidaEnteroEnRango(entrada_x, 0, max_x, x)) {
            cout << "Entrada no valida. Introduzca FIN o un entero en [0, "
                 << max_x << "]." << endl;
            continue;
        }

        lector.SetTitulo("Coordenada y: ");
        int y = lector.LeeEnteroEnRango(0, max_y);

        ruta.Aniade(Punto2D(x, y));
    }

    tablero.DibujaRuta(ruta);

    cout << "\nTablero con la ruta:" << endl;
    cout << tablero.ToString() << endl;

    cout << "Puntos introducidos (" << ruta.TotalUtilizados() << "): "
         << ruta.ToString() << endl;
    cout << "Distancia total de la ruta: " << ruta.DistanciaTotal() << endl;

    return 0;
}
