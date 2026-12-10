/*
Escriba un programa en el que se generen $100$ números aleatorios en el rango
$[-25, 25]$ y se guarden en una pila implementada mediante un array. Una vez
creada la cola, el usuario puede pedir que se forme 2 colas con los números
negativos que tiene la cola original y otra con los positivos.
*/

// el problema comienza mencionando que se guarden en una pila, pero después se
// menciona que "una vez creada la cola" por lo que no sabía en cual de las dos
// se tenía que guardar.
//
// así que obté por guardarla en colas

#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

class Nodo {
public:
  Nodo *siguiente;
  int valor;
  Nodo(int v) {
    valor = v;
    siguiente = nullptr;
  }
};

class Cola {
public:
  Nodo *frente;
  Nodo *final;
  Cola() { frente = final = nullptr; }

  bool is_empty() { return !(frente && final); }

  void push(int valor) {
    Nodo *nuevo = new Nodo(valor);
    if (is_empty()) {
      frente = final = nuevo;
    } else {
      final->siguiente = nuevo;
      final = nuevo;
    }
  }

  int pop() {
    if (is_empty()) {
      cout << "La cola está vacía!" << endl;
      return 0;
    } else {
      Nodo *nodo = frente;
      frente = frente->siguiente;
      int valor = nodo->valor;
      delete nodo;
      return valor;
    }
  }

  void mostrar() {
    Nodo *nodo = frente;
    while (nodo) {
      cout << "|" << nodo->valor << "| -> ";
      nodo = nodo->siguiente;
    }
    cout << "NULL" << endl;
  }
};

// función que se encargará de llenar un arreglo de 100 elementos con números
// aleatorios
void llenar_100(int arr[]) {
  for (int i = 0; i < 100; i++) {
    arr[i] = rand() % 51 - 25;
  }
}

// función que mete un arreglo de 100 datos a una cola
Cola llenar_cola_arr_100(int arr[]) {
  Cola cola = Cola();
  for (int i = 0; i < 100; i++) {
    cola.push(arr[i]);
  }
  return cola;
}

// función que dividirá la cola en dos partes, una positiva y otra negativa
void dividir_cola(Cola &cola, Cola &pcola, Cola &ncola) {
  while (!cola.is_empty()) {
    int v = cola.pop();
    if (v < 0) {
      ncola.push(v);
    } else {
      pcola.push(v);
    }
  }
}

int main() {
  srand(time(0));

  int arr[100];

  llenar_100(arr);

  Cola cola = llenar_cola_arr_100(arr);

  cola.mostrar();

  char usr;
  cout << "Desea ver los números en dos colas distintas, separadas por "
          "positivos y negativos?\n[S] Sí\t[N] No"
       << endl;
  cin >> usr;

  if (usr == 'S') {
    Cola p_cola = Cola();
    Cola n_cola = Cola();
    dividir_cola(cola, p_cola, n_cola);
    cout << "Usted ha decidido dividir la cola!\nY la cola se ha dividido!"
         << endl;
    cout << "Cola positiva: ";
    p_cola.mostrar();
    cout << endl;
    cout << "Cola negativa: ";
    n_cola.mostrar();
    cout << endl;

  } else if (usr == 'N') {
    cout << "Ha decidido que no quiere dividir la cola.\nSi realmente sí "
            "quería hacerlo, le recomendamos que vuelva a ejecutar el programa."
         << endl;
  } else {
    cout << "La opción que ha ingresado no se la hemos dado. Es probable que "
            "se haya confundido. Vuelva a ejecutar el programa :)"
         << endl;
  }

  return 0;
}
