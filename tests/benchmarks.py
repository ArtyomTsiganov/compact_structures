import pytest
import random
from itertools import batched
import knn
import os

@pytest.fixture(scope="module", params=[1, 10, 100000, 1000000, 10000000, 50000000] )# ])
def points_count(request):
    return request.param

@pytest.fixture(scope="module", params=[10, 1000, 10000, 50000, 65000]) #])
def max_size(request):
    return request.param

@pytest.fixture(scope="module")
def knn_solverIR(points_count, max_size):
    knn_o = knn.KnnIR()
    filename = f"tests/data/data_{points_count}_{max_size}"
    
    if not os.path.exists(f"{filename}.kt"):
        with open(f"{filename}.txt") as f:
            points = list(batched(map(int, f.read().split()), 2))
            
        knn_o.create_ktree(points)
        knn_o.save_ktree(filename)

    knn_o.load_ktree(filename)
    return knn_o

@pytest.mark.parametrize("k", [1, 5, 10, 50, 100, 1000])
def test_knn_performance(benchmark, knn_solverIR, max_size, k):

    def setup_random_query():
        x = random.randrange(1, max_size)
        y = random.randrange(1, max_size)
        return (x, y, k), {}

    results = benchmark.pedantic(
        knn_solverIR.knn,         
        setup=setup_random_query,  
        rounds=1000,               
        iterations=1               
    )
    
    assert len(results) != 0