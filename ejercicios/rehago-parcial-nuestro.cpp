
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


int main()
{
    cout<<"Hola Mundo!"<<endl;
    return 0;
}
