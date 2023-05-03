#include "pa2m.h"
#include "src/abb.h"

int comparardor_enteros(void *valor_1, void *valor_2)
{
    int *v1 = (int *) valor_1;
    int *v2 = (int *) valor_2;
    return *v1 - *v2; 
}

void pruebas_abb_crear()
{
    abb_t *abb = abb_crear(comparardor_enteros); 

    pa2m_afirmar(abb != NULL, "Se crea un abb correctamente");
    pa2m_afirmar(abb_vacio(abb) == true, "Un abb nuevo es vacío");
    pa2m_afirmar(abb_tamanio(abb) == 0, "Un abb vacío tiene 0 elementos");
    pa2m_afirmar(abb_tamanio(abb) == 0, "Un abb vacío tiene 0 elementos");

    abb_destruir(abb);       
}

void pruebas_abb_insertar_buscar()
{
    abb_t *abb = abb_crear(comparardor_enteros);

    int num_1 = 3;
    int num_2 = 5;
    int num_3 = 1; 

    abb_insertar(abb, &num_1); 
    pa2m_afirmar(abb_buscar(abb, &num_1) == &num_1, "Se inserta un elemento correctamente");
    pa2m_afirmar(abb_vacio(abb) == false, "Árbol con un elemento no es vacío");
    pa2m_afirmar(abb_tamanio(abb) == 1, "Árbol con un elemento tiene tamaño 1");

    int *elemento = abb_quitar(abb, &num_1);

    pa2m_afirmar(*elemento = num_1, "Quitar quita el único elemento en el árbol");
    pa2m_afirmar(abb_vacio(abb) == true, "Un árbol sin elementos es vacío");
    pa2m_afirmar(abb_tamanio(abb) == 0, "Un árbol sin elementos tiene tamaño 0");

    abb_insertar(abb, &num_1);
    abb_insertar(abb, &num_2);
    abb_insertar(abb, &num_3);
    abb_insertar(abb, &num_1);
    abb_insertar(abb, &num_2);
    abb_insertar(abb, &num_1);

    pa2m_afirmar(abb_vacio(abb) == false, "Puedo insertar varios elementos. Árbol no es vacío");
    pa2m_afirmar(abb_tamanio(abb) == 6, "El tamaño del árbol es correcto");
    pa2m_afirmar(abb_buscar(abb, &num_1) == &num_1, "Encuentro el elemento buscado");
    pa2m_afirmar(abb_buscar(abb, &num_2) == &num_2, "Encuentro el elemento buscado");
    pa2m_afirmar(abb_buscar(abb, &num_3) == &num_3, "Encuentro el elemento buscado");
    pa2m_afirmar(abb_quitar(abb, &num_1) == &num_1, "Encuentro el elemento y lo quito correctamente");
    pa2m_afirmar(abb_buscar(abb, &num_1) == &num_1, "Quito un elemento que está repetido. Sigo encontrándolo");
    pa2m_afirmar(abb_tamanio(abb) == 5, "Se actualiza el tamaño del árbol después de quitar");

    int *nulo = NULL; 

    abb_insertar(abb, &nulo);
    pa2m_afirmar(abb_buscar(abb, &nulo) == &nulo, "Puedo insertar elemento NULL");
    pa2m_afirmar(abb_tamanio(abb) == 6, "Se actualiza el tamaño correctamente");
    pa2m_afirmar(abb_quitar(abb, &nulo) == &nulo, "Puedo quitar un elemento NULL correctamente");
    abb_destruir(abb);
}


void mas_uno(void *n)
{
    int *numero = (int *) n; 
    (*numero)++; 
}

void pruebas_abb_destruir_todo()
{
    abb_t *abb = abb_crear(comparardor_enteros);

    int *num_1 = malloc(1 * sizeof(int)); 
    *num_1 = 1;
    int *num_2 = malloc(1 * sizeof(int)); 
    *num_2 = 2;
    int *num_3 = malloc(1 * sizeof(int)); 
    *num_3 = 3;
    
    abb_insertar(abb, num_1);
    abb_insertar(abb, num_2);
    abb_insertar(abb, num_3);

    abb_destruir_todo(abb, free);  

    abb_t *abb_1 = abb_crear(comparardor_enteros);

    int n_1 = 1;
    int n_2 = 2;
    int n_3 = 3; 

    abb_insertar(abb_1, &n_1);
    abb_insertar(abb_1, &n_2);
    abb_insertar(abb_1, &n_3);

    abb_destruir_todo(abb_1, mas_uno);

    pa2m_afirmar(n_1 = 2, "Destructor fue aplicado al elemento");
    pa2m_afirmar(n_2 = 3, "Destructor fue aplicado al elemento");
    pa2m_afirmar(n_3 = 4, "Destructor fue aplicado al elemento");

}

