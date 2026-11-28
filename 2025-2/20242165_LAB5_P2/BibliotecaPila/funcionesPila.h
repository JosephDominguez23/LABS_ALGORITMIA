//Fecha:  lunes 01 Setiembre 2025 
//Autor: Ana Roncal 

#ifndef PILA_FUNCIONES_H
#define PILA_FUNCIONES_H

void construir(struct Pila & pilaTAD);
bool esPilaVacia(const struct Pila & pilaTAD);
int longitud(const struct Pila & pilaTAD) ;
struct ElementoPila cima(const struct Pila & pila) ;
void apilar(struct Pila & pilaTAD, NodoABB *nodo,bool valido);
NodoABB * desapilar(struct Pila & pilaTAD);
void imprimir(const struct Pila & pilaTAD);
void destruir(struct Pila & pilaTAD);
ElementoPila desapilarElemento(Pila &pila);
#endif //PILA_FUNCIONES_H