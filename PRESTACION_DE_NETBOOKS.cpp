#include<iostream>
#include <fstream>
#include <string>
#include <sstream> //Validacion de datos
#include <cstdlib>
#include <iomanip>
#include <vector>
#include <chrono> //fecha
#include <ctime>  //fecha
#include <algorithm> //se usa para find
#include <cctype>    //transformar a mayusculas

using namespace std;

//Elimina espacios y tabs al inicio y al final de un string
void espacios(string &s) {
	while (!s.empty() && (s.front() == ' ' || s.front() == '\t'))
		s.erase(s.begin());
	
	while (!s.empty() && (s.back() == ' ' || s.back() == '\t'))
		s.pop_back();
}


//Función para registrar un nuevo préstamo.
void registrarPrestamo() {
	// Obtener fecha/hora actual
	// El auto deduce que tipo de variable se le esta asignando en este caso a la variable "now"
	// Obtiene el tiempo actual del sistema y lo almacena en el tipo de dato entero long time_t 
	// Elegimos un tamaño de 80 para tener un margen de seguridad y evitar el buffer overflow
	// Convierte el numero de segundos almacenado en tiempo actual en un texto mas legible y lo guarda en la variable buffer
	auto now = chrono::system_clock::now(); 
	time_t tiempoActual = chrono::system_clock::to_time_t(now);
	char buffer[80]; 
	strftime(buffer, sizeof(buffer), "%d/%m/%Y-%H:%M:%S", localtime(&tiempoActual));
	
	string dni, apellido, numeroNetbook, fechaNetbook;
	
	//================ DNI ====================
	do {
		
		system("cls");
		cout << "=== REGISTRAR PRESTAMO ===\n\n";
		cout << "Ingrese el DNI del estudiante (0 para volver al menú): ";
		getline(cin, dni);
		
		// Opción para volver al menú 
		if (dni == "0") return;
		
		// Elimina espacios al inicio y al final
		espacios(dni);
		
		// Verificamos que no empiece con signos
		if (!dni.empty() && (dni.front() == '+' || dni.front() == '-')) {
			system("cls");
			cout << "=== REGISTRAR PRESTAMO ===\n\n";
			cout << "Error: El DNI debe tener exactamente 8 números.\n\n";
			system("pause");
			continue;
		}
		
		// Creamos el stringstream 'ss' con la cadena de texto 'dni'
		stringstream ss(dni);
		int numero;  // Variable donde guardaremos el valor numérico del DNI
		char resto;  // Variable auxiliar para detectar si sobran caracteres
		
		// Validación con stringstream
		// (ss >> numero) Busca numeros enteros en la cadena ss y los guarda en 'número'
		// !(ss >> resto) asegura que no queden letras ni símbolos o espacios después del número
		// dni.length() == 8 verifica que tenga exactamente 8 caracteres
		
		if ((ss >> numero) && !(ss >> resto) && dni.length() == 8) {
			// Si contiene numeros, no sobró nada y tiene 8 caracteres se registra el dni
			break;
		}
		
		// Si los datos no coinciden con la verificación, muestra mensaje de error y repite
		system("cls");
		cout << "=== REGISTRAR PRESTAMO ===\n\n";
		cout << "Error: El DNI debe tener exactamente 8 números.\n\n";
		system("pause");
	} while (true);
	
	//================ APELLIDO ====================
	do {
		system("cls");
		cout << "=== REGISTRAR PRESTAMO ===\n\n";
		cout << "DNI: " << dni << "\n";
		cout << "Ingrese el apellido del estudiante (0 para volver al menú): ";
		getline(cin, apellido);
		
		// Opción para volver al menú 
		if (apellido == "0") return; 
		
		// Elimina espacios al inicio y al final
		espacios(apellido);
		
		//flag para las condiciones
		bool valido = true;
		
		// si no cumple la longitud, marcamos como inválido
		if (apellido.length() < 1 || apellido.length() > 15) {
			valido = false;
		}
		
		// si hay algún carácter que no sea letra, marcamos como inválido
		for (char c : apellido) {
			if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
				valido = false;
				break;
			}
		}
		
		// si el apellido es valido lo pasamos a mayusculas
		if (valido == true) {
			for (char &c : apellido) c = toupper(c);
			break;
		}
		
		// Si los datos no coinciden con la verificación, muestra mensaje de error y repite
		system("cls");
		cout << "=== REGISTRAR PRESTAMO ===\n\n";
		cout << "DNI: " << dni << "\n";
		cout << "Error: El apellido solo permite letras sin acentos ni Ñ (1 a 15 caracteres).\n\n";
		system("pause");
		
	} while (true);
	
	//================ NETBOOK ====================
	do {
		system("cls");
		cout << "=== REGISTRAR PRESTAMO ===\n\n";
		cout << "DNI: " << dni << "\n";
		cout << "Apellido: " << apellido << "\n";
		cout << "Ingrese el número de la netbook (0 para volver al menú): ";
		getline(cin, numeroNetbook);
		
		// Opción para volver al menú
		if (numeroNetbook == "0") return;
		
		// Elimina espacios al inicio y al final
		espacios(numeroNetbook);
		
		// Verificamos que no empiece con signos
		if (!numeroNetbook.empty() && (numeroNetbook.front() == '+' || numeroNetbook.front() == '-')) {
			system("cls");
			cout << "=== REGISTRAR PRESTAMO ===\n\n";
			cout << "DNI: " << dni << "\n";
			cout << "Apellido: " << apellido << "\n";
			cout << "Error: El número debe estar entre 1 y 999.\n\n";
			system("pause");
			continue;
		}
		
		// Validación de formato numérico
		stringstream ss(numeroNetbook);
		int numero;
		char resto;
		
		if ((ss >> numero) && !(ss >> resto) && numero >= 1 && numero <= 999) {
			
			// ---------- VERIFICAR QUE NO ESTÉ EN USO ----------
			vector<int> netbooksActivas;
			ifstream archivo("Registro.txt");
			string linea;
			while (getline(archivo, linea)) {
				stringstream ssLinea(linea);
				string dniTemp, apellidoTemp, numeroNetbookStr, fechaTemp;
				if (getline(ssLinea, dniTemp, '|') &&
					getline(ssLinea, apellidoTemp, '|') &&
					getline(ssLinea, numeroNetbookStr, '|') &&
					getline(ssLinea, fechaTemp, '|')) {
					netbooksActivas.push_back(stoi(numeroNetbookStr));
		    // Toma el numero de la netbook almacenada como texto y la convierte en un numero entero
			// Para luego agregar ese numero a la lista de netbooks activas
				}
			}
			archivo.close();
			
			if (find(netbooksActivas.begin(), netbooksActivas.end(), numero) != netbooksActivas.end()) {
			// Verifica si la netbook con el numero almacenado en "numero" ya esta activa o registrada en la lista de activas
				system("cls");
				cout << "=== REGISTRAR PRESTAMO ===\n\n";
				cout << "DNI: " << dni << "\n";
				cout << "Apellido: " << apellido << "\n";
				cout << "Error: La netbook Nº " << numero << " ya está prestada.\n\n";
				system("pause");
				continue; // vuelve a pedir número
			}
			
			break; // válido y no está en uso
		}
		
		// Si los datos no coinciden con la verificación
		system("cls");
		cout << "=== REGISTRAR PRESTAMO ===\n\n";
		cout << "DNI: " << dni << "\n";
		cout << "Apellido: " << apellido << "\n";
		cout << "Error: El número debe estar entre 1 y 999.\n\n";
		system("pause");
		
	} while (true);
	

	//================ GUARDAR ====================
	fechaNetbook = buffer;
	
	ofstream archivo("Registro.txt", ios::app);
	if (archivo.is_open()) {
		archivo << dni << "|" << apellido << "|" << numeroNetbook << "|" << fechaNetbook << endl;
		archivo.close();
		
		system("cls");
		cout << "=== PRESTAMO REGISTRADO CON ÉXITO===\n\n";
		cout << "DNI: " << dni << "\n";
		cout << "Apellido: " << apellido << "\n";
		cout << "Netbook Nº: " << numeroNetbook << "\n";
		cout << "Fecha/Hora: " << fechaNetbook << "\n\n";
	} else {
		cout << "Error al abrir el archivo. (X)\n";
	}
	
	system("pause");
}

