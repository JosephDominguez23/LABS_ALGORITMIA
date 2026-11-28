#include <iostream>

#include "BibliotecaABB/ArbolBinarioBusqueda.h"
#include "BibliotecaABB/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaABB/NodoArbolBinarioBusqueda.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"

using namespace std;

NodoABB *buscarNodoIterativo(ABB arbol,int valor) {
    NodoABB *parbol=arbol.raiz;
    if (esArbolVacio(arbol)) return nullptr;
    else {
        while (parbol) {
            if (parbol->elemento.lote==valor) return parbol;
            else {
                if (valor>parbol->elemento.lote) {
                    parbol=parbol->derecha;
                } else {
                    parbol=parbol->izquierda;
                }
            }
        }
    }
    return nullptr;
}

void reccorrerEnOrdenIterativo(ABB arbol) {
    NodoABB *parbol;
    Pila pila;
    if (esArbolVacio(arbol)) return;
    parbol=arbol.raiz;
    construir(pila);
    while (true) {
        while (parbol) {
            apilar(pila,parbol);
            parbol=parbol->izquierda;
        }
        if (esPilaVacia(pila)) break;
        parbol=desapilar(pila);
        cout << "(" << parbol->elemento.lote << " - " << parbol->elemento.cantidad << ") ";
        parbol=parbol->derecha;
    }
}

void insertarNodo(ABB &arbol,int lote, int cantidad) {
    NodoABB *parbol=arbol.raiz,*padre=nullptr;
    while (parbol) {
        padre=parbol;
        if (lote<parbol->elemento.lote) {
            parbol=parbol->izquierda;
        } else if (lote>parbol->elemento.lote) {
            parbol=parbol->derecha;
        } else {
            parbol->elemento.cantidad+=cantidad;
            return;
        }
    }
    ElementoABB ele;
    ele.lote=lote;
    ele.cantidad=cantidad;
    NodoABB *nuevo=new NodoABB;
    plantarNodoArbolBinario(nuevo,nullptr,ele,nullptr);
    if (padre==nullptr) {
        arbol.raiz=nuevo;
    } else if (lote<padre->elemento.lote) {
        padre->izquierda=nuevo;
    } else {
        padre->derecha=nuevo;
    }
}

NodoABB *buscarMasviejo(ABB arbol) {
    NodoABB *parbol=arbol.raiz;
    if (esNodoVacio(parbol)) return nullptr;
    while (parbol->izquierda!=nullptr) {
        parbol=parbol->izquierda;
    }
    return parbol;
}

void despachar(NodoABB *&nodo,int &pedido) {
    while (nodo and pedido>0) {
        NodoABB *parbol=nodo,*padre=nullptr;
        while (parbol->izquierda) {
            padre=parbol;
            parbol=parbol->izquierda;
        }
        if (parbol->elemento.cantidad>pedido) {
            parbol->elemento.cantidad-=pedido;
            pedido=0;
        } else {
            pedido-=parbol->elemento.cantidad;
            if (padre==nullptr) {
                nodo=parbol->derecha;
            } else {
                padre->izquierda=parbol->derecha;
            }
            delete parbol;
        }
    }
}

int main() {
    ABB arbol;
    construir(arbol);
    insertarNodo(arbol, 20180211, 20);
    insertarNodo(arbol, 20170810, 20);
    insertarNodo(arbol, 20180409, 10);
    insertarNodo(arbol, 20170620, 20);

    cout<<"Inicial: ";
    reccorrerEnOrdenIterativo(arbol);
    cout<<endl;

    NodoABB *viejo;
    viejo=buscarMasviejo(arbol);
    cout<<"Mas antiguo:  "<<viejo->elemento.lote<<" - "<<viejo->elemento.cantidad<<endl;

    int pedido=35;
    despachar(arbol.raiz,pedido);
    cout << "Despacho 35:  "; reccorrerEnOrdenIterativo(arbol); cout << endl;

    pedido = 100;
    despachar(arbol.raiz, pedido);
    cout << "Despacho 100: "; reccorrerEnOrdenIterativo(arbol);
    cout << "| faltaron " << pedido << endl;

    return 0;
}
