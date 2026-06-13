#include <pybind11/pybind11.h>
#include <pybind11/stl.h> // Автоматом конвертирует std::vector и std::pair
#include <string>
#include <stdexcept>

#include "kTree.hpp"
#include "knnIR.hpp"

namespace py = pybind11;


MREP* loadRepresentation_safe(const std::string& basename) {
    return loadRepresentation(const_cast<char*>(basename.c_str()));
}


void saveRepresentation_safe(MREP* rep, const std::string& basename) {
    saveRepresentation(rep, const_cast<char*>(basename.c_str()));
}

MREP* compactCreateKTree_safe(const std::vector<unsigned int>& xedges, 
                               const std::vector<unsigned int>& yedges, 
                               unsigned int numberOfNodes,
                               unsigned long numberOfEdges, 
                               unsigned int maxl) {
    if (xedges.size() < numberOfEdges || yedges.size() < numberOfEdges) {
        throw std::runtime_error("Размер векторов ребер меньше, чем numberOfEdges!");
    }

    return compactCreateKTree(const_cast<unsigned int*>(xedges.data()), 
                              const_cast<unsigned int*>(yedges.data()), 
                              numberOfNodes, numberOfEdges, maxl);
}


PYBIND11_MODULE(_knnIR, m) {
    m.doc() = "Python bindings for kTree and KNN search";

    py::class_<Point>(m, "Point")
        .def(py::init<int, int>())
        ;

    py::class_<MREP>(m, "MREP")
        .def("destroy", [](MREP &self) {
            destroyRepresentation(&self);
        }, "Освободить память, выделенную под MREP в C++")
        .def_readonly("number_of_nodes", &MREP::numberOfNodes)
        .def_readonly("number_of_edges", &MREP::numberOfEdges)
        .def_readonly("max_level", &MREP::maxLevel);

    m.def("load_representation", &loadRepresentation_safe, 
          py::arg("basename"),
          py::return_value_policy::reference,
          "Загрузить MREP из файла");

    m.def("save_representation", &saveRepresentation_safe, 
          py::arg("rep"), py::arg("basename"),
          "Сохранить MREP в файл");

    m.def("compact_create_k_tree", &compactCreateKTree_safe,
          py::arg("xedges"), py::arg("yedges"), 
          py::arg("number_of_nodes"), py::arg("number_of_edges"), 
          py::arg("maxl"),
          py::return_value_policy::reference,
          "Создать MREP из списков ребер");

    py::class_<knnIR>(m, "KnnIR")
        .def(py::init<>())
        .def("knn", &knnIR::knn, 
             py::arg("rep"), 
             py::arg("q"), 
             py::arg("k"), 
             py::arg("step"), 
             py::arg("type_distance"), 
             py::arg("type_knn"), 
             py::arg("i"),
             "Запустить алгоритм KNN поиска")
        .def_property("memory_used", &knnIR::getMemoryUsed, &knnIR::setMemoryUsed);
}