bool comparar_elementos(void *elemento, void *parametro)
{
    int *elemento_arbol = (int *) elemento; 
    int *parametro_a_comparar = (int *) parametro; 

    if (elemento_arbol == parametro_a_comparar)
        return false;
    return true; 
}


void pruebas_abb_con_cada_elemento()
{
    abb_t *abb = abb_crear(comparardor_enteros);

    int n_1 = 58, n_2 = 98, n_3 = 45;
    int n_4 = 36, n_5 = 64, n_6 = 20; 
    int n_7 = 55, n_8 = 15, n_9 = 8;
    int n_10 = 33, n_11 = 42, n_12 = 10; 

    abb_insertar(abb, &n_1); abb_insertar(abb, &n_2);
    abb_insertar(abb, &n_3); abb_insertar(abb, &n_4);
    abb_insertar(abb, &n_5); abb_insertar(abb, &n_6);
    abb_insertar(abb, &n_7); abb_insertar(abb, &n_8);
    abb_insertar(abb, &n_9); abb_insertar(abb, &n_10);
    abb_insertar(abb, &n_11); abb_insertar(abb, &n_12);

    pa2m_afirmar(abb_con_cada_elemento(NULL, PREORDEN, comparar_elementos, &n_6) == 0, 
                "Si el árbol es NULL devuelve 0");
    pa2m_afirmar(abb_con_cada_elemento(abb, PREORDEN, NULL, &n_6) == 0, 
                "Si la función es NULL devuelve 0");

    pa2m_afirmar(abb_con_cada_elemento(abb, PREORDEN, comparar_elementos, &n_6) == 4, 
                "Árbol con cada elemento PREORDEN devuelve la cantidad de elementos recorridos correcto");
    pa2m_afirmar(abb_con_cada_elemento(abb, PREORDEN, comparar_elementos, &n_5) == 12, 
                "Árbol con cada elemento PREORDEN devuelve la cantidad de elementos recorridos correcto");
    pa2m_afirmar(abb_con_cada_elemento(abb, PREORDEN, comparar_elementos, &n_11) == 9, 
                "Árbol con cada elemento PREORDEN devuelve la cantidad de elementos recorridos correcto");

    pa2m_afirmar(abb_con_cada_elemento(abb, INORDEN, comparar_elementos, &n_9) == 1, 
                "Árbol con cada elemento INORDEN devuelve la cantidad de elementos recorridos correcto");
    pa2m_afirmar(abb_con_cada_elemento(abb, INORDEN, comparar_elementos, &n_4) == 6, 
                "Árbol con cada elemento INORDEN devuelve la cantidad de elementos recorridos correcto");
    pa2m_afirmar(abb_con_cada_elemento(abb, INORDEN, comparar_elementos, &n_1) == 10, 
                "Árbol con cada elemento INORDEN devuelve la cantidad de elementos recorridos correcto");

    pa2m_afirmar(abb_con_cada_elemento(abb, POSTORDEN, comparar_elementos, &n_12) == 1, 
                "Árbol con cada elemento POSTORDEN vuelve la cantidad de elementos recorridos correcto");
    pa2m_afirmar(abb_con_cada_elemento(abb, POSTORDEN, comparar_elementos, &n_8) == 3, 
                "Árbol con cada elemento POSTORDEN devuelve la cantidad de elementos recorridos correcto");
    pa2m_afirmar(abb_con_cada_elemento(abb, POSTORDEN, comparar_elementos, &n_1) == 12, 
                "Árbol con cada elemento POSTORDEN devuelve la cantidad de elementos recorridos correcto");
    abb_destruir(abb);
}

