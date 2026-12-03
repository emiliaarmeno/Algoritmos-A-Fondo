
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


struct Materia
{
    int idMat;
    char desc[20];
    int dto;
    int cupoMin;
    int cupoMax;
};

struct RMateria{
    Materia m; 
    Map<char, int> cntAnotXTurno;
};

struct Inscripcion
{
    int idEst;
    int idMat;
    char turno;
    int fecha;
};

RMateria rMateria(Materia m){
    RMateria rm; 
    rm.m=m;
    mapPut(rm.cntAnotXTurno, 'M', 0);
    mapPut(rm.cntAnotXTurno, 'T', 0);
    mapPut(rm.cntAnotXTurno, 'N', 0);
    return rm; 
}

List<RMateria> materiasSubir(FILE* f){
    List<RMateria> materias = list<RMateria>();
    unsigned char cantMaterias = read<unsigned char>(f);
    for(int i=0; i<cantMaterias; i++){
        Materia m = read<Materia>(f);
        RMateria rm = rMateria(m);
        listAdd<RMateria>(materias, rm);
    }
    return materias; 
}

int cmpRMId(RMateria rm, int id){
    return rm.m.idMat-id; 
}

void inscripcionesProcesar(FILE* f, List<RMateria>& materias){

    Inscripcion ins = read<Inscripcion>(f);
    while(!feof(f)){
        RMateria* rm = listFind<RMateria>(materias, ins.idMat, cmpRMId); //agarro la materia a la que se inscribe
        int* cantAnotados = mapGet<char, int>(rm->cntAnotXTurno, ins.turno);
        cantAnotados++; 

        ins = read<Inscripcion>(f);
    }
}

string turnoMostrar(char turno){
    if(turno == 'M'){
        return "Mañana"; 
    }
}

void putno1Mostrar(List<RMateria> lMat){
    listReset<RMateria>(lMat); 
    while(listHasNext<RMateria>(lMat)){
        RMateria* rm = listNext<RMateria>(lMat); 
        cout << rm->m.desc << endl; 
        mapReset<char, int>(rm->cntAnotXTurno);
        while(mapHasNext<char, int>(rm->cntAnotXTurno)){
            char turno = mapNextKey<char, int>(rm->cntAnotXTurno);
            cout << turnoMostrar(turno) << endl; 
            int* cantAnotadosTurno = mapGet<char, int>(rm->cntAnotXTurno, turno); 

        }
    }

}

int main()
{

    FILE* f = fopen("DATOS.dat", "r+b");
    List<RMateria> lMat = materiasSubir(f);
    inscripcionesProcesar(f, lMat);
    putno1Mostrar(lMat);
    fclose(f);
    return 0;
}
