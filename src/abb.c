#include "abb.h"
#include "abb_estructura_privada.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>  // Eliminar
 
typedef struct vector {
        void **vector; 
        size_t tamanio; 
        size_t posicion; 
} vector_t; 



abb_t *abb_crear(abb_comparador comparador)
{
        if (comparador == NULL)
                return NULL; 

        abb_t *abb = malloc(1 * sizeof(abb_t));

        if (abb == NULL)
                return NULL;
        
        abb->comparador = comparador;
        abb->nodo_raiz = NULL; 
        abb->tamanio = 0; 
        return abb;
}

nodo_abb_t *nodo_abb_crear(void *elemento)
{
        nodo_abb_t *nuevo_nodo = calloc(1, sizeof(nodo_abb_t)); 

        if (nuevo_nodo == NULL)
            return NULL; 

        nuevo_nodo->elemento = elemento; 
        return nuevo_nodo; 
}





nodo_abb_t *abb_insertar_elemento_recursivo(nodo_abb_t *nodo_padre, nodo_abb_t *nuevo_nodo, int (*comparardor) (void *, void *))
{
        if (nodo_padre == NULL)
                return nuevo_nodo;

        if (comparardor(nuevo_nodo->elemento, nodo_padre->elemento) > 0) 
                nodo_padre->derecha = abb_insertar_elemento_recursivo(nodo_padre->derecha, nuevo_nodo, comparardor);
        if (comparardor(nuevo_nodo->elemento, nodo_padre->elemento) <= 0) 
                nodo_padre->izquierda = abb_insertar_elemento_recursivo(nodo_padre->izquierda, nuevo_nodo, comparardor);
        return nodo_padre; 
}


abb_t *abb_insertar(abb_t *arbol, void *elemento)
{
        if (arbol == NULL)
                return NULL;

        nodo_abb_t *nuevo_nodo = nodo_abb_crear(elemento); 

        if (nuevo_nodo == NULL)
                return NULL; 

        arbol->nodo_raiz = abb_insertar_elemento_recursivo(arbol->nodo_raiz, nuevo_nodo, arbol->comparador); 
        arbol->tamanio++; 
        return arbol;
}


nodo_abb_t *abb_buscar_recursivo(nodo_abb_t *nodo_padre, void *elemento, int (*comparador) (void *, void *)) 
{
        if (nodo_padre == NULL)
                return NULL; 

        if (comparador(elemento, nodo_padre->elemento) > 0) 
                return abb_buscar_recursivo(nodo_padre->derecha, elemento, comparador);

        if (comparador(elemento, nodo_padre->elemento) < 0) 
                return abb_buscar_recursivo(nodo_padre->izquierda, elemento, comparador); 

        return nodo_padre;
}



void *abb_buscar(abb_t *arbol, void *elemento)
{
        if (abb_vacio(arbol) == true)
                return NULL; 

        nodo_abb_t *nodo_encontrado = abb_buscar_recursivo(arbol->nodo_raiz, elemento, arbol->comparador);

        if (nodo_encontrado == NULL) 
                return NULL; 
	    return nodo_encontrado->elemento;
}


nodo_abb_t *abb_buscar_padre(abb_t *arbol, nodo_abb_t *nodo_a_quitar) 
{
        nodo_abb_t *nodo_actual = arbol->nodo_raiz; 

        if (nodo_a_quitar == nodo_actual)
                return NULL;

        while (nodo_actual != NULL) {
                if (nodo_actual->derecha == nodo_a_quitar || nodo_actual->izquierda == nodo_a_quitar)
                        return nodo_actual; 

                if (arbol->comparador(nodo_a_quitar->elemento, nodo_actual->elemento) > 0) {
                        nodo_actual = nodo_actual->derecha; 
                } else {
                        nodo_actual = nodo_actual->izquierda; 
                }
        }
        return NULL; 
}


