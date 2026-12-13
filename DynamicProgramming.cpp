#include "DynamicPrograming.hpp"
#include <vector>
#include <climits>
#include <unordered_set>

using namespace std;

int maximumHelper(vector<KnapSackItems>& items, vector<vector<int>>& memo, uint32_t item, int size){
    if(size < 0){
        return INT_MIN;//we hit the blocker
    }
    if(size == 0){
        return 0;//reached the sln
    }
    if(item >= items.size()){
        return 0; //taken all the items
    }
    if(memo[item][size] != INT_MAX){
        return memo[item][size];
    }
    memo[item][size] = max(maximumHelper(items, memo, item + 1, size), items[item].val + maximumHelper(items, memo, item + 1, size - items[item].size));
    return memo[item][size];
}

int maximumKnapsack(vector<KnapSackItems>& items, int knapSackSize){
    vector<vector<int>> memo(items.size(), vector<int>(knapSackSize + 1, INT_MAX));
    return maximumHelper(items, memo, 0, knapSackSize);
}