#include <iostream>
#include "BibliotecaABB/ArbolBinarioBusqueda.h"
#include "BibliotecaABB/funcionesArbolBinarioBusqueda.h"
using namespace std;

void creaEle(ElementoABB &ele, int dni) {
    ele.dni = dni;
    ele.altura=1;
}

int alturaNodo(NodoABB *parbol) {
    if (parbol==nullptr) return 0;
    return parbol->elemento.altura;
}

int factor_balance(NodoABB *parbol) {
    if (parbol==nullptr) return 0;
    int altizq=alturaNodo(parbol->izquierda);
    int altder=alturaNodo(parbol->derecha);
    return altizq-altder;
}

NodoABB *rotaDer(NodoABB *y) {
    NodoABB *x=y->izquierda;
    NodoABB *aux=x->derecha;
    x->derecha=y;
    y->izquierda=aux;
    y->elemento.altura=1+max(alturaNodo(y->izquierda),
            alturaNodo(y->derecha));
    x->elemento.altura=1+max(alturaNodo(x->izquierda),
            alturaNodo(x->derecha));
    return x;
}

NodoABB *rotaIzq(NodoABB *x) {
    NodoABB *y=x->derecha;
    NodoABB *aux=y->izquierda;
    y->izquierda=x;
    x->derecha=aux;
    x->elemento.altura=1+max(alturaNodo(x->izquierda),
            alturaNodo(x->derecha));
    y->elemento.altura=1+max(alturaNodo(y->izquierda),
            alturaNodo(y->derecha));
    return y;
}

NodoABB *insertarAVL(NodoABB *nodo, ElementoABB &ele) {
    if (nodo==nullptr) {
        plantarNodoArbolBinario(nodo,nullptr,ele,nullptr);
        return nodo;
    }
    if (ele.dni<nodo->elemento.dni) {
        nodo->izquierda=insertarAVL(nodo->izquierda, ele);
    } else if (ele.dni>nodo->elemento.dni) {
        nodo->derecha=insertarAVL(nodo->derecha, ele);
    } else {
        return nodo;
    }
    nodo->elemento.altura=1+max(alturaNodo(nodo->izquierda),
        alturaNodo(nodo->derecha));
    int fb=factor_balance(nodo);
    if (fb>1 and ele.dni<nodo->izquierda->elemento.dni) {
        return rotaDer(nodo);
    }
    if (fb<-1 and ele.dni>nodo->derecha->elemento.dni) {
        return rotaIzq(nodo);
    }
    if (fb>1 and ele.dni>nodo->izquierda->elemento.dni) {
        nodo->izquierda=rotaIzq(nodo->izquierda);
        return rotaDer(nodo);
    }
    if (fb<-1 and ele.dni<nodo->derecha->elemento.dni) {
        nodo->derecha=rotaDer(nodo->derecha);
        return rotaIzq(nodo);
    }
    return nodo;
}


void enOrden(NodoABB *raiz) {
    if (raiz == nullptr) return;
    enOrden(raiz->izquierda);
    cout << raiz->elemento.dni
         << "(h:" << raiz->elemento.altura << ") ";
    enOrden(raiz->derecha);
}

int main() {

    int arrDni[]={72649318, 50823147, 81234567, 40987654, 65012345, 94561237, 30124598};
    int n=sizeof(arrDni)/sizeof(arrDni[0]);
    NodoABB *parbol=nullptr;
    for (int i=0;i<n;i++) {
        ElementoABB ele{};
        creaEle(ele,arrDni[i]);
        cout<<"Insertar "<<arrDni[i]<<endl;
        parbol=insertarAVL(parbol,ele);
    }

    cout<<"Recorrido in orden del AVL: "<<endl;
    enOrden(parbol);

    return 0;
}