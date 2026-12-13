#pragma once

#include <vector>
#include "KnapSackItems.hpp"
#include <algorithm>

struct HighestValComp{
    bool operator()(const KnapSackItems& a, const KnapSackItems& b){
        if(a.val > b.val){
            return true;
        }
        return false;
    }
};

struct LowestSize{
    bool operator()(const KnapSackItems& a, const KnapSackItems& b){
        if(a.size < b.size){
            return true;
        }
        return false;
    }
};

struct HighestValToSize{
    bool operator()(const KnapSackItems& a, const KnapSackItems& b){
        if((a.val * 1.0)/(a.size) > (b.val * 1.0)/(b.size)){ //promote to double division
            return true;
        }
        return false;
    }
};


int greedyKnapsackSln(std::vector<KnapSackItems>& items, int knapSackSize);

int greedyByLowestKnapsack(std::vector<KnapSackItems>& items, int knapSackSize);

int greedyByHighestValToWeight(std::vector<KnapSackItems>& items, int knapSackSize);

inline void sortByHighestVal(std::vector<KnapSackItems>& items){
    std::sort(items.begin(), items.end(), HighestValComp());
}

inline void sortByLowestSize(std::vector<KnapSackItems>& items){
    std::sort(items.begin(), items.end(), LowestSize());
}

inline void sortByHighestValToSize(std::vector<KnapSackItems>& items){
    std::sort(items.begin(), items.end(), HighestValToSize());
}