nodo_abb_t *buscar_predecesor_inorden(nodo_abb_t *nodo_a_quitar_izquierda)
{
    nodo_abb_t *predecesor = nodo_a_quitar_izquierda;
    while (predecesor->derecha != NULL) {
        predecesor = predecesor->derecha;
    }
    return predecesor;
}


void *abb_quitar(abb_t *arbol, void *elemento)
{
        if (abb_vacio(arbol) == true || arbol->nodo_raiz == NULL)
                return NULL; 

        nodo_abb_t *nodo_a_quitar = abb_buscar_recursivo(arbol->nodo_raiz, elemento, arbol->comparador); 

        if (nodo_a_quitar == NULL)
                return NULL; 

        nodo_abb_t *nodo_a_quitar_anterior = abb_buscar_padre(arbol, nodo_a_quitar);
        
        void *elemento_nodo_a_quitar = nodo_a_quitar->elemento; 
        nodo_abb_t *izq = nodo_a_quitar->izquierda; 
        nodo_abb_t *der = nodo_a_quitar->derecha; 

        if (izq == NULL && der == NULL) {
                free(nodo_a_quitar);
                if (nodo_a_quitar_anterior == NULL) {
                        arbol->nodo_raiz = NULL; 
                } else if (nodo_a_quitar_anterior->derecha == nodo_a_quitar) {
                        nodo_a_quitar_anterior->derecha = NULL;
                } else {
                        nodo_a_quitar_anterior->izquierda = NULL;
                }

        } else if (izq != NULL && der != NULL) {
                nodo_abb_t *predecesor = buscar_predecesor_inorden(izq);
                nodo_a_quitar->elemento = predecesor->elemento;

                if (predecesor == nodo_a_quitar->izquierda) {
                        nodo_a_quitar->izquierda = predecesor->izquierda;
                } else {
                        nodo_abb_t *predecesor_anterior = abb_buscar_padre(arbol, predecesor);
                        predecesor_anterior->derecha = predecesor->izquierda;
                }
                free(predecesor);

        } else {
                if (nodo_a_quitar_anterior == NULL) {

                        if (izq != NULL) { arbol->nodo_raiz = izq; } 
                        else { arbol->nodo_raiz = der; }

                } else {
                        if (nodo_a_quitar_anterior->derecha == nodo_a_quitar) {

                            if (izq != NULL) { nodo_a_quitar_anterior->derecha = izq; } 
                            else { nodo_a_quitar_anterior->derecha = der;}

                        } else {

                            if (izq != NULL) { nodo_a_quitar_anterior->izquierda = izq; } 
                            else { nodo_a_quitar_anterior->izquierda = der; }
                        }
                }
                free(nodo_a_quitar);
        }
        arbol->tamanio--;
        return elemento_nodo_a_quitar;
}




bool abb_vacio(abb_t *arbol)
{
        if (arbol == NULL || arbol->tamanio == 0)
                return true;
        return false; 
}

size_t abb_tamanio(abb_t *arbol)
{
        if (abb_vacio(arbol))
                return 0;
        return arbol->tamanio; 
}

void abb_destruir_recursivo_postorden(nodo_abb_t *nodo_padre, void (*destructor)(void *))
{
        if (nodo_padre == NULL)  
            return; 
        
        abb_destruir_recursivo_postorden(nodo_padre->izquierda, destructor);
        abb_destruir_recursivo_postorden(nodo_padre->derecha, destructor);
        if (destructor != NULL) 
            destructor(nodo_padre->elemento);
        free(nodo_padre);  
        return; 
}

void abb_destruir(abb_t *arbol)
{
        if (abb_vacio(arbol)) {
                free(arbol); 
                return; 
        }
        
        abb_destruir_recursivo_postorden(arbol->nodo_raiz, NULL);
        free(arbol); 
}

