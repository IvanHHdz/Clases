/*
Utilizar la clase `Pila` para crear la clase palíndromo, el cual debe tener una
cola y una función que imprima el palíndromo usando colas para imprimir un
palíndromo.
*/

// aquí tampoco tenía claro si se tenía que usar una cola o una pila
//
// así que usé una cola

#include <iostream>
using namespace std;

class Nodo {
public:
  Nodo *siguiente;
  char valor;
  Nodo(char v) {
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

  void push(char valor) {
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
      char valor = nodo->valor;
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

class Palindromo {
public:
  Cola palabra;
  int size;
  Palindromo(string word) {
    size = word.size();
    for (int i = 0; i < size; i++) {
      palabra.push(word[i]);
    }
  }

  void imprimir_palindromo() {
    for (int i = 0; i < size; i++) {
      char c = palabra.pop();
      cout << c;
      palabra.push(c);
    }
  }
};

int main() {
  Palindromo pal = Palindromo("reconocer");

  pal.imprimir_palindromo();
  cout << endl;

  return 0;
}
