/*
    Escribe un programa que convierta un número decimal a binario usando una
   pila y luego lo muestre extrayendo los datos de la pila.
*/

// he copiado el codigo para la pila que hice en clase y lo adapté para el
// ejercicio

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

class Pila {
public:
  Nodo *cima;
  Pila() { cima = nullptr; }

  bool is_empty() { return !(cima); }

  void push(int valor) {
    Nodo *nuevo = new Nodo(valor);
    nuevo->siguiente = cima;
    cima = nuevo;
  }

  int pop() {
    if (is_empty()) {
      cout << "La pila está vacía!" << endl;
      return 0;
    } else {
      Nodo *nodo = cima;
      cima = cima->siguiente;
      int valor = nodo->valor;
      delete nodo;
      return valor;
    }
  }

  void mostrar() {
    Nodo *nodo = cima;
    while (nodo) {
      cout << "|" << nodo->valor << "| -> ";
      nodo = nodo->siguiente;
    }
    cout << "NULL" << endl;
  }

  // esta función es basada en `mostrar()` pero muestra los valores todos juntos
  // es para poder mostrar el número binario como usualmente se hace, sin
  // espacios ni flechas
  void mostrar_bin() {
    Nodo *nodo = cima;
    while (nodo) {
      cout << nodo->valor;
      nodo = nodo->siguiente;
    }
    cout << endl;
  }
};

// Esta es la función que solicita el ejercicio
void decimal_a_binario(int decimal) {
  Pila pila = Pila();
  while (decimal > 0) {
    pila.push(decimal % 2);
    decimal /= 2; // es división entera
  }
  pila.mostrar_bin();
}

int main() {
  cout << "Un ejemplo de prueba:\nConvertir el número decimal 67 a binario:\n";
  decimal_a_binario(67);

  return 0;
}
