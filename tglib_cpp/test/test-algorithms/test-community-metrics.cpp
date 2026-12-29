#include <catch2/catch_test_macros.hpp>
#include "../../src/algorithms/TemporalCommunityMetrics.h"
#include <cmath>

using namespace tglib;

TEST_CASE("Community separability") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1},
        {0, 1, 2, 1},
        {0, 2, 3, 1},
        {1, 2, 4, 1},
        {1, 3, 5, 1},
        {4, 2, 6, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(5, edges, {1, 7});

    std::unordered_set<NodeId> community = {0, 1, 2};

    REQUIRE(separability(tg, community, {1, 7}) == 2.0);
}

TEST_CASE("Community density") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1},
        {0, 1, 2, 1},
        {0, 2, 3, 1},
        {1, 2, 4, 1},
        {1, 3, 5, 1},
        {4, 2, 6, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(5, edges, {1, 7});

    std::unordered_set<NodeId> c1 = {0, 1, 2};
    std::unordered_set<NodeId> c2 = {1, 2};

    REQUIRE(density(tg, c1, {1, 7}) == 8.0 / 3.0);
    REQUIRE(density(tg, c2, {1, 7}) == 1.0);

    REQUIRE(average_density(tg, {c1, c2}, {1, 7})
            == (8.0 / 3.0 + 1.0) / 2.0);
}

TEST_CASE("Community clustering coefficient") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1},
        {0, 1, 2, 1},
        {0, 2, 3, 1},
        {1, 2, 4, 1},
        {1, 3, 5, 1},
        {4, 2, 6, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(5, edges, {1, 7});

    std::unordered_set<NodeId> c1 = {0, 1, 2};
    std::unordered_set<NodeId> c2 = {1, 2};

    double expected = 1.0 / 3.0 + 1.0 / 3.0 + 2.0 / 2.0;

    REQUIRE(community_clustering_coefficient(tg, c1, {1, 7})
            == expected);

    REQUIRE(community_clustering_coefficient(tg, c2, {1, 7})
            == 0.0);

    REQUIRE(average_clustering_coefficient(tg, {c1, c2}, {1, 7})
            == expected / 2.0);
}

TEST_CASE("Community metrics with restricted time interval") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1},
        {0, 1, 2, 1},
        {0, 2, 3, 1},
        {1, 2, 4, 1},
        {1, 3, 5, 1},
        {4, 2, 6, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(5, edges, {1, 7});

    std::unordered_set<NodeId> c = {0, 1, 2};

    REQUIRE(separability(tg, c, {3, 5}) == 2.0);
    REQUIRE(density(tg, c, {3, 5}) == 4.0 / 3.0);
    REQUIRE(community_clustering_coefficient(tg, c, {3, 5}) == 0.0);
}

TEST_CASE("Isolated community") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1},
        {0, 2, 2, 1},
        {1, 2, 3, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(3, edges, {1, 4});

    std::unordered_set<NodeId> c = {0, 1, 2};

    REQUIRE(separability(tg, c, {1, 4})
            == std::numeric_limits<double>::infinity());

    REQUIRE(density(tg, c, {1, 4}) == 2.0);

    REQUIRE(community_clustering_coefficient(tg, c, {1, 4})
            == 1.5);
}

TEST_CASE("Community without temporal interactions") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(2, edges, {1, 6});

    std::unordered_set<NodeId> c = {0, 1};

    REQUIRE(std::isnan(separability(tg, c, {3, 5})));

    REQUIRE(density(tg, c, {3, 5}) == 0.0);

    REQUIRE(community_clustering_coefficient(tg, c, {3, 5})
            == 0.0);
}

TEST_CASE("Empty community") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(2, edges, {1, 2});

    std::unordered_set<NodeId> c = {};

    REQUIRE(std::isnan(separability(tg, c, {1, 2})));

    REQUIRE_THROWS_AS(
        density(tg, c, {1, 2}),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        community_clustering_coefficient(tg, c, {1, 2}),
        std::invalid_argument
    );
}

TEST_CASE("Bidirectional temporal edges") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1},
        {1, 0, 1, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(2, edges, {1, 2});

    std::unordered_set<NodeId> c = {0, 1};

    REQUIRE(tg.getNumberOfEdges() == 2);

    REQUIRE(density(tg, c, {1, 2}) == 2.0);

    REQUIRE(density(tg, c, {1, 2}, true) == 1.0);

    REQUIRE(average_density(tg, {c}, {1, 2}, true) == 1.0);
}

TEST_CASE("Metrics with mirrored temporal edges") {

    std::vector<TemporalEdge> edges = {
        {0, 1, 1, 1}, {1, 0, 1, 1},
        {0, 2, 2, 1}, {2, 0, 2, 1},
        {1, 2, 3, 1}, {2, 1, 3, 1},
        {2, 3, 4, 1}, {3, 2, 4, 1}
    };

    OrderedEdgeList<TemporalEdge> tg(4, edges, {1, 5});

    std::unordered_set<NodeId> c = {0, 1, 2};

    REQUIRE(separability(tg, c, {1, 5}, true) == 3.0);

    REQUIRE(density(tg, c, {1, 5}, true) == 2.0);

    REQUIRE(community_clustering_coefficient(
        tg, c, {1, 5}, true) == 1.5);

    REQUIRE(average_separability(
        tg, {c}, {1, 5}, true) == 3.0);

    REQUIRE(average_density(
        tg, {c}, {1, 5}, true) == 2.0);

    REQUIRE(average_clustering_coefficient(
        tg, {c}, {1, 5}, true) == 1.5);
}