/*
Haga una función que invierta los elementos de una cola usando los métodos de
una clase `Cola` y luego los imprima.
*/

// otra vez, copio la clase cola hecha en clase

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

// función que invierte la cola
Cola invertir_cola(Cola cola) {
  Cola inversa = Cola();
  while (!cola.is_empty()) {
    Cola auxiliar = Cola();
    auxiliar.push(cola.pop());
    while (!inversa.is_empty()) {
      auxiliar.push(inversa.pop());
    }
    inversa = auxiliar;
  }
  return inversa;
}

int main() {
  Cola cola = Cola();

  cola.push(1);
  cola.push(2);
  cola.push(3);
  cola.push(4);
  cola.push(5);
  cola.push(6);
  cola.push(7);

  cola.mostrar();

  cola = invertir_cola(cola);

  cola.mostrar();

  return 0;
}
