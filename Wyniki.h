#pragma once
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

struct RunRecord{
    int deaths = 0;
    int level = 1;
};

inline std::vector<RunRecord> loadAndSortScores(const std::string& path){
    std::vector<RunRecord> scores;
    std::ifstream in(path);
    RunRecord rec;
    while(in >> rec.deaths){
        scores.push_back(rec);
    }

    std::sort(scores.begin(), scores.end(), [](const RunRecord& a, const RunRecord& b){
        if(a.deaths != b.deaths){
            return a.deaths < b.deaths; // mniej zgonów = lepiej
        }
        return a.level > b.level;
    });
    return scores;
}

inline void saveScore(const std::string& path, int totalDeaths){
    std::ofstream out(path, std::ios::app);
    if(out){
        out << totalDeaths << "\n";
    }
}