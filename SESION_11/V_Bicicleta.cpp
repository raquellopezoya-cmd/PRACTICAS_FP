/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Se quiere construir una clase para representar la tracción de una bicicleta, 
es decir, el conjunto de platos (engranaje delantero), cadena y piñones 
(engranaje trasero).
Supondremos que se dispone de tres platos (numerados de 1 a 3, siendo 1 el más
pequeño) y 7 piñones (numeradas de 1 a 7, siendo 1 el piñón más grande).
La clase debe proporcionar métodos para cambiar de plato y piñón, sabiendo que 
los platos avanzan o retroceden de 1 en 1 y los piñones cambian a saltos de uno 
o de dos. Si ha llegado al límite superior (inferior) y se llama al método para 
subir (bajar) de plato, la posición no variará. Lo mismo se aplica al piñón.
Cread un programa principal que lea desde un fichero externo los movimientos 
realizados e imprima la situación final de plato y piñón. Los datos se leerán 
en el siguiente formato: tipo de engranaje (piñón o plato) seguido del tipo de 
movimiento.
Para codificar esta información se usarán las siguientes letras: E indica un 
plato, P un piñón, S para subir una posición, B para bajar una posición, T 
para subir dos posiciones y C para bajar dos posiciones. T y C sólo se aplicarán 
sobre los piñones.
Finalidad: Diseñar la interfaz de una clase. Trabajar con datos miembro 
constantes. Dificultad Media.
*/
/***************************************************************************/

#include <iostream>
#include <fstream>
using namespace std;

// Clase Traccion

class Traccion {
private:
    const int MIN_PLATO = 1;
    const int MAX_PLATO = 3;
    const int MIN_PINON = 1;
    const int MAX_PINON = 7;

    int plato;
    int pinon;

public:

    // Constructor

    Traccion() {
        plato = 1;
        pinon = 1;
    }

    // Metodos de acceso

    int GetPlato() {
        return plato;
    }

    int GetPinon() {
        return pinon;
    }

    // Metodo MarchaPeligrosa

    bool MarchaPeligrosa(int plato, int pinon) {

        if (plato == 1 && pinon >= 5) {
            return true;
        }
        else if (plato == 2 && (pinon == 1 || pinon == 7)) {
            return true;
        }
        else if (plato == 3 && pinon <= 3) {
            return true;
        }
        else {
            return false;
        }
    }

    // Metodo SubirPlato

    void SubirPlato() {
        if (plato < MAX_PLATO && !MarchaPeligrosa(plato + 1, pinon)) {
            plato++;
        }
    }

    // Metodo BajarPlato

    void BajarPlato() {
        if (plato > MIN_PLATO && !MarchaPeligrosa(plato - 1, pinon)) {
            plato--;
        }
    }

    // Metodo SubirPinon

    void SubirPinon() {
        if (pinon > MIN_PINON && !MarchaPeligrosa(plato, pinon - 1)) {
            pinon--;
        }
    }

    // Metodo BajarPinon

    void BajarPinon() {
        if (pinon < MAX_PINON && !MarchaPeligrosa(plato, pinon + 1)) {
            pinon++;
        }
    }

    // Metodo SubirDosPinones

    void SubirDosPinones() {
        if (pinon - 2 >= MIN_PINON && !MarchaPeligrosa(plato, pinon - 2)) {
            pinon -= 2;
        }
    }

    // Metodo BajarDosPinones

    void BajarDosPinones() {
        if (pinon + 2 <= MAX_PINON && !MarchaPeligrosa(plato, pinon + 2)) {
            pinon += 2;
        }
    }
};

// Programa principal

int main() {

    Traccion bicicleta;

    char engranaje, movimiento;

    cout << "Introduce los movimientos (X para terminar): ";
    cin >> engranaje;

    while (engranaje != 'X') {

        cin >> movimiento;

        if (engranaje == 'E' && movimiento == 'S') {
            bicicleta.SubirPlato();
        }
        else if (engranaje == 'E' && movimiento == 'B') {
            bicicleta.BajarPlato();
        }
        else if (engranaje == 'P' && movimiento == 'S') {
            bicicleta.SubirPinon();
        }
        else if (engranaje == 'P' && movimiento == 'B') {
            bicicleta.BajarPinon();
        }
        else if (engranaje == 'P' && movimiento == 'T') {
            bicicleta.SubirDosPinones();
        }
        else if (engranaje == 'P' && movimiento == 'C') {
            bicicleta.BajarDosPinones();
        }

        cin >> engranaje;
    }

    cout << "Plato final: " << bicicleta.GetPlato() << endl;
    cout << "Pinon final: " << bicicleta.GetPinon() << endl;

    return 0;
}