//Función para registrar la devolución de una netbook.
void registrarDevolucion() {
	string dniBuscar, numeroNetbookBuscar, linea;
	bool encontrado = false;
	
	// Obtener fecha/hora actual
	auto now = chrono::system_clock::now();
	time_t tiempoActual = chrono::system_clock::to_time_t(now);
	char buffer[80];
	strftime(buffer, sizeof(buffer), "%d/%m/%Y-%H:%M:%S", localtime(&tiempoActual));
	string fechaDevolucion = buffer;
	
	//================ INGRESAR DNI ====================
	do {
		system("cls");
		cout << "=== REGISTRAR DEVOLUCION ===\n\n";
		cout << "Ingrese el DNI del estudiante (0 para volver al menú): ";
		getline(cin, dniBuscar);
		
		if (dniBuscar == "0") return;
		
		espacios(dniBuscar);
		if (!dniBuscar.empty() && (dniBuscar.front() == '+' || dniBuscar.front() == '-')) {
			cout << "Error: El DNI debe tener exactamente 8 números.\n";
			system("pause");
			continue;
		}
		
		stringstream ss(dniBuscar);
		int numero;
		char resto;
		
		if ((ss >> numero) && !(ss >> resto) && dniBuscar.length() == 8) break;
		
		cout << "Error: El DNI debe tener exactamente 8 números.\n";
		system("pause");
	} while (true);
	
	//================ INGRESAR NUMERO DE NETBOOK ====================
	do {
		system("cls");
		cout << "=== REGISTRAR DEVOLUCION ===\n\n";
		cout << "DNI: " << dniBuscar << "\n";
		cout << "Ingrese el número de la netbook a devolver (0 para volver al menú): ";
		getline(cin, numeroNetbookBuscar);
		
		if (numeroNetbookBuscar == "0") return;
		
		espacios(numeroNetbookBuscar);
		stringstream ss(numeroNetbookBuscar);
		int numeroNetbookInt;
		char resto;
		
		if ((ss >> numeroNetbookInt) && !(ss >> resto) && numeroNetbookInt >= 1 && numeroNetbookInt <= 999) break;
		
		cout << "Error: El número de netbook debe estar entre 1 y 999.\n";
		system("pause");
	} while (true);
	
	//================ PROCESAR DEVOLUCION ====================
	ifstream archivoOriginal("Registro.txt");
	ofstream archivoTemporal("TempRegistro.txt");
	
	if (!archivoOriginal.is_open() || !archivoTemporal.is_open()) {
		cout << "Error: No se pudo abrir el archivo de registro. (X)\n";
		return;
	}
	
	while (getline(archivoOriginal, linea)) {
		stringstream ss(linea);
		string dni, apellido, numeroNetbook, fecha;
		
		getline(ss, dni, '|');
		getline(ss, apellido, '|');
		getline(ss, numeroNetbook, '|');
		getline(ss, fecha, '|');
		
		if (dni == dniBuscar && numeroNetbook == numeroNetbookBuscar) {
			// Encontramos la netbook específica
			// Si el dni y el numero de la netbook que esta en linea es igual
			// Al dni y numero netbook que se va a devolver dara como verdadero y se registra
			encontrado = true;
			
			ofstream archivoHistorial("Historial.txt", ios::app);
			if (archivoHistorial.is_open()) {
				archivoHistorial << linea << "|" << fechaDevolucion << endl;
				archivoHistorial.close();
			} else {
				cout << "Error al abrir el historial. (X)\n";
			}
			
			// Mostrar confirmación
			system("cls");
			cout << "=== DEVOLUCION REGISTRADA CON ÉXITO ===\n\n";
			cout << "DNI: " << dniBuscar << "\n";
			cout << "Netbook Nº: " << numeroNetbookBuscar << "\n";
			cout << "Fecha devolución: " << fechaDevolucion << "\n\n";
		} else {
			archivoTemporal << linea << endl; // Copiar las demás líneas
		}
	}
	
	archivoOriginal.close();
	archivoTemporal.close();
	
	if (encontrado) {
		remove("Registro.txt");
		rename("TempRegistro.txt", "Registro.txt");
		// Se actualiza el archivo de registro si se encontro
	} else {
		// Caso contrario se elimina el archivo temporal creado
		remove("TempRegistro.txt");
		cout << "Error: No se encontró ningún préstamo activo para el DNI " << dniBuscar
			<< " con la netbook Nº " << numeroNetbookBuscar << ". (X)\n";
	}
}


