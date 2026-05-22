#include <nanobind/nanobind.h>
#include <nanobind/stl/map.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/vector.h>
#include "../karambola.h"

namespace nb = nanobind;
using namespace nb::literals;

NB_MODULE(karambola, m)
{
    m.doc() = "Python bindings for karambola Minkowski Tensor analysis";

    // Bind the Vector class (simplified for Python)
    nb::class_<Vector>(m, "Vector")
        .def(nb::init<double, double, double>())
        .def("__repr__", [](const Vector& v)
             { return "[" + std::to_string(v[0]) + ", " + std::to_string(v[1]) + ", " + std::to_string(v[2]) + "]"; })
        .def("__getitem__",
             [](const Vector& v, size_t i)
             {
                 if (i >= 3)
                     throw nb::index_error();
                 return v[i];
             });

    // Bind the Triangulation class
    nb::class_<Triangulation>(m, "Triangulation")
        .def(nb::init<>())
        .def("append_vertex", &Triangulation::append_vertex)
        .def("append_triangle", &Triangulation::append_triangle)
        .def("create_vertex_polygon_lookup_table", &Triangulation::create_vertex_polygon_lookup_table)
        .def("create_polygon_polygon_lookup_table", &Triangulation::create_polygon_polygon_lookup_table)
        .def("n_triangles", &Triangulation::n_triangles)
        .def("n_vertices", &Triangulation::n_vertices);

    // Bind the result types (simplified)
    nb::class_<MinkValResultType<double>>(m, "ScalarResult")
        .def_prop_ro("value", [](const MinkValResultType<double>& r) { return r.result_; });

    nb::class_<MinkValResultType<Vector>>(m, "VectorResult")
        .def_prop_ro("value", [](const MinkValResultType<Vector>& r) { return r.result_; });

    // Global calculation functions
    m.def("calculate_w000", &calculate_w000, "surface"_a);
    m.def("calculate_w100", &calculate_w100, "surface"_a);
    m.def("calculate_w200", &calculate_w200, "surface"_a);
    m.def("calculate_w300", &calculate_w300, "surface"_a);
    m.def("calculate_w010", &calculate_w010, "surface"_a);
}
