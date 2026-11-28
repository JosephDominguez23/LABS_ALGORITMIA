#include <iostream>
#include "BibliotecaABB/ArbolBinarioBusqueda.h"
#include "BibliotecaABB/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

using namespace std;

NodoABB *buscarNodoIterativo(ABB arbol,int dato) {
    if (esArbolVacio(arbol)) return nullptr;
    else {
        NodoABB *parbol=arbol.raiz;
        while (parbol) {
            if (parbol->elemento.numero == dato) return parbol;
            else {
                if (parbol->elemento.numero < dato) {
                    parbol=parbol->derecha;
                } else {
                    parbol=parbol->izquierda;
                }
            }
        }
        return nullptr;
    }
}

void recorrePreOrdenIterativo(ABB arbol) {
    NodoABB *parbol;
    Pila pila;
    if (esArbolVacio(arbol)) return;
    construir(pila);
    parbol=arbol.raiz;
    apilar(pila,{parbol->elemento.numero});
    while (not esPilaVacia(pila)) {
        int valor=desapilar(pila).numero;
        cout<<valor<<"   ";
        NodoABB *parbol=buscarNodoIterativo(arbol,valor);
        if (parbol->derecha) {
            apilar(pila,{parbol->derecha->elemento.numero});
        }
        if (parbol->izquierda) {
            apilar(pila,{parbol->izquierda->elemento.numero});
        }
    }
}

void recorreEnOrdenIterativo(ABB arbol) {
    NodoABB *parbol=arbol.raiz;
    Pila pila;
    if (esArbolVacio(arbol)) return;
    construir(pila);
    while (true) {
        while (parbol) {
            apilar(pila,{parbol->elemento.numero});
            parbol=parbol->izquierda;
        }
        if (esPilaVacia(pila)) break;
        int valor=desapilar(pila).numero;
        cout<<valor<<"   ";
        parbol=buscarNodoIterativo(arbol,valor);
        parbol=parbol->derecha;
    }
}

void recorrePostOrdenIterativo(ABB arbol) {
    NodoABB *parbol;
    Pila pila;
    int ultimo=INT_MIN;
    if (esArbolVacio(arbol)) return;
    construir(pila);
    parbol=arbol.raiz;
    while (true) {
        while (parbol) {
            apilar(pila,{parbol->elemento.numero});
            parbol=parbol->izquierda;
        }
        int top=cima(pila).numero;
        parbol=buscarNodoIterativo(arbol,top);
        if (parbol->derecha and ultimo!=parbol->derecha->elemento.numero) {
            parbol=parbol->derecha;
        } else {
            ultimo=desapilar(pila).numero;
            cout<<ultimo<<"   ";
            parbol=nullptr;
        }
        if (esPilaVacia(pila)) break;
    }
}


void amplitud(ABB arbol) {
    Cola cola;
    NodoABB *parbol;
    if (esArbolVacio(arbol)) return;
    construir(cola);
    parbol=arbol.raiz;
    encolar(cola,{parbol->elemento.numero});
    while (not esColaVacia(cola)) {
        int valor=desencolar(cola).codigo;
        cout<<valor<<"   ";
        parbol=buscarNodoIterativo(arbol,valor);
        if (parbol->izquierda) {
            encolar(cola,{parbol->izquierda->elemento.numero});
        }
        if (parbol->derecha) {
            encolar(cola,{parbol->derecha->elemento.numero});
        }
    }
}

void insertarIterativo(ABB &arbol, int valor) {
    NodoABB *nuevo=new NodoABB;
    plantarNodoArbolBinario(nuevo,nullptr,{valor},nullptr);
    if (esArbolVacio(arbol)) {
        arbol.raiz=nuevo;
        return;
    }
    NodoABB *parbol=arbol.raiz,*padre=nullptr;
    while (parbol) {
        padre=parbol;
        if (valor<parbol->elemento.numero) {
            parbol=parbol->izquierda;
        } else if (valor>parbol->elemento.numero) {
            parbol=parbol->derecha;
        } else {
            delete nuevo;
            return;
        }
    }
    if (valor<padre->elemento.numero) {
        padre->izquierda=nuevo;
    } else {
        padre->derecha=nuevo;
    }
}

void eliminarIterativo(ABB &arbol, int valor) {
    NodoABB *parbol=arbol.raiz,*padre=nullptr;
    while (parbol and parbol->elemento.numero!=valor) {
        padre=parbol;
        if (valor<parbol->elemento.numero) {
            parbol=parbol->izquierda;
        } else {
            parbol=parbol->derecha;
        }
    }
    if (parbol==nullptr) return; //No existe
    //Dos hijos
    if (parbol->izquierda and parbol->derecha) {
        NodoABB *padreSucesor=parbol;
        NodoABB *sucesor=parbol->derecha;
        while (sucesor->izquierda) {
            padreSucesor=sucesor;
            sucesor=padreSucesor->izquierda;
        }
        parbol->elemento=sucesor->elemento;
        padre=padreSucesor;
        parbol=sucesor;
    }
    //un hijo
    NodoABB *hijo=parbol->izquierda?parbol->izquierda:parbol->derecha;
    if (padre==nullptr) {
        arbol.raiz=hijo;
    } else if (padre->izquierda==parbol)
        padre->izquierda=hijo;
    else
        padre->derecha=hijo;

    delete parbol;
}

int main() {

    ABB arbol;
    construir(arbol);
    insertar(arbol,{100});
    insertar(arbol,{50});
    insertar(arbol,{150});
    insertar(arbol,{25});
    insertar(arbol,{75});
    insertar(arbol,{125});
    insertar(arbol,{175});
    insertar(arbol,{40});
    insertar(arbol,{200});
    //Insertar Iterativo
    insertarIterativo(arbol,25);
    //Eliminar Iterativo
    eliminarIterativo(arbol,40);
    //BuscaRecursivo
    if (buscarRecursivo(arbol.raiz,{175})) cout<<"El numero esta en el arbol"<<endl;
    cout<<endl;
    NodoABB *parbol;
    parbol=buscarNodoIterativo(arbol,175);
    cout<<"Nodo: "<<parbol->elemento.numero
        <<"  Nodo hijo derecho: "<<parbol->derecha->elemento.numero;
    if (parbol->izquierda!=nullptr) {
        cout<<"  Nodo hijo izquierdo: "<<parbol->izquierda->elemento.numero<<endl;
    } else {
        cout<<"  Nodo hijo izquierdo: no tiene"<<endl;
    }
    //En pre Orden recursivo
    recorrerPreOrden(arbol);
    cout<<endl;
    //En pre Orden iterativo
    recorrePreOrdenIterativo(arbol);
    cout<<endl;
    //En post orden recursivo
    recorrerPostOrden(arbol);
    cout<<endl;
    //En post orden iterativo
    recorrePostOrdenIterativo(arbol);
    cout<<endl;
    //En in orden recursivo
    recorrerEnOrden(arbol);
    cout<<endl;
    //En in orden iterativo
    recorreEnOrdenIterativo(arbol);
    cout<<endl;
    //Aplitud iterativo
    amplitud(arbol);

    return 0;
}