//Función para ver los prestamos activos.
void verPrestamos() {
	system("cls");
	cout << string(74, '=') << endl;
	cout << "                       --- PRESTAMOS ACTIVOS ---" << endl;
	cout << string(74, '=') << endl;
	
	ifstream archivo("Registro.txt");
	
	//Para almacenar los datos del archivo
	string linea;
	
	//Para saber cuantos prestamos se encontraron
	int contador = 0;
	
	if (!archivo.is_open()) {
		cout << "Error: No se pudo abrir el archivo de registro. (X)" << endl;
		return;
	}
	
	// Encabezado formateado
	cout << setw(14) << left << "DNI" 
						 << setw(15) << left << "APELLIDO" 
						 << setw(15) << left << "NETBOOK" 
						 << setw(20) << left << "FECHA      HORA" << endl;
	cout << string(74, '=') << endl;
	
	//Leemos el archivo linea por linea
	while (getline(archivo, linea)) {
		//Crea un stream temporal que permite leer la linea y separarla con delimitadores (" | ")
		stringstream ss(linea);
		
		string dni, apellido, netbook, fecha; //Variables para almacenar las partes de la línea
		
		// Usamos getline con '|' como delimitador. Debe leer 4 campos.
		if (
			getline(ss, dni, '|') &&
			getline(ss, apellido, '|') &&
			getline(ss, netbook, '|') &&
			getline(ss, fecha, '|')
			) {
			cout << setw(14) << left << dni
				<< setw(15) << left << apellido 
				<< setw(15) << left << netbook
				<< setw(20) << left << fecha << endl;
			contador++;
		}
	}
	
	archivo.close();
	
	if (contador == 0) {
		cout << "No hay préstamos activos registrados." << endl;
	}
	cout << string(74, '=') << endl;
}

