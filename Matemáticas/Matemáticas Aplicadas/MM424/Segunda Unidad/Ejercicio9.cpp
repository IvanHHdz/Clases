/*
Desarrolle un programa en C++ que implemente una cola de prioridad mediante
listas enlazadas utilizando memoria dinámica (`new` y `delete`). El programa
debe permitir:
    1. Insertar elementos indicando su valor de prioridad, organizándolos
automáticamente de mayor a menor prioridad.
    2. Eliminar y mostrar el elemento con mayor prioridad.
    3. Mostrar todos los elementos de la cola en orden de prioridad. Si dos
elementos tienen la misma prioridad, se debe respetar el orden de llegada
(FIFO).
*/

#include <iostream>
using namespace std;

class Nodo {
public:
  Nodo *siguiente;
  int valor;
  int prioridad;
  Nodo(int v, int p) {
    valor = v;
    prioridad = p;
    siguiente = nullptr;
  }
};

class Cola {
public:
  Nodo *frente;
  Nodo *final;
  Cola() { frente = final = nullptr; }

  bool is_empty() { return frente == nullptr; }

  void push(int valor, int prioridad) {
    Nodo *nuevo = new Nodo(valor, prioridad);
    if (is_empty()) {
      frente = final = nuevo;
      return;
    }
    if (prioridad > frente->prioridad) {
      nuevo->siguiente = frente;
      frente = nuevo;
      return;
    }

    Nodo *temp = frente;
    while (temp->siguiente != nullptr &&
           temp->siguiente->prioridad >= prioridad) {
      temp = temp->siguiente;
    }

    nuevo->siguiente = temp->siguiente;
    temp->siguiente = nuevo;
    if (nuevo->siguiente == nullptr) {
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
      cout << "Eliminado: " << nodo->valor << " (prioridad " << nodo->prioridad
           << ")" << endl;
      int valor = nodo->valor;
      delete nodo;
      if (frente == nullptr) {
        final = nullptr;
      }
      return valor;
    }
  }

  void mostrar() {
    Nodo *nodo = frente;
    while (nodo) {
      cout << "|" << nodo->valor << " - (" << nodo->prioridad << ")| -> ";
      nodo = nodo->siguiente;
    }
    cout << "NULL" << endl;
  }
  ~Cola() {
    while (!is_empty()) {
      Nodo *tmp = frente;
      frente = frente->siguiente;
      delete tmp;
    }
  }
};

int main() {
  Cola cola;
  cola.push(10, 1);
  cola.push(13, 3);
  cola.push(16, 2);
  cola.push(19, 1);
  cola.push(11, 3);

  cout << "Cola inicial:" << endl;
  cola.mostrar();

  cola.pop();

  cout << "Cola después de pop:" << endl;
  cola.mostrar();
  return 0;
}
