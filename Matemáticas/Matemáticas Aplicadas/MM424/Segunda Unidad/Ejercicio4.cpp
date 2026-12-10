/*
Evalúa una expresión matemática postfija (también llamada RPN - _Reverse Polish
Notation_). Los operadores van después de los operandos: Ejemplo: $3\,4+2*$, se
interpreta como $(3 + 4) * 2$, dando $14$.
*/

// si bien el enunciado no especificaba para cuales operadores se solicitaba, me
// gustó mucho el problema y decidí implementarlo para los cuatro operadores
// básicos
//
// también, cabe señalar, que he copiado el código correspondiente a la
// implementación de la pila del que hicimos en clase

#include <iostream>
#include <string>
using namespace std;

bool is_digit(char c) { return (c >= '0' && c <= '9'); }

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
};

// esta es la función que hace lo del ejercicio
int RPM(string str) {
  string temp = "";
  Pila pila = Pila();
  str.push_back(' ');
  for (int i = 0; i < str.size(); i++) {
    char c = str[i];
    if (is_digit(c)) {
      temp.push_back(c);
    } else {
      int a, b;
      switch (c) {
      case ' ':
        if (i == 0 || !is_digit(str[i - 1])) {
          continue;
        } else {
          pila.push(stoi(temp));
          temp = "";
        }
        break;
      case '+':
        pila.push(pila.pop() + pila.pop());
        break;
      case '-':
        a = pila.pop();
        b = pila.pop();
        pila.push(b - a);
        break;
      case '*':
        pila.push(pila.pop() * pila.pop());
        break;
      case '/':
        a = pila.pop();
        b = pila.pop();
        pila.push(b / a);
        break;
      }
    }
  }
  pila.mostrar();
  int resultado = pila.pop();
  if (pila.is_empty()) {
    return resultado;
  } else {
    cout << "La cadena contiene errores!" << endl;
    return int(NULL);
  }
}

int main() {
  int n = RPM("15 7 1 1 + - / 3 *  2 1 1 + + -");
  cout << "Resultado: " << n << endl;

  return 0;
}
