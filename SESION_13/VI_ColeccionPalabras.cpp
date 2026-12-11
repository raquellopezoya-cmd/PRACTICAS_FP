/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XIII
//
/*
Reutilice las clases básicas SecuenciaCaracteres y SecuenciaEnteros. Sobre 
estas clases se construye la clase ColeccionPalabras que permite gestionar
una colección de palabras con la funcionalidad indicada en la figura 66. 
En un objeto ColeccionPalabras los caracteres de todas las palabras se 
almacenan en un objeto SecuenciaCaracteres y las posiciones de inicio de 
cada palabra en un objeto SecuenciaEnteros.
*/
/***************************************************************************/

#include <iostream>
using namespace std;

// Clase SecuenciaCaracteres

class SecuenciaCaracteres {
private:
    static const int MAX = 200;
    char v[MAX];
    int util;

public:
    SecuenciaCaracteres() : util(0) {}

    int Capacidad() const {
        return MAX;
    }

    int NumCaracteres() const {
        return util;
    }

    int MaximoCaracteres() const {
        return MAX;
    }

    char Elemento(int indice) const {
        return v[indice];
    }

    void Aniade(char c) {
        if (util < MAX) {
            v[util] = c;
            util++;
        }
    }

    void Modifica(int indice, char c) {
        if (indice >= 0 && indice < MAX) {
            v[indice] = c;
        }
    }

    void SetNumCaracteres(int nuevo_util) {
        if (nuevo_util >= 0 && nuevo_util <= MAX) {
            util = nuevo_util;
        }
    }
};

// Clase SecuenciaEnteros

class SecuenciaEnteros {
private:
    static const int MAX = 100;
    int v[MAX];
    int util;

public:
    SecuenciaEnteros() : util(0) {}

    int Capacidad() const {
        return MAX;
    }

    int NumEnteros() const {
        return util;
    }

    int MaximoEnteros() const {
        return MAX;
    }

    int Elemento(int indice) const {
        return v[indice];
    }

    void Aniade(int valor) {
        if (util < MAX) {
            v[util] = valor;
            util++;
        }
    }

    void Modifica(int indice, int valor) {
        if (indice >= 0 && indice < util) {
            v[indice] = valor;
        }
    }
};

// Clase ColeccionPalabras

class ColeccionPalabras {
private:
    SecuenciaCaracteres caracteres;
    SecuenciaEnteros inicio;

    // Devuelve la longitud en caracteres de la palabra situada en pos
    
    int LongitudPalabra(int pos) const {
        int ini_pos = inicio.Elemento(pos);
        if (pos < inicio.NumEnteros() - 1) {
            return inicio.Elemento(pos + 1) - ini_pos;
        }
        return caracteres.NumCaracteres() - ini_pos;
    }

    // Desplaza el tramo de caracteres desde desde hasta num_car - 1
    // con un desplazamiento desp
    
    void DesplazarCaracteres(int desde, int desp) {
        int num_car = caracteres.NumCaracteres();

        if (desp > 0) {
            for (int i = num_car - 1; i >= desde; i--) {
                caracteres.Modifica(i + desp, caracteres.Elemento(i));
            }
        }
        else if (desp < 0) {
            for (int i = desde; i < num_car; i++) {
                caracteres.Modifica(i + desp, caracteres.Elemento(i));
            }
        }
    }

    // Copia todos los caracteres de otra en caracteres a partir de ini_destino
    
    void CopiarEnCaracteres(int ini_destino, const SecuenciaCaracteres &otra) {
        int n = otra.NumCaracteres();
        for (int i = 0; i < n; i++) {
            caracteres.Modifica(ini_destino + i, otra.Elemento(i));
        }
    }

    // Ajusta las posiciones de inicio de las palabras posteriores a pos
    
    void ActualizarIniciosPosteriores(int pos, int delta) {
        if (delta != 0) {
            int num_pal = inicio.NumEnteros();
            for (int k = pos + 1; k < num_pal; k++) {
                inicio.Modifica(k, inicio.Elemento(k) + delta);
            }
        }
    }

public:
    ColeccionPalabras() {}

    int NumPalabras() const {
        return inicio.NumEnteros();
    }

    int MaximoNumPalabras() const {
        return inicio.MaximoEnteros();
    }

    int NumCaracteres() const {
        return caracteres.NumCaracteres();
    }

    int MaximoNumCaracteres() const {
        return caracteres.MaximoCaracteres();
    }

    void Aniade(SecuenciaCaracteres nueva) {
        int ini_nueva = caracteres.NumCaracteres();
        int n = nueva.NumCaracteres();
        if (inicio.NumEnteros() < inicio.MaximoEnteros() &&
            ini_nueva + n <= caracteres.MaximoCaracteres()) {
            inicio.Aniade(ini_nueva);
            for (int i = 0; i < n; i++) {
                caracteres.Aniade(nueva.Elemento(i));
            }
        }
    }

    SecuenciaCaracteres Elemento(int indice) const {
        SecuenciaCaracteres res;
        int ini = inicio.Elemento(indice);
        int fin = (indice < inicio.NumEnteros() - 1)
                  ? inicio.Elemento(indice + 1)
                  : caracteres.NumCaracteres();

        for (int i = ini; i < fin; i++) {
            res.Aniade(caracteres.Elemento(i));
        }
        return res;
    }

    // Sustituye la palabra de la posición pos por otra
    
    void Sustituye(int pos, SecuenciaCaracteres otra) {
        if (pos < 0 || pos >= inicio.NumEnteros()) {
            return;
        }

        int ini_actual = inicio.Elemento(pos);
        int len_actual = LongitudPalabra(pos);
        int len_nueva = otra.NumCaracteres();
        int delta = len_nueva - len_actual;

        int nuevo_total_car = caracteres.NumCaracteres() + delta;
        if (nuevo_total_car > caracteres.MaximoCaracteres()) {
            return;
        }

        // Mueve los caracteres posteriores si cambia la longitud
        
        if (delta != 0) {
            DesplazarCaracteres(ini_actual + len_actual, delta);
        }

        // Escribe la nueva palabra
        
        CopiarEnCaracteres(ini_actual, otra);

        // Ajusta el tamaño de caracteres si es necesario
        
        caracteres.SetNumCaracteres(nuevo_total_car);

        // Actualiza los inicios de las palabras siguientes
        
        ActualizarIniciosPosteriores(pos, delta);
    }
};
