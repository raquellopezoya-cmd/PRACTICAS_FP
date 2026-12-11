/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// RAQUEL LOPEZ OYA
// 
// SESIÓN XI
//
/*
Implemente la clase Login que tendrá como único dato miembro el número máximo
de caracteres que nos interesan de cada palabra del nombre. Hay que definir el 
método Codifica que recibirá una cadena de caracteres (tipo string) formada por 
el nombre y apellidos (separados por uno o más espacios en blanco) y devuelva 
otra cadena con la sugerencia de login.
Los únicos métodos que necesita usar de la clase string son size (o su sinónimo
length) y push_back. Para probar el programa o bien lea una cadena de caracteres
con getline(cin, cadena); o bien use directamente literales de tipo string.
Dificultad Media.
*/
/***************************************************************************/

#include <iostream>
#include <string>
using namespace std;

// Definimos la clase Login

class Login {
	private:
		int num_caracteres_a_coger;
	
	public:
		
		// Constructor
		
		Login(int n) : num_caracteres_a_coger(n) { }
		
		// Metodo Codifica
		
		string Codifica(string nombre_completo) {
			
			string resultado = "";
			int caracteres = 0;
			
			for (int i = 0; i < nombre_completo.length(); i++) {
				
				if (nombre_completo.at(i) == ' ') {
					caracteres = 0;
				}
				
				else {
					if (caracteres < num_caracteres_a_coger) {
						resultado.push_back(tolower(nombre_completo.at(i)));
						caracteres++;
					}
				}
			}
			return resultado;
		}
};

// Programa Principal

int main() {
	
	// Declaracion de variables
	
	string nombre_completo;
	int n;
	
	// Entrada de datos 
	
	cout << "Introduce el nombre completo: ";
	getline (cin, nombre_completo);
	
	cout << "Introduce el numero de caracteres: ";
	cin >> n;
	
	Login usuario(n);
	
	// Salida
	
	cout << "Login sugerido: " << usuario.Codifica(nombre_completo) << endl;
	
	return 0;
}