void pruebas_abb_recorrer()
{
    abb_t *abb = abb_crear(comparardor_enteros);
    int *array[30]; 
    int *array_mas_chico[5]; 
    
    int n_1 = 58, n_2 = 98, n_3 = 45;
    int n_4 = 36, n_5 = 64, n_6 = 20; 
    int n_7 = 55, n_8 = 15, n_9 = 8;
    int n_10 = 33, n_11 = 42, n_12 = 10; 

    abb_insertar(abb, &n_1); abb_insertar(abb, &n_2);
    abb_insertar(abb, &n_3); abb_insertar(abb, &n_4);
    abb_insertar(abb, &n_5); abb_insertar(abb, &n_6);
    abb_insertar(abb, &n_7); abb_insertar(abb, &n_8);
    abb_insertar(abb, &n_9); abb_insertar(abb, &n_10);
    abb_insertar(abb, &n_11); abb_insertar(abb, &n_12);

    size_t cantidad_exitosa_1 = abb_recorrer(abb, PREORDEN, (void **) array, 30);
    pa2m_afirmar(cantidad_exitosa_1 == 12, 
                "Puedo almacenar correctamente recorriendo PREORDEN teniendo vector más grande que la cantidad de elementos");
    size_t cantidad_exitosa_2 = abb_recorrer(abb, INORDEN, (void **) array, 30);
    pa2m_afirmar(cantidad_exitosa_2 == 12, 
                "Puedo almacenar correctamente recorriendo INORDEN teniendo vector más grande que la cantidad de elementos");
    size_t cantidad_exitosa_3 = abb_recorrer(abb, POSTORDEN, (void **) array, 30);
    pa2m_afirmar(cantidad_exitosa_3 == 12, 
                "Puedo almacenar correctamente recorriendo POSTORDEN teniendo vector más grande que la cantidad de elementos");
    size_t cantidad_exitosa_4 = abb_recorrer(abb, PREORDEN, (void **) array_mas_chico, 5);
    pa2m_afirmar(cantidad_exitosa_4 == 5, 
                "Puedo almacenar correctamente recorriendo PREORDEN teniendo vector más chico que la cantidad de elementos");
    size_t cantidad_exitosa_5 = abb_recorrer(abb, INORDEN, (void **) array_mas_chico, 5);
    pa2m_afirmar(cantidad_exitosa_5 == 5, 
                "Puedo almacenar correctamente recorriendo INORDEN teniendo vector más chico que la cantidad de elementos");
    size_t cantidad_exitosa_6 = abb_recorrer(abb, POSTORDEN, (void **) array_mas_chico, 5);
    pa2m_afirmar(cantidad_exitosa_6 == 5, 
                "Puedo almacenar correctamente recorriendo POSTORDEN teniendo vector más chico que la cantidad de elementos");

    pa2m_afirmar(abb_recorrer(abb, PREORDEN, NULL, 30) == 0, 
                "Cantidad de elementos en almacenada en un vector NULL es 0");
    pa2m_afirmar(abb_recorrer(NULL, PREORDEN, (void **) array, 30) == 0, 
                "Cantidad de elementos almacenada para un árbol NULL es 0");
    pa2m_afirmar(abb_recorrer(abb, PREORDEN, (void **) array, 0) == 0, 
                "Si el tope del vector es 0 la cantidad de elementos recorrida también es 0");

    abb_destruir(abb);
}

