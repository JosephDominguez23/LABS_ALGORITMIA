#include <iostream>
#include "BibliotecaABB/ArbolBinarioBusqueda.h"
#include "BibliotecaABB/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"

using namespace std;

NodoABB *buscarNodo(ABB arbol, int dato) {
    if (esArbolVacio(arbol)) return nullptr;
    NodoABB *parbol=arbol.raiz;
    while (true) {
        if (dato==parbol->elemento.numero) return  parbol;
        if (dato < parbol->elemento.numero) parbol=parbol->izquierda;
        else parbol=parbol->derecha;
    }
}

void intercambiar(Pila &pila1,Pila &pila2) {
    Pila aux;
    construir(aux);
    ElementoPila ele;
    while (not esPilaVacia(pila2)) {
        ele=desapilar(pila2);
        apilar(aux,{ele.numero});
    }
    while (not esPilaVacia(aux)) {
        ele=desapilar(aux);
        apilar(pila1,{ele.numero});
    }
}

void zigZagOrder(ABB arbol) {
    if (esArbolVacio(arbol)) return;
    Pila pila,paux;
    construir(pila);
    construir(paux);
    NodoABB *parbol;
    parbol=arbol.raiz;
    apilar(pila,{parbol->elemento.numero});
    bool izqAder=true;
    int nivel=1;
    cout<<"Nivel "<<nivel<<":";
    while (not esPilaVacia(pila)) {
        ElementoPila aux;
        aux=desapilar(pila);
        cout<<" "<<aux.numero;
        parbol=buscarNodo(arbol,aux.numero);
        if (not izqAder) {
            if (parbol->derecha)
                apilar(paux,{parbol->derecha->elemento.numero});
            if (parbol->izquierda)
                apilar(paux,{parbol->izquierda->elemento.numero});
        } else {
            if (parbol->izquierda)
                apilar(paux,{parbol->izquierda->elemento.numero});
            if (parbol->derecha)
                apilar(paux,{parbol->derecha->elemento.numero});
        }
        if (esPilaVacia(pila)) {
            intercambiar(pila,paux);
            izqAder=(not izqAder);
            if (esPilaVacia(pila)) break;
            nivel++;
            cout<<endl;
            cout<<"Nivel "<<nivel<<":";
        }
    }
}

int main() {

    ABB arbol;
    construir(arbol);

    insertar(arbol,{9});
    insertar(arbol,{4});
    insertar(arbol,{14});
    insertar(arbol,{1});
    insertar(arbol,{6});
    insertar(arbol,{11});
    insertar(arbol,{16});
    insertar(arbol,{19});

    zigZagOrder(arbol);

    return 0;
}