#include "Search.h"
#include <queue>
#include <chrono>
#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <limits>
#include <deque>
#include <cmath>

//codigo que tiene los algotirmos de busqueda
namespace std
{
    template<> struct hash<std::pair<int,int>>
    {
        std::size_t operator()( const std::pair<int,int> & p) const noexcept
        {
            hash<int> hasher;
            return hasher(p.first) ^ (hasher(p.second)<<1);
        }
    };
}


double heuristic(std::pair<int,int> a, std::pair<int,int> b){
    return sqrt(pow(a.first - b.first,2) + pow(a.second - b.second,2));
}

double movementCost(const Map& map, const std::pair<int,int>& from, const std::pair<int,int>& to){
    int dx = std::abs(from.first - to.first);
    int dy = std::abs(from.second - to.second);
    double cost = (dx == 1 && dy == 1) ? 1.41 : 1.0;
    if(map.isHeightMap()){
        cost += std::abs(map.get_value(to.first,to.second) - map.get_value(from.first,from.second));
    }
    return cost;
}

// reconstrucción
std::vector<std::pair<int,int>> Search::reconstruct(
    const std::unordered_map<std::pair<int,int>,std::pair<int,int>> &pathCache,
    const std::pair<int,int> &goal){

    std::deque<std::pair<int,int>> nodes;
    auto node = goal;

    while(pathCache.find(node) != pathCache.end()){
        nodes.push_front(node);
        node = pathCache.at(node);
    }

    nodes.push_front(node);
    return std::vector<std::pair<int,int>>(nodes.begin(), nodes.end());
}

// ------BFS--------
std::vector<std::pair<int,int>> Search::BFS(const Map& map, std::pair<int,int> start, std::pair<int,int> goal){
    std::cout<<"===========================\nRunning BFS...\n";
    auto startTime = std::chrono::high_resolution_clock::now();

    std::pair<int,int> dirs[] {
        {-1,0},{0,1},{1,0},{0,-1}, // movimientos cardinales
        {-1,-1},{-1,1},{1,-1},{1,1} // movimientos diagonales
    };

    bool visited[map.h][map.w]{false};
    std::queue<std::pair<int,int>> OPEN;
    std::unordered_map<std::pair<int,int>,std::pair<int,int>> pathCache;

    OPEN.push(start);
    visited[start.first][start.second] = true;

    while(!OPEN.empty()){
        auto pos = OPEN.front();
        OPEN.pop();

        if(pos == goal){
            auto endTime = std::chrono::high_resolution_clock::now();

            int count = 0;
            for(int i=0;i<map.h;i++)
                for(int j=0;j<map.w;j++)
                    if(visited[i][j]) count++;

            std::cout<<"VISITO: "<<count <<" NODOS" <<std::endl;
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
            std::cout << "FOUND in " << duration.count() << " microseconds\n";

            return reconstruct(pathCache,pos);
        }

        for(auto dir:dirs){
            auto next = pos;
            next.first += dir.first;
            next.second += dir.second;

            if(next.first < 0 || next.first >= map.h || next.second < 0 || next.second >= map.w)
                continue;

            if(map.isObstacle(next.first,next.second) || visited[next.first][next.second])
                continue;

            OPEN.push(next);
            visited[next.first][next.second] = true;
            pathCache[next] = pos;
        }
    }

    std::cout<<"NOT FOUND!!!!\n";
    return {};
}

// ------GREEDY----
std::vector<std::pair<int,int>> Search::Greedy(const Map& map, std::pair<int,int> start, std::pair<int,int> goal){
    std::cout<<"===========================\nRunning Greedy...\n";
    auto startTime = std::chrono::high_resolution_clock::now();

    auto cmp = [&](std::pair<int,int> a, std::pair<int,int> b){
        return heuristic(a,goal) > heuristic(b,goal);
    };

    std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, decltype(cmp)> OPEN(cmp);

    bool visited[map.h][map.w]{false};
    std::unordered_map<std::pair<int,int>,std::pair<int,int>> pathCache;

    std::pair<int,int> dirs[]{{-1,0},{0,1},{1,0},{0,-1},{-1,-1},{-1,1},{1,-1},{1,1}};

    OPEN.push(start);
    visited[start.first][start.second] = true;

    while(!OPEN.empty()){
        auto pos = OPEN.top(); OPEN.pop();

        if(pos == goal){
            auto endTime = std::chrono::high_resolution_clock::now();

            int count = 0;
            for(int i=0;i<map.h;i++)
                for(int j=0;j<map.w;j++)
                    if(visited[i][j]) count++;

            std::cout<<"VISITO: "<<count <<" NODOS" <<std::endl;
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
            std::cout << "FOUND in " << duration.count() << " microseconds\n";

            return reconstruct(pathCache,pos);
        }

        for(auto dir:dirs){
            auto next = pos;
            next.first += dir.first;
            next.second += dir.second;

            if(next.first < 0 || next.first >= map.h || next.second < 0 || next.second >= map.w)
                continue;

            if(map.isObstacle(next.first,next.second) || visited[next.first][next.second])
                continue;

            OPEN.push(next);
            visited[next.first][next.second] = true;
            pathCache[next] = pos;
        }
    }

    std::cout<<"NOT FOUND!!!!\n";
    return {};
}

