#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "../../algorithms/TemporalCommunityMetrics.h"

namespace tglib_python_binding {

    using namespace tglib;

    void bind_TemporalCommunityMetrics(pybind11::module_ &m) {

        m.def("separability",
            &separability<TemporalEdge>,
            pybind11::arg("tg"),
            pybind11::arg("community"),
            pybind11::arg("time_interval"),
            pybind11::arg("mirrored_edges") = false,
            "Compute temporal community separability");

        m.def("average_separability",
            &average_separability<TemporalEdge>,
            pybind11::arg("tg"),
            pybind11::arg("communities"),
            pybind11::arg("time_interval"),
            pybind11::arg("mirrored_edges") = false,
            "Compute average temporal community separability");

        m.def("density",
            &density<TemporalEdge>,
            pybind11::arg("tg"),
            pybind11::arg("community"),
            pybind11::arg("time_interval"),
            pybind11::arg("mirrored_edges") = false,
            "Compute temporal community density");

        m.def("average_density",
            &average_density<TemporalEdge>,
            pybind11::arg("tg"),
            pybind11::arg("communities"),
            pybind11::arg("time_interval"),
            pybind11::arg("mirrored_edges") = false,
            "Compute average temporal community density");

        m.def("community_clustering_coefficient",
            &community_clustering_coefficient<TemporalEdge>,
            pybind11::arg("tg"),
            pybind11::arg("community"),
            pybind11::arg("time_interval"),
            pybind11::arg("mirrored_edges") = false,
            "Compute temporal community clustering coefficient");

        m.def("average_clustering_coefficient",
            &average_clustering_coefficient<TemporalEdge>,
            pybind11::arg("tg"),
            pybind11::arg("communities"),
            pybind11::arg("time_interval"),
            pybind11::arg("mirrored_edges") = false,
            "Compute average temporal community clustering coefficient");
    }

}