void pruebas_abb_recorrer_contenido_vector()
{
    abb_t *abb = abb_crear(comparardor_enteros);
    int *array[30]; 
    int *array_mas_chico[5]; 

    int array_preorden[12] = {58, 45, 36, 20, 15, 8, 10, 33, 42, 55, 98, 64};
    int array_preorden_chico[5] = {58, 45, 36, 20, 15};
    int array_inorden[12] = {8, 10, 15, 20, 33, 36, 42, 45, 55, 58, 64, 98};
    int array_inorden_chico[5] = {8, 10, 15, 20, 33};
    int array_postorden[12] = {10, 8, 15, 33, 20, 42, 36, 55, 45, 64, 98, 58};
    int array_postorden_chico[5] = {10, 8, 15, 33, 20};

    bool iguales_preorden = true; 
    bool iguales_inorden = true; 
    bool iguales_postorden = true; 
    
    bool iguales_preorden_chico = true; 
    bool iguales_inorden_chico = true; 
    bool iguales_postorden_chico = true; 

    int n_1 = 58, n_2 = 98, n_3 = 45;
    int n_4 = 36, n_5 = 64, n_6 = 20; 
    int n_7 = 55, n_8 = 15, n_9 = 8;
    int n_10 = 33, n_11 = 42, n_12 = 10; 

    abb_insertar(abb, &n_1); abb_insertar(abb, &n_2);
    abb_insertar(abb, &n_3); abb_insertar(abb, &n_4);
    abb_insertar(abb, &n_5); abb_insertar(abb, &n_6);
    abb_insertar(abb, &n_7); abb_insertar(abb, &n_8);
    abb_insertar(abb, &n_9); abb_insertar(abb, &n_10);
    abb_insertar(abb, &n_11); abb_insertar(abb, &n_12);

    abb_recorrer(abb, PREORDEN, (void **) array, 30);

    for (size_t i = 0; i < 12; i++) {
        if (*array[i] != array_preorden[i])
            iguales_preorden = false; 
    }
    pa2m_afirmar(iguales_preorden == true, 
                "El vector tiene cargado todos los elementos de manera PREORDEN correctamente");

    abb_recorrer(abb, PREORDEN, (void **) array_mas_chico, 5);
        for (size_t i = 0; i < 5; i++) {
        if (*array_mas_chico[i] != array_preorden_chico[i])
            iguales_preorden_chico = false; 
    }
    pa2m_afirmar(iguales_preorden_chico == true, 
                "El vector tiene cargado parte de los elementos de manera PREORDEN correctamente");



    abb_recorrer(abb, INORDEN, (void **) array, 30);

    for (size_t i = 0; i < 12; i++) {
        if (*array[i] != array_inorden[i])
            iguales_inorden = false; 
    }
    pa2m_afirmar(iguales_inorden == true, 
                "El vector tiene cargado todos los elementos de manera INORDEN correctamente");

    abb_recorrer(abb, INORDEN, (void **) array_mas_chico, 5);

    for (size_t i = 0; i < 5; i++) {
        if (*array_mas_chico[i] != array_inorden_chico[i])
            iguales_inorden_chico = false; 
    }
    pa2m_afirmar(iguales_inorden_chico == true, 
                "El vector tiene cargado parte de los elementos de manera INORDEN correctamente");

    

    abb_recorrer(abb, POSTORDEN, (void **) array, 30);

    for (size_t i = 0; i < 12; i++) {
        if (*array[i] != array_postorden[i])
            iguales_postorden = false; 
    }
    pa2m_afirmar(iguales_postorden == true, 
                "El vector tiene cargado todos los elementos de manera POSTORDEN correctamente");

    abb_recorrer(abb, POSTORDEN, (void **) array_mas_chico, 5);

    for (size_t i = 0; i < 5; i++) {
        if (*array_mas_chico[i] != array_postorden_chico[i])
            iguales_postorden_chico = false; 
    }
    pa2m_afirmar(iguales_postorden_chico == true, 
                "El vector tiene cargado parte de los elementos de manera POSTORDEN correctamente");

    abb_destruir(abb);
}