// Función para ver el historial de préstamos completados. 
void verHistorialPrestamos() {
	system("cls");
	// La longitud total del encabezado será de 90 caracteres para mejor espaciado
	cout << string(90, '=') << endl; 
	cout << "                    --- HISTORIAL DE PRESTAMOS COMPLETADOS ---" << endl;
	cout << string(90, '=') << endl;
	
	ifstream archivo("Historial.txt");
	
	string linea;
	int contador = 0;
	
	if (!archivo.is_open()) {
		cout << "No se pudo abrir el archivo de historial o aun no existe. (X)" << endl;
		cout << "Asegúrese de registrar al menos una devolución para crear el archivo." << endl;
		cout << string(90, '=') << endl;
		return;
	}
	
	// Se ajustan los anchos para acomodar las 5 columnas, con 20 caracteres para cada columna de fecha/hora.
	cout << setw(14) << left << "DNI" 
						 << setw(15) << left << "APELLIDO"
						 << setw(15) << left << "NETBOOK" 
						 << setw(25) << left << "FECHA PRESTAMO" 
						 << setw(25) << left << "FECHA DEVOLUCION" << endl; 
	
	cout << string(90, '=') << endl;
	
	// Leemos el archivo linea por linea
	while (getline(archivo, linea)) {
		stringstream ss(linea);
		
		string dni, apellido, netbook, fechaP, fechaD;
		
		// Usamos getline con '|' como delimitador. Ahora leemos **5 campos**.
		if (
			getline(ss, dni, '|') &&
			getline(ss, apellido, '|') &&
			getline(ss, netbook, '|') &&
			getline(ss, fechaP, '|') && // Lee la fecha de préstamo
			getline(ss, fechaD, '|')   // Lee la fecha de devolución (el campo extra añadido en registrarDevolucion)
			) {
			cout << setw(14) << left << dni
				<< setw(15) << left << apellido 
				<< setw(15) << left << netbook
				<< setw(25) << left << fechaP
				<< setw(25) << left << fechaD << endl;
			contador++;
		} else {
				// si una línea no tiene el formato esperado (5 campos)
				cout << "Error. Se encontró una línea mal formateada en el historial. " << linea << endl;
			}
	}
	
	archivo.close();
	
	if (contador == 0) {
		cout << "El historial se encuentra vacío." << endl;
	}
	cout << string(90, '=') << endl;
}

int main() {	
	//Menu
	string entrada;
	int opcion = 0;
	
	do {
		
		// intenta abrir el archivo si ya existe
		ifstream archivo("Registro.txt");
		
		// Si no existe, crea el archivo. 
		if (archivo.fail()) {
			ofstream nuevoArchivo("Registro.txt");
			nuevoArchivo.close(); 
		}
		// Cerramos el archivo
		archivo.close();	
		
		cout << "+==================================+ \n";
		cout << "* PRESTACION DE NETBOOKS MENU      * \n";
		cout << "*==================================* \n";
		cout << "* 1. Registrar prestamo.           * \n";
		cout << "* 2. Registrar devolucion.         * \n";
		cout << "* 3. Ver prestamos activos.        * \n";
		cout << "* 4. Ver historial de prestamos.   * \n";
		cout << "* 5. Salir.                        * \n";
		cout << "+==================================+ \n";
		cout << "Seleccione una opcion: ";
		getline(cin, entrada);
		
		//Elimina espacios al inicio y al final
		espacios(entrada);
		
		stringstream ss(entrada);
		char resto;
		
		if ((ss >> opcion) && !(ss >> resto) && opcion >= 1 && opcion <= 5) {
			// válido
		} else {
			opcion = 0; //fuerza a que entre en default
		}		
		
		switch (opcion) {
		case 1:
			registrarPrestamo();
			system("cls");
			break;
		case 2:
			registrarDevolucion();
			system("pause");
			system("cls");
			break;
		case 3:
			verPrestamos();
			system("pause");
			system("cls");
			break;
		case 4:
			verHistorialPrestamos();
			system("pause");
			system("cls");
			break; 
		case 5:
			cout << "Saliendo del programa. ¡Hasta luego!" << endl;
			system("pause");
			return 0;
		default:
			cout << "Opción no válida. Por favor, ingrese un numero entre el 1 y el 5." << endl;
			system("pause"); // Agregado para que el mensaje de error sea visible
			system("cls");
			break;
		}
	} while (opcion != 5);
	
	return 0; 
}
