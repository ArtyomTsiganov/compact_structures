#include "knnIR.hpp"

using namespace std;

int pointCount(MREP *rep, int y1, int y2, int x1, int x2, int typeKNN, int quantity, int JUMP_FACTOR,
                 Count *countFunction, int kNeighbor)
{
    int cantReturn = 0;

    if (quantity <= JUMP_FACTOR)
    {
        uint **rangeResult = compactRangeQuery(rep, x1, x2, y1, y2); // standard range query.
        cantReturn = rangeResult[0][0];
    }
    else
    {
        cantReturn = countFunction->compactCount(rep, typeKNN, x1, x2, y1, y2);                             
    }
    return cantReturn;
}

vector<pair<int, int>> knnIR::knn(MREP *rep, Point q, int k, double step, int typeDistance, int typeKNN, int inc)
{

    std::vector<pair<int, int>> points;
    Count countFunction;
    int startRadius = 0;
    double min_m = 0;

    k = min(k, (int)rep->numberOfEdges);
    
    int returnedPointsCount = 0;

    int JUMP = 150; 
    double r = 0;
    double matrixSize = static_cast<double>(rep->numberOfNodes) - 1;
    double density = static_cast<double>(rep->numberOfEdges) / (static_cast<double>(matrixSize) * static_cast<double>(matrixSize));

    min_m = std::ceil((-1 + std::sqrt(1 + 4 * k / 4)) / 2);
    min_m = min_m * inc;

    r = static_cast<double>(min_m);

    double rad = std::ceil(r);
    
    uint x1 = std::max(0.0, q.x - rad);
    uint x2 = std::min(q.x + rad, matrixSize);
    uint y1 = std::max(0.0, q.y - rad);
    uint y2 = std::min(q.y + rad, matrixSize);


    if (k > 1500)
    {
        returnedPointsCount = countFunction.compactCount(rep, 0, x1, x2, y1, y2);
    }
    else
    {
        returnedPointsCount = pointCount(rep, y1, y2, x1, x2, typeKNN, returnedPointsCount, JUMP, &countFunction, k);
    }

    
    while (returnedPointsCount < k)
    { 
        r = r * step;
        rad = std::ceil(r);

        x1 = std::max(0.0, q.x - rad);
        x2 = std::min(q.x + rad, matrixSize);
        y1 = std::max(0.0, q.y - rad);
        y2 = std::min(q.y + rad, matrixSize);

        returnedPointsCount = pointCount(rep, y1, y2, x1, x2, typeKNN, returnedPointsCount, JUMP, &countFunction, k);

        if (x1 == 0 && x2 == static_cast<uint>(matrixSize) && 
            y1 == 0 && y2 == static_cast<uint>(matrixSize))
                break;
    }
    
    if (returnedPointsCount < k) 
    {
        k = returnedPointsCount; 
    }

    double a = std::sqrt(2);

    r = (typeDistance == 1) ? std::ceil(r * a) : rad; // adjust based on distance type, euclidean or manhattan

    uint p1 = std::max(0.0, q.x - r);
    uint p2 = std::min(q.x + r, matrixSize);
    uint q1 = std::max(0.0, q.y - r);
    uint q2 = std::min(q.y + r, matrixSize);

    compactRangeQuery2(rep, p1, p2, q1, q2, k, q.x, q.y, points, typeDistance); 

    return points;
}