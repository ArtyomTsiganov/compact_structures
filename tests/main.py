import pytest
import knn
from itertools import batched

@pytest.fixture(scope="module")
def knn_solverIR():
    knn_o = knn.KnnIR()
    with open("tests/data.txt") as f:
        points = batched(map(int, f.read().split()), 2)
    knn_o.create_ktree(points)
    return knn_o

@pytest.mark.parametrize("x, y, expected_result", [
    (14, 82, [(22, 76), (8, 89), (9, 75), (20, 85), (14, 82)]),  
    (45, 12, [(38, 13), (50, 8), (51, 10), (40, 15), (42, 17)]),  
    (93, 67, [(80, 52), (77, 62), (90, 56), (95, 78), (91, 68)]),  
    (5,  55, [(18, 54), (12, 66), (16, 53), (10, 64), (13, 49)]),  
    (71, 39, [(62, 38), (63, 41), (67, 33), (65, 40), (74, 39)]),  
    (28, 94, [(23, 91), (25, 98), (30, 97), (25, 94), (28, 96)]),  
    (88,  3, [(72, 9), (94, 18), (77, 11), (76, 7), (86, 3)]),   
])
def test_knn_hardcoded_points(knn_solverIR, x, y, expected_result):

    results = knn_solverIR.knn(x, y, 5)
    assert results == expected_result

# ------

from math import hypot

def naive_knn(points, x, y, k):
    return sorted(
        points,
        key=lambda p: hypot(p[0] - x, p[1] - y)
    )[:k]


TEST_POINTS = [
    (22, 76),
    (8, 89),
    (9, 75),
    (20, 85),
    (14, 82),
    (38, 13),
    (50, 8),
    (51, 10),
    (40, 15),
    (42, 17),
    (80, 52),
    (77, 62),
    (90, 56),
    (95, 78),
    (91, 68),
]

@pytest.fixture
def knn_solver():
    solver = knn.KnnIR()
    solver.create_ktree(TEST_POINTS)
    return solver


@pytest.mark.parametrize(
    "x,y,k",[
        (0, 0, 1),
        (5, 5, 3),
        (10, 10, 5),
        (7, 3, 4),
        (15, 15, 2),
    ]
)
def test_knn_against_naive(knn_solver, x, y, k):
    expected = naive_knn(TEST_POINTS, x, y, k)
    actual = knn_solver.knn(x, y, k)

    assert set(actual) == set(expected)
