#!/bin/bash
echo "=== Создание папки сборки ==="
mkdir -p build && cd build
echo "=== Подготовка сборки ==="
cmake -DCMAKE_BUILD_TYPE=Debug ..
echo "=== Сборка проекта ==="
cmake --build .

cd ..

echo "=== Активация виртуального окружения ==="
source .venv/bin/activate
echo "=== Запуск тестов ==="
pytest -v tests/main.py
pytest tests/benchmarks.py --benchmark-compare --benchmark-sort=name --benchmark-columns="min,max,mean,median"
