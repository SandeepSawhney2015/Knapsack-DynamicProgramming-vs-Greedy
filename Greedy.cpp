#include <vector>
#include "Greedy.hpp"
#include <cstdint>

using namespace std;

int executeGreedy(vector<KnapSackItems>& items, int knapSackSize){
    int val = 0;
    uint32_t i = 0;
    while(knapSackSize > 0){
        if(i >= items.size()){
            return val;
        }
        if(knapSackSize - items[i].size >= 0){
            val += items[i].val;
            knapSackSize -= items[i].size;
        }
        i++;
    }
    return val;
}

int greedyKnapsackSln(vector<KnapSackItems>& items, int knapSackSize){
    sortByHighestVal(items);
    return executeGreedy(items, knapSackSize);
}

int greedyByLowestKnapsack(vector<KnapSackItems>& items, int knapSackSize){
    sortByLowestSize(items);
    return executeGreedy(items, knapSackSize);
}

int greedyByHighestValToWeight(vector<KnapSackItems>& items, int knapSackSize){
    sortByHighestValToSize(items);
    return executeGreedy(items, knapSackSize);
}