void pruebas_abb_quitar_insertar_recorrer()
{
    abb_t *abb = abb_crear(comparardor_enteros);

    int n_1 = 58, n_2 = 98, n_3 = 45;
    int n_4 = 36, n_5 = 64, n_6 = 20; 
    int n_7 = 55, n_8 = 15, n_9 = 8;
    int n_10 = 33, n_11 = 42, n_12 = 10; 

    abb_insertar(abb, &n_1); abb_insertar(abb, &n_2);
    abb_insertar(abb, &n_3); abb_insertar(abb, &n_4);
    abb_insertar(abb, &n_5); abb_insertar(abb, &n_6);
    abb_insertar(abb, &n_7); abb_insertar(abb, &n_8);
    abb_insertar(abb, &n_9); abb_insertar(abb, &n_10);
    abb_insertar(abb, &n_11); abb_insertar(abb, &n_12);
    abb_insertar(abb, &n_5); abb_insertar(abb, &n_6);
    abb_insertar(abb, &n_7); abb_insertar(abb, &n_8);

    int *array[16]; 
    int array_preorden[16] = {58, 45, 36, 20, 15, 8, 10, 15, 20, 33, 42, 55, 55, 64, 98, 64};
    bool iguales_preorden = true;

    abb_recorrer(abb, PREORDEN, (void **) array, 5);
        for (size_t i = 0; i < 5; i++) {
        if (*array[i] != array_preorden[i])
            iguales_preorden = false; 
    }
    pa2m_afirmar(iguales_preorden == true, 
                "El vector tiene cargado todos los elementos recorriendo PREORDEN el árbol");

    int *array_sin_n_1[15];
    int *elemento_extraido_1 = abb_quitar(abb, &n_1);
    int array_preorden_sin_n_1[15] = {55, 45, 36, 20, 15, 8, 10, 15, 20, 33, 42, 55, 98, 64, 64};
    bool iguales_preorden_sin_n_1 = true; 

    abb_recorrer(abb, PREORDEN, (void **) array_sin_n_1, 15);
    for (size_t i = 0; i < 15; i++) {
        if (*array_sin_n_1[i] != array_preorden_sin_n_1[i])
            iguales_preorden_sin_n_1 = false; 
    }
    pa2m_afirmar(elemento_extraido_1 == &n_1, 
                "Elemento extraido es el correcto");
    pa2m_afirmar(iguales_preorden_sin_n_1 == true, 
                "Quito la raiz y el vector sigue teniendo cargado todos los elementos recorriendo PREORDEN el árbol");

    int *array_sin_n_4[14];
    int *elemento_extraido_2 = abb_quitar(abb, &n_4);
    int array_inorden_sin_n_4[14] = {8, 10, 15, 15, 20, 20, 33, 42, 45, 55, 55, 64, 64, 98};
    bool iguales_inorden_sin_n_4 = true; 

    abb_recorrer(abb, INORDEN, (void **) array_sin_n_4, 14);
    for (size_t i = 0; i < 14; i++) {
        if (*array_sin_n_4[i] != array_inorden_sin_n_4[i])
            iguales_inorden_sin_n_4 = false; 
    }
    
    pa2m_afirmar(elemento_extraido_2 == &n_4, 
                "Elemento extraido es el correcto");
    pa2m_afirmar(iguales_inorden_sin_n_4 == true, 
                "Quito la raiz y el vector sigue teniendo cargado todos los elementos recorriendo INORDEN el árbol");
    
    int *array_sin_n_8[13];
    int *elemento_extraido_3 = abb_quitar(abb, &n_8);
    int array_postorden_sin_n_8[13] = {10, 8, 20, 15, 20, 42, 33, 55, 45, 64, 64, 98, 55};
    bool iguales_postorden_sin_n_8 = true; 

    abb_recorrer(abb, POSTORDEN, (void **) array_sin_n_8, 14);
    for (size_t i = 0; i < 13; i++) {
        if (*array_sin_n_8[i] != array_postorden_sin_n_8[i])
            iguales_postorden_sin_n_8 = false; 
    }
    
    pa2m_afirmar(elemento_extraido_3 == &n_8, 
                "Elemento extraido es el correcto");
    pa2m_afirmar(iguales_postorden_sin_n_8 == true, 
                "Quito la raiz y el vector sigue teniendo cargado todos los elementos recorriendo POSTORDEN el árbol");


    abb_destruir(abb);
}


int main()
{
	pa2m_nuevo_grupo(
		"\n======================== PRUEBAS TDA ABB ========================");

    pa2m_nuevo_grupo(
		"\n Pruebas ABB crear");
	pruebas_abb_crear();

    pa2m_nuevo_grupo(
		"\n Pruebas ABB insertar, buscar y quitar");
	pruebas_abb_insertar_buscar();

    pa2m_nuevo_grupo(
		"\n Pruebas ABB destruir todo");
	pruebas_abb_destruir_todo();

    pa2m_nuevo_grupo(
		"\n Pruebas ABB con cada elemento");
	pruebas_abb_con_cada_elemento();

    pa2m_nuevo_grupo(
		"\n Pruebas ABB recorrer");
	pruebas_abb_recorrer();

    pa2m_nuevo_grupo(
		"\n Pruebas ABB contenido del vector");
	pruebas_abb_recorrer_contenido_vector();

    pa2m_nuevo_grupo(
		"\n Pruebas ABB quitar, insertar y volver a recorrer");
	pruebas_abb_quitar_insertar_recorrer();


	return pa2m_mostrar_reporte();
}
