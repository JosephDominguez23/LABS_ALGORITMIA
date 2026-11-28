#include <iostream>

#include "BibliotecaABB/ArbolBinarioBusqueda.h"
#include "BibliotecaABB/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
using namespace std;

void insertarABB(NodoABB *&parbol,ElementoABB &ele) {
    if (parbol == nullptr) {
        plantarNodoArbolBinario(parbol,nullptr,ele,nullptr);
        return;
    }
    if (ele.idserver<parbol->elemento.idserver) {
        insertarABB(parbol->izquierda,ele);
    }else {
        insertarABB(parbol->derecha,ele);
    }
}

ElementoABB crearElemento(ElementoABB &dato, int server, char flag) {
    dato.idserver = server;
    dato.flag = flag;
    return dato;
}

void insertarEnArbol(NodoABB *&parbol,int server,char flag, ElementoABB &dato) {
    crearElemento(dato,server,flag);
    insertarABB(parbol,dato);
}

NodoABB *buscarNodoSkyNerd(NodoABB *raiz) {
    Pila pila;
    construir(pila);
    apilar(pila,raiz,true);
    while (!esPilaVacia(pila)) {
        NodoABB *actual=desapilar(pila);
        cout << actual->elemento.flag << "-" << actual->elemento.idserver << " ";
        if (actual->elemento.flag=='S') {
            return actual;
        }
        if (actual->derecha!=nullptr) {
            apilar(pila,actual->derecha,true);
        }
        if (actual->izquierda!=nullptr) {
            apilar(pila,actual->izquierda,true);
        }
    }
    return nullptr;
}

void enOrden(NodoABB *raiz) {
    if (raiz == nullptr) return;

    enOrden(raiz->izquierda);
    cout<<raiz->elemento.idserver<<" "<<raiz->elemento.flag<<endl;
    enOrden(raiz->derecha);
}

void eliminarHijosSkyNerd(NodoABB *nodoSkyNerd) {
    Pila pila;
    construir(pila);
    if (nodoSkyNerd==nullptr) return;
    if (nodoSkyNerd->derecha!=nullptr) {
        apilar(pila,nodoSkyNerd->derecha,false);
    }
    if (nodoSkyNerd->izquierda!=nullptr) {
        apilar(pila,nodoSkyNerd->izquierda,false);
    }
    while (!esPilaVacia(pila)) {
        ElementoPila elemento=desapilarElemento(pila);
        NodoABB *actual=elemento.nodo;

        if (elemento.valido==false) {
            apilar(pila,actual,true);

            if (actual->derecha!=nullptr) {
                apilar(pila,actual->derecha,false);
            }

            if (actual->izquierda!=nullptr) {
                apilar(pila,actual->izquierda,false);
            }

        }else {
            cout<<actual->elemento.flag<<"-"<<actual->elemento.idserver<<" ";
            delete actual;
        }
    }
    nodoSkyNerd->derecha=nullptr;
    nodoSkyNerd->izquierda=nullptr;
}
int main() {

    ABB arbol;
    construir(arbol);
    ElementoABB aux;

    insertarEnArbol(arbol.raiz,100,'N',aux);
    insertarEnArbol(arbol.raiz,50,'N',aux);
    insertarEnArbol(arbol.raiz,25,'N',aux);
    insertarEnArbol(arbol.raiz,75,'N',aux);
    insertarEnArbol(arbol.raiz,150,'N',aux);
    insertarEnArbol(arbol.raiz,125,'S',aux);
    insertarEnArbol(arbol.raiz,175,'N',aux);
    insertarEnArbol(arbol.raiz,200,'N',aux);
    insertarEnArbol(arbol.raiz,140,'N',aux);
    insertarEnArbol(arbol.raiz,130,'N',aux);
    insertarEnArbol(arbol.raiz,110,'N',aux);
    insertarEnArbol(arbol.raiz,115,'N',aux);
    insertarEnArbol(arbol.raiz,105,'N',aux);

    enOrden(arbol.raiz);

    NodoABB *nodoSkyNerd=buscarNodoSkyNerd(arbol.raiz);
    cout<<endl;
    eliminarHijosSkyNerd(nodoSkyNerd);
    cout<<endl;

    return 0;
}
