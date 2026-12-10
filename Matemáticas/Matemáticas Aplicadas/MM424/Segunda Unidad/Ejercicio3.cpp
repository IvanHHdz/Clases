/*
Hacer una función que inicialice una cola usando un arreglo.
*/

// utilizaré la clase cola que hicimos en clase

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

// aquí está la función que solicita el ejercicio
void inicializar_cola(Cola &cola, int arreglo[], int n) {
  for (int i = 0; i < n; i++) {
    cola.push(arreglo[i]);
  }
}

int main() {
  Cola cola = Cola();

  int arreglo[] = {1, 2, 3, 4, 5};
  int n = 5;

  inicializar_cola(cola, arreglo, n);
  cola.mostrar();

  return 0;
}
