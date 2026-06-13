#ifndef knnIR_HPP
#define knnIR_HPP

#include <utility>
#include <queue>
#include <cmath>
#include <vector>
#include <algorithm>
#include "Point.hpp"
#include "kTree.hpp"
#include "Count.hpp"
#include "basic.hpp"


using namespace std;

class knnIR {
public:

    knnIR() : memoryUsed(0) {}

    ~knnIR() {}

    vector<pair<int, int>>
    knn(MREP *rep, Point q, int k, double step, int typeDistance, int typeKNN, int i);

    unsigned long getMemoryUsed() { return memoryUsed; }
    void setMemoryUsed(unsigned long mem) { memoryUsed = mem; }

private:
    unsigned long memoryUsed;
};

#endif