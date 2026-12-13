#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <random>
#include <string>
#include <cassert>

#include "Greedy.hpp"
#include "DynamicPrograming.hpp"
#include "KnapSackItems.hpp"

using namespace std;

// Forward declarations if not already in Greedy.hpp
int greedyByLowestKnapsack(vector<KnapSackItems>& items, int knapSackSize);
int greedyByHighestValToWeight(vector<KnapSackItems>& items, int knapSackSize);

struct TestCase {
    string name;
    vector<KnapSackItems> items;
    int capacity;
};

KnapSackItems makeItem(int val, int size){
    KnapSackItems item;
    item.val = val;
    item.size = size;
    return item;
}

void runTest(const TestCase& test){
    // Separate copies because greedy sorts in place
    auto items1 = test.items;
    auto items2 = test.items;
    auto items3 = test.items;
    auto items4 = test.items;

    int highestVal = greedyKnapsackSln(items1, test.capacity);
    int lowestSize = greedyByLowestKnapsack(items2, test.capacity);
    int highestRatio = greedyByHighestValToWeight(items3, test.capacity);
    int dp = maximumKnapsack(items4, test.capacity);

    cout << "\n========================================\n";
    cout << test.name << "\n";
    cout << "Capacity: " << test.capacity << "\n\n";

    cout << "Items (Value, Size):\n";

    for(const auto& item : test.items){
        cout << "(" << item.val << ", " << item.size << ") ";
    }

    cout << "\n\n";

    cout << left << setw(25) << "Highest Value"
         << setw(8) << highestVal
         << (highestVal == dp ? "OPTIMAL" : "SUBOPTIMAL") << "\n";

    cout << left << setw(25) << "Lowest Size"
         << setw(8) << lowestSize
         << (lowestSize == dp ? "OPTIMAL" : "SUBOPTIMAL") << "\n";

    cout << left << setw(25) << "Highest Value/Size"
         << setw(8) << highestRatio
         << (highestRatio == dp ? "OPTIMAL" : "SUBOPTIMAL") << "\n";

    cout << left << setw(25) << "Dynamic Programming"
         << setw(8) << dp << "\n";

    int bestGreedy = max({highestVal, lowestSize, highestRatio});

    cout << "\nBest Greedy: " << bestGreedy << "\n";
    cout << "DP Advantage: " << dp - bestGreedy << "\n";

    assert(dp >= bestGreedy);
}

void randomizedTests(int numTests){
    mt19937 gen(42);

    uniform_int_distribution<int> itemDist(5, 30);
    uniform_int_distribution<int> valDist(1, 100);
    uniform_int_distribution<int> sizeDist(1, 30);
    uniform_int_distribution<int> capDist(10, 100);

    int optimalCount[3] = {};
    double totalAccuracy[3] = {};
    double worstAccuracy[3] = {100, 100, 100};

    int bestGreedyOptimal = 0;
    int dpStrictlyBetter = 0;

    for(int t = 0; t < numTests; t++){
        vector<KnapSackItems> items;

        int n = itemDist(gen);
        int capacity = capDist(gen);

        for(int i = 0; i < n; i++){
            items.push_back(makeItem(valDist(gen), sizeDist(gen)));
        }

        auto items1 = items;
        auto items2 = items;
        auto items3 = items;
        auto items4 = items;

        int results[3] = {
            greedyKnapsackSln(items1, capacity),
            greedyByLowestKnapsack(items2, capacity),
            greedyByHighestValToWeight(items3, capacity)
        };

        int dp = maximumKnapsack(items4, capacity);

        for(int i = 0; i < 3; i++){
            assert(results[i] <= dp);

            if(results[i] == dp){
                optimalCount[i]++;
            }

            double accuracy = dp == 0
                ? 100.0
                : 100.0 * results[i] / dp;

            totalAccuracy[i] += accuracy;
            worstAccuracy[i] = min(worstAccuracy[i], accuracy);
        }

        int bestGreedy = max({results[0], results[1], results[2]});

        if(bestGreedy == dp){
            bestGreedyOptimal++;
        } else {
            dpStrictlyBetter++;
        }
    }

    string names[3] = {
        "Highest Value",
        "Lowest Size",
        "Highest Value/Size"
    };

    cout << "\n========================================\n";
    cout << "RANDOMIZED TEST RESULTS\n";
    cout << "Total Tests: " << numTests << "\n";
    cout << "========================================\n\n";

    cout << fixed << setprecision(2);

    cout << left
         << setw(25) << "Algorithm"
         << setw(15) << "Optimal %"
         << setw(15) << "Avg Value %"
         << setw(15) << "Worst Value %" << "\n";

    for(int i = 0; i < 3; i++){
        cout << left
             << setw(25) << names[i]
             << setw(15) << 100.0 * optimalCount[i] / numTests
             << setw(15) << totalAccuracy[i] / numTests
             << setw(15) << worstAccuracy[i] << "\n";
    }

    cout << left
         << setw(25) << "Dynamic Programming"
         << setw(15) << 100.0
         << setw(15) << 100.0
         << setw(15) << 100.0 << "\n";

    cout << "\nBest of all greedy approaches optimal: "
         << 100.0 * bestGreedyOptimal / numTests << "%\n";

    cout << "DP strictly better than all greedy approaches: "
         << 100.0 * dpStrictlyBetter / numTests << "%\n";
}

int main(){
    vector<TestCase> tests = {
        {
            "Test 1: All algorithms optimal",
            {
                makeItem(10, 2),
                makeItem(20, 3),
                makeItem(30, 5)
            },
            10
        },
        {
            "Test 2: Highest value wins",
            {
                makeItem(100, 10),
                makeItem(15, 2),
                makeItem(20, 3)
            },
            10
        },
        {
            "Test 3: Lowest size wins",
            {
                makeItem(100, 10),
                makeItem(60, 4),
                makeItem(55, 3),
                makeItem(50, 3)
            },
            10
        },
        {
            "Test 4: Highest ratio wins",
            {
                makeItem(100, 10),
                makeItem(70, 5),
                makeItem(60, 5),
                makeItem(5, 1)
            },
            10
        },
        {
            "Test 5: Classic ratio counterexample",
            {
                makeItem(60, 10),
                makeItem(100, 20),
                makeItem(120, 30)
            },
            50
        },
        {
            "Test 6: ALL greedy strategies fail",
            {
                makeItem(100, 9),
                makeItem(60, 5),
                makeItem(59, 5),
                makeItem(40, 2)
            },
            10
        },
        {
            "Test 7: Highest ratio trap",
            {
                makeItem(51, 5),
                makeItem(100, 10)
            },
            10
        },
        {
            "Test 8: Lowest size trap",
            {
                makeItem(1, 1),
                makeItem(1, 2),
                makeItem(100, 10)
            },
            10
        },
        {
            "Test 9: No items fit",
            {
                makeItem(100, 20),
                makeItem(200, 30),
                makeItem(300, 40)
            },
            10
        },
        {
            "Test 10: Zero capacity",
            {
                makeItem(100, 5),
                makeItem(200, 10)
            },
            0
        },
        {
            "Test 11: Empty item vector",
            {},
            10
        },
        {
            "Test 12: Identical items",
            {
                makeItem(10, 3),
                makeItem(10, 3),
                makeItem(10, 3),
                makeItem(10, 3)
            },
            9
        }
    };

    for(const auto& test : tests){
        runTest(test);
    }

    randomizedTests(10000);

    return 0;
}