void abb_destruir_todo(abb_t *arbol, void (*destructor)(void *))
{
        if (abb_vacio(arbol)) {
            free(arbol); 
            return; 
        }
        abb_destruir_recursivo_postorden(arbol->nodo_raiz, destructor);   
        free(arbol); 
}

bool abb_recorrido_preorden(nodo_abb_t *nodo_padre, bool (*funcion) (void *, void *), void *aux, size_t *invocaciones)
{
        if (nodo_padre == NULL)
                return true; 

        (*invocaciones)++; 
        if (funcion(nodo_padre->elemento, aux) == false)
                return false;

        bool resultado_funcion = abb_recorrido_preorden(nodo_padre->izquierda, funcion, aux, invocaciones); 

        if (resultado_funcion == false) 
                return false; 

        return abb_recorrido_preorden(nodo_padre->derecha, funcion, aux, invocaciones); 
}

bool abb_recorrido_inorden(nodo_abb_t *nodo_padre, bool (*funcion) (void *, void *), void *aux, size_t *invocaciones)
{
        if (nodo_padre == NULL)
                return true; 
        
        bool resultado_funcion = abb_recorrido_inorden(nodo_padre->izquierda, funcion, aux, invocaciones); 

        if (resultado_funcion == false) 
                return false; 

        (*invocaciones)++; 
        if (funcion(nodo_padre->elemento, aux) == false)
                return false; 

        return abb_recorrido_inorden(nodo_padre->derecha, funcion, aux, invocaciones); 
}

bool abb_recorrido_postorden(nodo_abb_t *nodo_padre, bool (*funcion) (void *, void *), void *aux, size_t *invocaciones)
{
        if (nodo_padre == NULL)
                return true; 
        
        bool resultado_funcion = abb_recorrido_postorden(nodo_padre->izquierda, funcion, aux, invocaciones); 

        if (resultado_funcion == false) 
                return false;

        resultado_funcion = abb_recorrido_postorden(nodo_padre->derecha, funcion, aux, invocaciones); 

        if (resultado_funcion == false) 
                return false;

        (*invocaciones)++; 
        if (funcion(nodo_padre->elemento, aux) == false)
                return false; 
        return true;
}


size_t abb_con_cada_elemento(abb_t *arbol, abb_recorrido recorrido,
			     bool (*funcion)(void *, void *), void *aux)
{
        if (arbol == NULL || funcion == NULL)
                return 0; 

        size_t invocaciones_funcion = 0; 

        if (recorrido == PREORDEN) {
                abb_recorrido_preorden(arbol->nodo_raiz, funcion, aux, &invocaciones_funcion); 
        } else if (recorrido == INORDEN) {
                abb_recorrido_inorden(arbol->nodo_raiz, funcion, aux, &invocaciones_funcion);
        } else {
                abb_recorrido_postorden(arbol->nodo_raiz, funcion, aux, &invocaciones_funcion); 
        }
        return invocaciones_funcion; 
}

bool abb_rellenar_vector(void *elemento, void *aux)
{
        vector_t *array = aux; 
        if (array->posicion >= array->tamanio)
                return false; 
        
        array->vector[array->posicion] = elemento; 
        array->posicion++; 
        return true; 
}


size_t abb_recorrer(abb_t *arbol, abb_recorrido recorrido, void **array,
		    size_t tamanio_array)
{
        if (arbol == NULL || tamanio_array == 0 || array == NULL)
                return 0; 

        vector_t array_aux = {.posicion = 0, .tamanio = tamanio_array, .vector = array}; 
        if (recorrido == PREORDEN) {
                abb_con_cada_elemento(arbol, PREORDEN, abb_rellenar_vector, &array_aux); 
        } else if (recorrido == INORDEN) {
                abb_con_cada_elemento(arbol, INORDEN, abb_rellenar_vector, &array_aux); 
        } else {
                abb_con_cada_elemento(arbol, POSTORDEN, abb_rellenar_vector, &array_aux); 
        }
        return array_aux.posicion;
}
