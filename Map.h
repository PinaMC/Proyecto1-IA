#pragma once
#include <string>
#include <vector>

class Map{

protected:
    int h;
    int w;
    bool height_map;
    std::vector<std::vector<int>> _map;

public:
    Map();                              //constructs empty map
    Map(std::string filename);          //constructs from data in a file
    Map(const Map& rhs);                //copy constructor
    ~Map();                             //destructor
    Map& operator=(const Map& rhs);     //assignment operator
   
    void print() const;                 
    void print(std::vector<std::pair<int,int>>) const;

    int get_height() const;
    int get_width() const;
    int get_value(int i, int j) const;
    bool isHeightMap() const;
    bool isObstacle(int i, int j) const;

    friend bool operator==(const Map& lhs, const Map& rhs);
    friend class Search;                
};

bool operator==(const Map& lhs, const Map& rhs);