// -------A*-----
std::vector<std::pair<int,int>> Search::Astar(const Map& map, std::pair<int,int> start, std::pair<int,int> goal){
    std::cout<<"===========================\nRunning A*...\n";
    auto startTime = std::chrono::high_resolution_clock::now();

    std::unordered_map<std::pair<int,int>, double> gScore;
    std::unordered_map<std::pair<int,int>, std::pair<int,int>> pathCache;
    std::unordered_set<std::pair<int,int>> closed; // nodos ya procesados

    auto cmp = [&](const std::pair<int,int>& a, const std::pair<int,int>& b){
        double fa = gScore.at(a) + heuristic(a, goal);
        double fb = gScore.at(b) + heuristic(b, goal);
        return fa > fb;
    };
    std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, decltype(cmp)> OPEN(cmp);

    std::pair<int,int> dirs[]{{-1,0},{0,1},{1,0},{0,-1},{-1,-1},{-1,1},{1,-1},{1,1}};

    gScore[start] = 0;
    OPEN.push(start);

    int visitedCount = 0;

    while(!OPEN.empty()){
        auto pos = OPEN.top(); OPEN.pop();

        // Si ya fue procesado, se lao va a saltar
        if(closed.count(pos)) continue;
        closed.insert(pos);
        visitedCount++;

        if(pos == goal){
            auto endTime = std::chrono::high_resolution_clock::now();
            std::cout<<"VISITO: "<<visitedCount<<" NODOS" <<std::endl;
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
            std::cout << "FOUND in " << duration.count() << " microseconds\n";
            return reconstruct(pathCache,pos);
        }

        for(auto dir:dirs){
            auto next = pos;
            next.first += dir.first;
            next.second += dir.second;

            if(next.first < 0 || next.first >= map.h || next.second < 0 || next.second >= map.w)
                continue;

            if(map.isObstacle(next.first,next.second) || closed.count(next))
                continue;

            double cost = movementCost(map, pos, next);
            double tentative = gScore[pos] + cost;

            if(!gScore.count(next) || tentative < gScore[next]){
                gScore[next] = tentative;
                pathCache[next] = pos;
                OPEN.push(next);
            }
        }
    }

    std::cout<<"NOT FOUND!!!!\n";
    return {};
}

// ----------WA*------------
std::vector<std::pair<int,int>> Search::WAstar(const Map& map, std::pair<int,int> start, std::pair<int,int> goal, float w){
    std::cout<<"===========================\nRunning WA*...\n";
    auto startTime = std::chrono::high_resolution_clock::now();

    std::unordered_map<std::pair<int,int>, double> gScore;
    std::unordered_map<std::pair<int,int>, std::pair<int,int>> pathCache;
    std::unordered_set<std::pair<int,int>> closed; // nodos ya procesados

    auto cmp = [&](const std::pair<int,int>& a, const std::pair<int,int>& b){
        double fa = gScore.at(a) + w * heuristic(a, goal);
        double fb = gScore.at(b) + w * heuristic(b, goal);
        return fa > fb;
    };
    std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, decltype(cmp)> OPEN(cmp);

    std::pair<int,int> dirs[]{{-1,0},{0,1},{1,0},{0,-1},{-1,-1},{-1,1},{1,-1},{1,1}};

    gScore[start] = 0;
    OPEN.push(start);

    int visitedCount = 0;

    while(!OPEN.empty()){
        auto pos = OPEN.top(); OPEN.pop();

        // Si ya fue procesado, saltarlo
        if(closed.count(pos)) continue;
        closed.insert(pos);
        visitedCount++;

        if(pos == goal){
            auto endTime = std::chrono::high_resolution_clock::now();
            std::cout<<"VISITO: "<<visitedCount<<" NODOS" <<std::endl;
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
            std::cout << "FOUND in " << duration.count() << " microseconds\n";
            return reconstruct(pathCache,pos);
        }

        for(auto dir:dirs){
            auto next = pos;
            next.first += dir.first;
            next.second += dir.second;

            if(next.first < 0 || next.first >= map.h || next.second < 0 || next.second >= map.w)
                continue;

            if(map.isObstacle(next.first,next.second) || closed.count(next))
                continue;

            double cost = movementCost(map, pos, next);
            double tentative = gScore[pos] + cost;

            if(!gScore.count(next) || tentative < gScore[next]){
                gScore[next] = tentative;
                pathCache[next] = pos;
                OPEN.push(next);
            }
        }
    }

    std::cout<<"NOT FOUND!!!!\n";
    return {};
}
// Funcion para calcular el costo total 
double Search::calculatePathCost(const Map& map, const std::vector<std::pair<int,int>>& path) {
    if (path.size() < 2) return 0.0;

    double cost = 0.0;
    for (size_t i = 1; i < path.size(); ++i) {
        cost += movementCost(map, path[i-1], path[i]);
    }
    return cost;
}