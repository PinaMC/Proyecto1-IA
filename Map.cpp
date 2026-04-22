#include "Map.h"
#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

Map::Map():h(0),w(0),height_map(false){}

Map::Map(string filename){

    ifstream file(filename);
    if(!file.is_open()){
        cerr<<"Error al abrir el file: "<<filename<<endl;
        exit(1);
    }

    file>>h>>w; 

    _map.resize(h, vector<int>(w));

    int minValue = std::numeric_limits<int>::max();
    int maxValue = std::numeric_limits<int>::min();
    for(int i = 0; i < h; i++){
        for(int j = 0; j < w; j++){
            file >> _map[i][j];
            minValue = std::min(minValue, _map[i][j]);
            maxValue = std::max(maxValue, _map[i][j]);
        }
    }
    // Es mapa de altura si tiene más de 2 niveles distintos (no es binario 0/1)
    height_map = (maxValue > 1);
    file.close();
}   

Map::Map(const Map& rhs):h(rhs.h),w(rhs.w),height_map(rhs.height_map),_map(rhs._map){}

Map::~Map(){}

Map& Map::operator=(const Map& rhs){
    if(this==&rhs)return *this;
    h=rhs.h;
    w=rhs.w;
    _map=rhs._map;
    return *this;
}
   
void Map::print() const{
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            cout<<_map[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<endl;
}

void Map::print(vector<pair<int,int>> path) const{
    auto __map=_map;

    if(path.empty()){
        print();
        return;
    }

    __map[path[0].first][path[0].second]=2;

    for(int i=1;i<(int)path.size()-1;i++){
         __map[path[i].first][path[i].second]=4;
    }

    if(path.size() > 1){
        __map[path[path.size()-1].first][path[path.size()-1].second]=3;
    }

    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            cout<<__map[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<endl;
}


int Map::get_height() const{
    return h;
}

int Map::get_width() const{
    return w;
}

int Map::get_value(int i, int j) const{
    return _map[i][j];
}

bool Map::isHeightMap() const{
    return height_map;
}

bool Map::isObstacle(int i, int j) const{
    return !height_map && _map[i][j] == 1;
}

bool operator==(const Map& lhs, const Map& rhs){
    return lhs.h==rhs.h && lhs.w==rhs.w && lhs._map==rhs._map;
}