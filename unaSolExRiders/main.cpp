#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

const int MAX_PEDIDOS = 50;
const int NUM_RIDERS = 8;

typedef struct {
	int min, h;
}tHora;

typedef struct {
	double ganancias;
	tHora disponible;
}tRider;

typedef tRider tListaRiders[NUM_RIDERS];

typedef struct {
	tHora momentoInicio;
	tHora momentoSolicitado; 
	int duracion;
	int rider;
	bool prioritario;
	bool procesado;
}tPedido;

typedef tPedido tArrayPedidos[MAX_PEDIDOS];

typedef struct {
	int contador;
	tArrayPedidos pedidos;
}tListaPedidos;

bool menor(const tHora& horaIzq, const tHora& horaDer);
void mostrar(const tHora& hora);
tHora mas(tHora hora, int min);
bool carga(tListaPedidos& lp);
int siguiente(const tListaPedidos& lp);
int eligeRider(const tListaRiders& lr);
char prioridadAChar(const bool& prioridad); //AUXILIAR PERSONAL PARA planifica()
void planifica(tListaRiders& lr, tListaPedidos& lp);
void muestra(const tListaRiders& lr, const tListaPedidos& lp);

int main() {

	tListaPedidos lp;
	tListaRiders lr;

	for (int i = 0; i < NUM_RIDERS; i++) {
		lr[i].ganancias = 0;
		lr[i].disponible.h = 13;
		lr[i].disponible.min = 0;
	}

	if (carga(lp)) {
		planifica(lr, lp);
		muestra(lr, lp);
	}

	return 0;
}

bool menor(const tHora& horaIzq, const tHora& horaDer) {
	bool anterior = false;

	if (horaIzq.h < horaDer.h) {
		anterior = true;
	}
	else if (horaIzq.h == horaDer.h){
		if (horaIzq.min < horaDer.min) {
			anterior = true;
		}
	}
	return anterior;
}

void mostrar(const tHora& hora) {
	
	if (hora.h < 10) {
		cout << "0" << hora.h << ":";
	}
	else{
		cout << hora.h << ":";
	}

	if (hora.min < 10) {
		cout << "0" << hora.min;
	}
	else {
		cout << hora.min;
	}
}

tHora mas(tHora hora, int min) {

	hora.min += min;

	while (hora.min >= 60) {
		hora.h++;
		hora.min -= 60;
	}

	return hora;
}

bool carga(tListaPedidos& lp) {
	bool cargado = false;
	ifstream archivo;
	int hora;
	archivo.open("pedidos.txt");

	if (archivo.is_open()) {
		cargado = true;

		lp.contador = 0;

		archivo >> hora;

		while (lp.contador < MAX_PEDIDOS && hora != -1) {
		    lp.pedidos[lp.contador].momentoSolicitado.h = hora;

			archivo >> lp.pedidos[lp.contador].momentoSolicitado.min;
			archivo >> lp.pedidos[lp.contador].duracion;
			archivo >> lp.pedidos[lp.contador].prioritario;

			archivo >> hora;
			lp.contador++;
		}

		for (int i = 0; i < lp.contador; i++) {
			lp.pedidos[i].procesado = false;
			lp.pedidos[i].rider = -1;
		}
		
		archivo.close();
	}
	else {
		cout << "ERROR: No se ha podido abrir el archivo 'pedidos.txt'" << endl;
	}
	return cargado;
}

int siguiente(const tListaPedidos& lp) {
	int pos = 0;
	bool encontrado = false;
	
	//PRIMERO COMPRUEBO PEDIDOS PRIORITARIOS:
	while (pos < lp.contador && !encontrado) {
		if (lp.pedidos[pos].procesado) {
			pos++;
		}
		else {
			if (lp.pedidos[pos].prioritario) {
				encontrado = true;
			}
			else {
				pos++;
			}
		}
	}
	//SI NO EXISTE PRIORITARIO NO PROCESADO, COMPRUEBO NO PRIORITARIOS_
	if (!encontrado) {
		pos = 0;
		while (pos < lp.contador && !encontrado) {
			if (!lp.pedidos[pos].procesado) {
				encontrado = true;
			}
			else {
				pos++;
			}
		}
	}
	
	if (encontrado == false) {
		pos = -1;
	}
	return pos;
}

int eligeRider(const tListaRiders& lr) {
	int pos = 0;

	for (int i = 1; i < NUM_RIDERS; i++) {
		if (menor(lr[i].disponible, lr[pos].disponible)) {
			pos = i;
		}
	}
	return pos;
}
char prioridadAChar(const bool &prioridad) {
	char prioritario = 'N';

	if (prioridad == true) {
		prioritario = 'S';
	}
	return prioritario;
}

void planifica(tListaRiders& lr, tListaPedidos& lp) {
	int posSigPedido = 0;

	const float SUELDOXMIN = 0.21;

	cout << "Se asignan los riders..." << endl;

	for (int i = 0; i < lp.contador; i++) {

		posSigPedido = siguiente(lp);

		tPedido p = lp.pedidos[posSigPedido];

		p.rider = eligeRider(lr);

		if (menor(p.momentoSolicitado, lr[p.rider].disponible)) {
			p.momentoInicio = lr[p.rider].disponible;
		}
		else {
			p.momentoInicio = p.momentoSolicitado;
		}

		p.procesado = true;

		lr[p.rider].ganancias += SUELDOXMIN * p.duracion;
		lr[p.rider].disponible = mas(p.momentoInicio, p.duracion);

		cout << "Pedido a las ";
		mostrar(p.momentoSolicitado);
		cout << " - Prioridad: " << prioridadAChar(p.prioritario) << " - "
			<< p.duracion << "' - Rider " << p.rider + 1 << " - Envio: ";
		mostrar(p.momentoInicio);
		cout << " -> ";
		mostrar(mas(p.momentoInicio, p.duracion));
		cout << endl;

		lp.pedidos[posSigPedido] = p;
	}
}

void muestra(const tListaRiders& lr, const tListaPedidos& lp) {
	cout << endl;
	cout << "Rider"
		<< setw(16) << "Solicitado"
		<< setw(14) << "Iniciado"
		<< setw(15) << "Terminado" << endl;

	for (int i = 0; i < NUM_RIDERS; i++) {

		for (int j = 0; j < lp.contador; j++) {

			if (lp.pedidos[j].rider == i) {
				cout << setw(3) << i + 1;

				cout << setw(12);
				mostrar(lp.pedidos[j].momentoSolicitado);

				cout << setw(12);
				mostrar(lp.pedidos[j].momentoInicio);

				cout << setw(12);
				mostrar(mas(lp.pedidos[j].momentoInicio, lp.pedidos[j].duracion));

				cout << endl;
			}
		}
		cout << "Ganancias: " << fixed << setprecision(2)
			<< lr[i].ganancias << endl;
	}
}