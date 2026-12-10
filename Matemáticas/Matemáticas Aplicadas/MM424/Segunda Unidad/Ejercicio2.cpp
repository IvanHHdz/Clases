/*
Modificar la clase listas vista en clase con una plantilla.

Crear la función miembro llamada `MAXLIST`, que devuelve el valor mayor de una
lista, debe de devolver un puntero a `Nodo`, crear la función miembro "eliminar
valor `x`", que vorre todos los valores $x$ repetidos en una lista, hacer
`main()` de prueba.
*/

#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

template <typename T> class Nodo {
public:
  T valor;
  Nodo *siguiente;

  Nodo(T v) {
    valor = v;
    siguiente = nullptr;
  }
};

template <typename T> class Lista {
private:
  Nodo<T> *cabeza;

public:
  Lista() { cabeza = nullptr; }

  void insertarInicio(T val) {
    Nodo<T> *nodo = new Nodo<T>(val);
    nodo->siguiente = cabeza;
    cabeza = nodo;
  }

  void insertarFinal(T val) {
    Nodo<T> *nodo = new Nodo<T>(val);
    Nodo<T> *puntero = cabeza;
    while (puntero->siguiente) {
      puntero = puntero->siguiente;
    }
    puntero->siguiente = nodo;
  }

  void eliminarInicio() {
    if (cabeza == nullptr)
      return;

    Nodo<T> *puntero = cabeza;
    cabeza = cabeza->siguiente;
    delete puntero;
  }

  void imprimir() {
    Nodo<T> *puntero = cabeza;
    while (puntero) {
      cout << '[' << puntero->valor << "] -> ";
      puntero = puntero->siguiente;
    }
    cout << "NULL" << endl;
  }

  // MAXLIST
  // que devuelve el valor mayor de una lista
  Nodo<T> *MAXLIST() {
    if (cabeza == nullptr)
      return nullptr;

    Nodo<T> *puntero = cabeza;
    Nodo<T> *maxNodo = cabeza;
    while (puntero) {
      if (puntero->valor > maxNodo->valor) {
        maxNodo = puntero;
      }
      puntero = puntero->siguiente;
    }
    return maxNodo;
  }

  // eliminar valor x
  // que borre todos los valores x repetidos en una lista
  void eliminar_valor(T x) {
    while (cabeza && cabeza->valor == x) {
      Nodo<T> *temp = cabeza;
      cabeza = cabeza->siguiente;
      delete temp;
    }

    if (cabeza == nullptr)
      return;

    Nodo<T> *puntero = cabeza;
    while (puntero->siguiente) {
      if (puntero->siguiente->valor == x) {
        Nodo<T> *temp = puntero->siguiente;
        puntero->siguiente = puntero->siguiente->siguiente;
        delete temp;
      } else {
        puntero = puntero->siguiente;
      }
    }
  }

  ~Lista() {
    Nodo<T> *puntero = cabeza;
    while (puntero) {
      Nodo<T> *temp = puntero;
      puntero = puntero->siguiente;
      delete temp;
    }
    cabeza = nullptr;
  }
};

int main() {
  // Esto ya lo tenía, de la clase
  srand(time(0));

  Lista<int> mi_lista = Lista<int>();

  mi_lista.insertarInicio(10);

  for (int i = 0; i < 5; i++) {
    mi_lista.insertarInicio(rand() % 11);
  }

  for (int i = 0; i < 5; i++) {
    mi_lista.insertarFinal(rand() % 11 + 10);
  }

  mi_lista.imprimir();

  // encontrar el máximo valor en la lista
  Nodo<int> *maxNodo = mi_lista.MAXLIST();

  cout << "El valor máximo es: " << maxNodo->valor << endl;

  // eliminar un valor específico
  mi_lista.eliminar_valor(10);
  mi_lista.imprimir();

  return 0;
}
