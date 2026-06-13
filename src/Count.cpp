#include "Count.hpp"

int Count::rangeCount(MREP *rep, int x1, int x2, int y1, int y2) {
    return (int) compactRangeQuery(rep, y1, y2, x1, x2)[0][0];
}


struct NodeData {
    int minX;
    int minY;
    int size;
    int id;

    NodeData(int mx, int my, int s, int i) 
        : minX(mx), minY(my), size(s), id(i) {}
};


int Count::compactCount(MREP *rep, int is_optimized, int x1, int x2, int y1, int y2) {
    queue<NodeData> q;
    q.push({0, 0, rep->numberOfNodes, -1});

    int totalPoints = 0;
    const int K2 = K * K; 

    while (!q.empty()) { 
        NodeData n = q.front();
        q.pop();
        
        int firstChild = 0;
        if (n.id != -1) {
            firstChild = rank1(rep->btl, n.id) * K2;
        }
        
        for (uint i = 0; i < K2; i++) {
            if (isBitSet(rep->btl, firstChild + i)) {
                int nChild = n.size / K;
                int minX = n.minX + nChild * (i % K);

                int minY = n.minY + nChild * (i / K); 
                int iChild = firstChild + i;

                bool isMinInside = x1 <= minX && y1 <= minY && minX <= x2 && minY <= y2;
                bool isMaxInside = x1 <= minX + nChild - 1 && y1 <= minY + nChild - 1
                              && minX + nChild - 1 <= x2 && minY + nChild - 1 <= y2;

                if (isMinInside && isMaxInside) {
                    bool isALeaf = iChild >= rep->bt_len;

                    if (!isALeaf) {
                        if (is_optimized)
                            totalPoints += countMatrixOptimized(rep, iChild);
                        else
                            totalPoints += countMatrix(rep, iChild);
                    } else {
                        totalPoints++;
                    }
                } else {
                    bool intersectRN = !(x2 < minX || minX + nChild - 1 < x1) &&
                                       !(y2 < minY || minY + nChild - 1 < y1);
                    if (intersectRN) {
                        q.push({minX, minY, nChild, iChild});
                    }
                }
            }
        }
    }

    return totalPoints;
}

int Count::countMatrix(MREP *rep, int i) {
        bool isALeafstart, isALeafend;
        int start, end;
        if (i == -1) {
            isALeafstart = false;
            isALeafend = false;
            start = 0;
            end = K * K - 1;
            if (isBitSet(rep->btl, 0) == 0) {
                start = select1(rep->btl, rank1(rep->btl, 0) + 1);
            }
            if (isBitSet(rep->btl, end) == 0) {
                end = select1(rep->btl, rank1(rep->btl, end));
            }
        } else {
            isALeafstart = i >= rep->bt_len;
            isALeafend = i >= rep->bt_len;
            start = i;
            end = i;
        }

        while (!isALeafstart && !isALeafend) {
            start = rank1(rep->btl, start) * K * K;
            if (isBitSet(rep->btl, start) == 0) {
                start = select1(rep->btl, rank1(rep->btl, start) + 1);
            }

            end = rank1(rep->btl, end) * K * K + K * K - 1;
            if (isBitSet(rep->btl, end) == 0) {
                end = select1(rep->btl, rank1(rep->btl, end));
            }

            isALeafstart = start >= rep->bt_len;
            isALeafend = end >= rep->bt_len;
        }
        start--;
        int total = rank1(rep->btl, end) - rank1(rep->btl, start);
        return total;
}
int Count::countMatrixOptimized(MREP *rep, int i) {
    int cantPuntosCuadrantes = devuelveCantidadPuntosCuadrante(i);
    if (cantPuntosCuadrantes!=-1) {
        return cantPuntosCuadrantes;
    } else {
        bool isALeafstart, isALeafend;
        int start, end;
        if (i == -1) {
            isALeafstart = false;
            isALeafend = false;
            start = 0;
            end = K * K - 1;
            if (isBitSet(rep->btl, 0) == 0) {
                start = select1(rep->btl, rank1(rep->btl, 0) + 1);
            }
            if (isBitSet(rep->btl, end) == 0) {
                end = select1(rep->btl, rank1(rep->btl, end));
            }
        } else {
            isALeafstart = i >= rep->bt_len;
            isALeafend = i >= rep->bt_len;
            start = i;
            end = i;
        }

        while (!isALeafstart && !isALeafend) {
            start = rank1(rep->btl, start) * K * K;
            if (isBitSet(rep->btl, start) == 0) {
                start = select1(rep->btl, rank1(rep->btl, start) + 1);
            }

            end = rank1(rep->btl, end) * K * K + K * K - 1;
            if (isBitSet(rep->btl, end) == 0) {
                end = select1(rep->btl, rank1(rep->btl, end));
            }

            isALeafstart = start >= rep->bt_len;
            isALeafend = end >= rep->bt_len;
        }

        start--;
        int total = rank1(rep->btl, end) - rank1(rep->btl, start);

        guardaCuadranteNuevo(i, total);
        return total;
    }

}

/*
 * Metodos para trabajar con la 'CACHE'
 *
 * */
bool Count::estaElCuadrante(int i) {
    // Utiliza el método find() para buscar la posición i en el hashmap
    // Si find() devuelve el iterador end(), significa que la posición i no está en el hashmap
    return (hashMap.find(i) != hashMap.end());
}
int Count::devuelveCantidadPuntosCuadrante(int i) {
// Verifica si la posición i está en el hashmap
    auto it = hashMap.find(i);
    if (it != hashMap.end()) {
        return it->second; 
    }
    return -1;
}
void Count::guardaCuadranteNuevo(int i, int val) {
   // cout <<"guarda nuevo:  "<< i << " total: "<<val<<endl ;
    hashMap[i] = val;
   // cout << "hasmap size: "<< hashMap.size()<<endl;
}