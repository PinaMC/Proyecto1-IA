#include "Map.h"
#include "Search.h"
#include "ColorMap.h"

#include <iostream>
#include <cstdlib>
using namespace std;

/*  De: Vicente Farías Piña
 Orden pruebas
Compilar con 
1- Make clean
2- Make
------------- Pruebas -------------
Ejecutar con simple.txt y coordenadas 1 1 6 4 para cada algoritmo:
./busqueda simple.txt 1 1 6 4 bfs
./busqueda simple.txt 1 1 6 4 greedy
./busqueda simple.txt 1 1 6 4 astar
./busqueda simple.txt 1 1 6 4 wastar 1.5

Ejecutar con medium.txt y coordenadas 1 1 9 9 para cada algoritmo:
./busqueda medium.txt 1 1 9 9 bfs
./busqueda medium.txt 1 1 9 9 greedy
./busqueda medium.txt 1 1 9 9 astar
./busqueda medium.txt 1 1 9 9 wastar 1.5

Ejecutar con perling_small_map.txt y coordenadas 1 1 9 15 para cada algoritmo:
./busqueda perling_small_map.txt 1 1 9 15 bfs
./busqueda perling_small_map.txt 1 1 9 15  greedy
./busqueda perling_small_map.txt 1 1 9 15 astar
./busqueda perling_small_map.txt 1 1 9 15 wastar 1.5

Ejecutar con perling_medium_map.txt y coordenadas 1 1 10 15 para cada algoritmo:
./busqueda perling_medium_map.txt 1 1 10 15 bfs
./busqueda perling_medium_map.txt 1 1 10 15 greedy
./busqueda perling_medium_map.txt 1 1 10 15 astar
./busqueda perling_medium_map.txt 1 1 10 15 wastar 1.5
*/

bool valid(const Map& map, pair<int,int> p){
    // Verificar límites
    if(p.first < 0 || p.first >= map.get_height() || 
       p.second < 0 || p.second >= map.get_width())
        return false;
    
    // Si es mapa de altura, todas las celdas son validas
    if(map.isHeightMap()){
        return true;
    }
    
    // Si es mapa binario, solo 0 es caminable
    return map.get_value(p.first,p.second) == 0;
}

int main(int argc, char *argv[]){

    if (argc < 7) {
        cerr << "Uso: " << argv[0] << " <mapa> x1 y1 x2 y2 <algoritmo> [w]\n";
        return 1;
    }

    Map map(argv[1]);
    ColorMap colorMap(map);
    colorMap.print();

    pair<int,int> start = {atoi(argv[2]), atoi(argv[3])};
    pair<int,int> goal  = {atoi(argv[4]), atoi(argv[5])};


    if(!valid(map,start) || !valid(map,goal)){
        cerr << "ERROR: Coordenadas inválidas (fuera de rango o en muro)\n";
        return 1;
    }

    string alg = argv[6];
    vector<pair<int,int>> path;
    float weight = 1.0f;

    if(alg == "bfs"){
        path = Search::BFS(map, start, goal);
    }
    else if(alg == "greedy"){
        path = Search::Greedy(map, start, goal);
    }
    else if(alg == "astar"){
        path = Search::Astar(map, start, goal);
    }
    else if(alg == "wastar"){
        if(argc < 8){
            cerr << "WA* necesita parámetro w\n";
            return 1;
        }
        weight = atof(argv[7]);
        path = Search::WAstar(map, start, goal, weight);
    }
    else{
        cerr << "Algoritmo no reconocido\n";
        return 1;
    }

    colorMap.print(path);

    if(path.empty()){
        cout << "PATH LENGTH: 0\n";
    } else {
        cout << "PATH LENGTH: " << path.size() << endl;
        double cost = Search::calculatePathCost(map, path);
        cout << "TOTAL COST: " << cost << endl;
    }

    return 0;
}