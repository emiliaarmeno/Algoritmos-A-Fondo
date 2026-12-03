
#include <iostream>

#include "../biblioteca/funciones/millis.hpp"
#include "../biblioteca/funciones/files.hpp"
#include "../biblioteca/funciones/strings.hpp"
#include "../biblioteca/tads/parte1/Fecha.hpp"
#include "../biblioteca/tads/parte1/Coll.hpp"
#include "../biblioteca/tads/parte2/Array.hpp"
#include "../biblioteca/tads/parte2/List.hpp"
#include "../biblioteca/tads/parte2/Map.hpp"
#include "../biblioteca/tads/parte2/Queue.hpp"
#include "../biblioteca/tads/parte2/Stack.hpp"

using std::cin;
using std::cout;
using std::endl;
using std::getline;
using std::string;
using std::to_string;


struct Orden
{
    int idOrden;
    int idCli;
    int fecha;
    int cantItems;
};

struct Detalle
{
    int idProd;
    int cant;
};

struct Producto
{
    int idProd;
    char desc[20];
    int stockActual;
    int stockMinimo;
    int stockReposi;
};

List<Producto> productosSubir(FILE* f)
{
    List<Producto> ret = list<Producto>();
    Producto p;  // asi no lo defino cada vez

    unsigned char cantPrdouctos = read<unsigned char>(f);

    for(int i = 0; i < cantPrdouctos; i++)
    {
        p = read<Producto>(f);
        listAdd<Producto>(ret, p);
    }

    return ret;
}

int cmpPId(Producto p, int id)
{
    return p.idProd - id;
}

bool stockSuficiente(Producto p, int cantReq)
{  // aca no modifico nada, todavia no tengo habilitado el movimiento de stock
    bool suf;
    // si no alcanza lo que pide (si es cero si alcanza)
    if((p.stockActual - cantReq) < 0)
    {
        suf = false;
    }
    else
    {
        suf = true;
    }
    return suf;
}

void stockActualizar(List<Detalle> detalles, List<Producto>& lProd)
{
    Detalle* d;
    Producto* p;
    // recorro la lista de detalles
    listReset<Detalle>(detalles);
    while(listHasNext<Detalle>(detalles))
    {
        d = listNext<Detalle>(detalles);
        // agarro el producto del detalle
        p = listFind<Producto>(lProd, d->idProd, cmpPId);
        // le saco la cantidad del detalle, se modifica por ser puntero
        p->stockActual = (p->stockActual - d->cant);
    }
}

/* 
void agregarLista(List<Detalle>& anteriores, List<Detalle> aux){
    
    listReset<Detalle>(aux);
    while(listHasNext<Detalle>(aux)){
        Detalle* d = listNext<Detalle>(aux);
        listAdd<Detalle>(anteriores, *d);
    }

} */


Map<int, List<Detalle>> ordenesProcesar(FILE* f, List<Producto>& lProd)
{
    Map<int, List<Detalle>> aceptadas = map<int, List<Detalle>>();
    List<Detalle> aux = list<Detalle>();  // aca guardo temporalmente lo que pide en la orden, antes de modificar cosas
    bool suficiente;
    
    // mientras que haya ordenes para leer
    Orden o = read<Orden>(f);
    while(!feof(f))
    {
        suficiente = true;  // reseteo flag

        // mientras que siga teniendo que leer detalles (leo todos asi cuando sale lo proximo a leer es una orden)
        for(int i=0; i<o.cantItems; i++)
        {  
            Detalle d = read<Detalle>(f);
            // busco el producto que quiere en mi lista de productos
            Producto* p = listFind<Producto>(lProd, d.idProd, cmpPId);

            if(stockSuficiente(*p, d.cant))
            {
                listAdd<Detalle>(aux, d);  // stockSuficiente? lo agrego a la lista auxiliar
            }
            else
            {
                // si no hay suficiente stock cambio el bool asi cuando sale el if funciona
                suficiente = false;
            }
        }

        // salio porque no es suficiente el stock o porque leyo todos
        if(suficiente)
        {   
            // como alcanza el stock meto los detalles en mi map de aceptadas
            
           //discover por si el cliente ya hizo una orden
            mapDiscover<int, List<Detalle>>(aceptadas, o.idCli, aux); 

           /*  List<Detalle>* anteriores = mapGet<int, List<Detalle>>(aceptadas, o.idCli);
            if(anteriores != NULL){
                agregarLista(*anteriores, aux); //si ya habia una orden le agrego la de recien 
                mapPut<int, List<Detalle>>(aceptadas, o.idCli, *anteriores);
            }else{
                mapPut<int, List<Detalle>>(aceptadas, o.idCli, aux);
            }
            */

            stockActualizar(aux, lProd); // modifico el stock del producto
        }

        listFree<Detalle>(aux);  // libero la lista

        o = read<Orden>(f);

    }

    return aceptadas;
}

void ordenesAceptMostrar(Map<int, List<Detalle>> aceptadas, List<Producto> lProd)
{
    int idCliente;

    cout << "=== PRODUCTOS ORDENADOS POR CLIENTE (ORDENES ACEPTADAS) === " << endl;
    // recorro los detalles
    mapReset<int, List<Detalle>>(aceptadas);
    while(mapHasNext<int, List<Detalle>>(aceptadas))
    {
        idCliente = mapNextKey<int, List<Detalle>>(aceptadas);
        cout << "Cliente " << idCliente << ":" << endl;
        // agarro la lista de los detalles y la recorro
        List<Detalle>* detalles = mapGet<int, List<Detalle>>(aceptadas, idCliente);
        listReset<Detalle>(*detalles);
        while(listHasNext<Detalle>(*detalles))
        {
            Detalle* d = listNext<Detalle>(*detalles);
            Producto* p = listFind<Producto>(lProd, d->idProd, cmpPId);
            cout << " - [" << d->idProd << "] " << p->desc << ": " << d->cant << endl;
        }
    }
}

int main()
{
    FILE* f = fopen("ejercicios/DATOS2-12.dat", "r+b");
    if( f==NULL ){ cout << "No se pudo abrir el archivo" << endl; return 1; };

    // subo los productos a memoria
    List<Producto> lProd = productosSubir(f);

    // proceso las ordenes
    Map<int, List<Detalle>> aceptadas = ordenesProcesar(f, lProd);

    ordenesAceptMostrar(aceptadas, lProd);

    fclose(f);
    return 0;
}