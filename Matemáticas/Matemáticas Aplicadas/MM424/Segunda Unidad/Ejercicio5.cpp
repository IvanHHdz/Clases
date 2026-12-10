/*
Agregar el dato miembro `Maximo` a la cola de tal manera que si la cola llega al
máximo entonces no se puedan seguir agregando más elementos, este elemento debe
inicializar en el constructor.
*/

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
  // dato miembro Maximo
  int Maximo;
  int disponibles;
  Cola(int max) {
    frente = final = nullptr;
    disponibles = Maximo = max;
  }

  bool is_empty() { return !(frente && final); }

  void push(int valor) {
    if (disponibles == 0) {
      cout << "No hay espacio disponible en la cola." << endl;
      return;
    }
    Nodo *nuevo = new Nodo(valor);
    disponibles--;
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
      disponibles++;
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

int main() {
  Cola cola = Cola(3);

  // aqui empezamos a agregar
  cola.push(1);
  cola.push(2);
  cola.push(3);
  // estos 4 no se agregarán porque la cola está llena
  cola.push(4);
  cola.push(5);
  cola.push(6);
  cola.push(7);

  // mostramos
  cola.mostrar();

  // empezamos a sacar
  cola.pop();
  cola.pop();
  cola.pop();
  // estas dos no se llevarán a cabo porque la cola ya está vacía
  cola.pop();
  cola.pop();

  cola.mostrar();

  return 0;
}
