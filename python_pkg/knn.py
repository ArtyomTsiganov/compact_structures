import math
import logging
from enum import IntEnum
from typing import List, Tuple, Optional

import _knnIR

logger = logging.getLogger("knn_ir")

K_CONSTANT = 2


class DistanceType(IntEnum):
    """Типы метрик расстояния, поддерживаемые C++ модулем."""
    EUCLIDEAN = 1
    MANHATTAN = 2 


class KnnAlgorithmType(IntEnum):
    """Режимы работы алгоритма KNN."""
    STANDARD = 1


class KnnIRError(Exception):
    """Базовое исключение для всей библиотеки knn_ir."""
    pass


class KTreeDisposedError(KnnIRError):
    """Вызывается при попытке обратиться к уже уничтоженному дереву."""
    pass


class KTreeNotInitializedError(KnnIRError):
    """Вызывается, если операция требует наличия дерева, но оно не загружено."""
    pass


class KTree:
    """Обертка над нативным C++ представлением K-мерного дерева.
    
    Поддерживает контекстный менеджер для безопасного управления памятью.
    """
    def __init__(self, rep):
        self._rep = rep
        self._disposed = False

    @property
    def native(self):
        """Возвращает указатель на C++ объект, если он не был уничтожен."""
        if self._disposed:
            raise KTreeDisposedError("Объект KTree уже уничтожен и освободил память.")
        return self._rep

    @property
    def number_of_nodes(self) -> int:
        return self.native.number_of_nodes

    @property
    def number_of_edges(self) -> int:
        return self.native.number_of_edges

    @property
    def max_level(self) -> int:
        return self.native.max_level

    def dispose(self) -> None:
        """Принудительно освобождает память C++ объекта."""
        if not self._disposed:
            try:
                self._rep.destroy()
            except Exception as e:
                logger.error("Не удалось корректно уничтожить C++ объект KTree: %s", e)
            finally:
                self._disposed = True

    def __enter__(self) -> "KTree":
        return self

    def __exit__(self, exc_type, exc, tb) -> None:
        self.dispose()

    def __del__(self) -> None:
        self.dispose()

    @classmethod
    def load(cls, path: str) -> "KTree":
        """Загружает сохраненное дерево из файла."""
        rep = _knnIR.load_representation(path)
        return cls(rep)

    @classmethod
    def create(cls, points: List[Tuple[int, int]]) -> "KTree":
        """Строит KTree из списка координат (x, y)."""
        unique_points = list(set(points))
        if not unique_points:
            raise ValueError("Список точек для построения KTree не может быть пустым.")

        matrix_size = 0
        shifted_points = []
        
        for y, x in unique_points:
            matrix_size = max(matrix_size, x, y)
            shifted_points.append((x + 1, y + 1))

        matrix_size += 1

        if matrix_size > 1:
            matrix_size = 1 << (matrix_size - 1).bit_length()
        else:
            matrix_size = 2

        shifted_points.sort(key=lambda p: (p[1], p[0]))

        list_number = []
        point_index = 0

        for i in range(1, matrix_size + 1):
            list_number.append(-i)
            while (
                point_index < len(shifted_points)
                and shifted_points[point_index][1] == i
            ):
                list_number.append(shifted_points[point_index][0])
                point_index += 1

        log_matrix = math.log(matrix_size) / math.log(K_CONSTANT)
        max_level = math.floor(log_matrix)

        if max_level == log_matrix:
            max_level -= 1

        nodes_read = 0
        xedges = []
        yedges = []

        for value in list_number:
            if value < 0:
                nodes_read += 1
            else:
                value -= 1
                xedges.append(nodes_read - 1)
                yedges.append(value)

        rep = _knnIR.compact_create_k_tree(
            xedges,
            yedges,
            matrix_size,
            len(shifted_points),
            max_level
        )
        return cls(rep)

    def save(self, path: str) -> None:
        """Сохраняет текущую структуру дерева в файл."""
        _knnIR.save_representation(self.native, path)


class KnnIR:
    """Основной пользовательский интерфейс для работы с алгоритмом KNN."""
    def __init__(self) -> None:
        self._knn = _knnIR.KnnIR()
        self._ktree: Optional[KTree] = None

    def load_ktree(self, path: str) -> None:
        """Загрузить дерево из файла."""
        self._ktree = KTree.load(path)

    def save_ktree(self, path: str) -> None:
        """Сохранить текущее дерево в файл."""
        if self._ktree is None:
            raise KTreeNotInitializedError("Дерево не инициализировано. Нечего сохранять.")
        self._ktree.save(path)

    def create_ktree(self, points: List[Tuple[int, int]]) -> None:
        """Построить дерево из переданных точек."""
        self._ktree = KTree.create(points)

    def knn(
        self, 
        x: int, 
        y: int, 
        k: int, 
        step: float = 1.7,
        distance_type: DistanceType = DistanceType.EUCLIDEAN
    ) -> List[Tuple[int, int]]:
        """Поиск k ближайших соседей для целевой точки (x, y)."""
        if self._ktree is None:
            raise KTreeNotInitializedError(
                "Дерево поиска не найдено. Сначала вызовите `create_ktree` или `load_ktree`."
            )
        
        if step <= 1:
            raise ValueError(f"step должен быть больше единицы")

        return self._knn.knn(
            rep=self._ktree.native,
            q=_knnIR.Point(x, y),
            k=k,
            step=1.2,
            type_distance=int(distance_type),
            type_knn=int(KnnAlgorithmType.STANDARD),
            i=1
        )