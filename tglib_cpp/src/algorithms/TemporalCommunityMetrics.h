
#ifndef TGLIB_TEMPORALCOMMUNITYMETRICS_H
#define TGLIB_TEMPORALCOMMUNITYMETRICS_H

/**
 * @file TemporalCommunityMetrics.h
 * @brief Contains functions for evaluating temporal communities.
 *
 * Implements Average Separability (AS), Average Density (AD)
 * and Average Clustering Coefficient (ACC) for temporal graphs.
 *
 * Reference:
 * H. Qin, R.-H. Li, G. Wang, X. Huang, Y. Yuan, and J. X. Yu,
 * "Mining Stable Communities in Temporal Networks by
 * Density-Based Clustering,"
 * IEEE Transactions on Big Data, vol. 8, no. 3,
 * pp. 671-684, 2022.
 *
 * DOI: 10.1109/TBDATA.2020.2974849
 *
 * @note Metrics are defined for undirected temporal graphs
 * without self-loops.
 *
 * @note Both single-edge and mirrored-edge representations
 * are supported.
*/

#include "../core/BasicTypes.h"
#include "../core/OrderedEdgeList.h"

#include <cstddef>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <limits>
#include <stdexcept>

namespace tglib {

     /**
         * @brief Computes the separability of a temporal community.
         *
         * Separability is defined as the ratio between the number
         * of internal and external temporal edges, following
         * Qin et al. (2022), Mining Stable Communities in Temporal
         * Networks by Density-Based Clustering, Table 4.
         *
         * @tparam E Temporal edge type.
         * @param tg The temporal graph.
         * @param community Set of internal node IDs.
         * @param ti Inclusive interval of edge start timestamps.
         * @param mirrored_edges Whether each undirected interaction
         *        is stored in both directions.
         *
         * @return The separability of the community.
         *         Positive infinity if internal edges exist but
         *         no external edges exist.
         *         NaN if both counts are zero.
         *
         * @note Assumes undirected interactions without self-loops.
         * @note Edge traversal times are not considered.
         *
         * @par complexity Expected O(m) time and O(1) auxiliary space,
         *             where m is the number of temporal edges.
     */

    template<typename E>
    double separability(
        OrderedEdgeList<E> const& tg,
        std::unordered_set<NodeId> const& community,
        TimeInterval ti,
        bool mirrored_edges = false
    ) {
        std::size_t internal = 0;
        std::size_t external = 0;

        for (const auto& e : tg.getEdges()) {

            if (e.t < ti.first || e.t > ti.second)
                continue;

            if (mirrored_edges && e.u > e.v)
                continue;

            bool u_inside = community.count(e.u);
            bool v_inside = community.count(e.v);

            if (u_inside && v_inside) {
                internal++;
            } else if (u_inside != v_inside) {
                external++;
            }
        }

        if (external == 0) {

            if (internal == 0)
                return std::numeric_limits<double>::quiet_NaN();

            return std::numeric_limits<double>::infinity();
        }

        return static_cast<double>(internal) / external;
    }

    /**
     * @brief Computes the average separability of temporal communities.
     *
     * @tparam E Temporal edge type.
     * @param tg The temporal graph.
     * @param communities Vector of communities represented by node sets.
     * @param ti Inclusive interval of edge start timestamps.
     * @param mirrored_edges Whether each undirected interaction
     *        is stored in both directions.
     *
     * @return Arithmetic mean of the community separability values.
     *
     * @throws std::invalid_argument If the community vector is empty.
     *
     * @note NaN and infinity values propagate through the mean.
     *
     * @par Complexity
     * Expected O(k(m + 1)) time and O(1) auxiliary space,
     * where k is the number of communities and m is the number
     * of temporal edges.
    */


    template<typename E>
    double average_separability(
        OrderedEdgeList<E> const& tg,
        std::vector<std::unordered_set<NodeId>> const& communities,
        TimeInterval ti,
        bool mirrored_edges = false
    ) {
        if (communities.empty())
            throw std::invalid_argument("No communities");

        double total = 0.0;

        for (const auto& community : communities) {

            total += separability(
                tg, community, ti, mirrored_edges
            );
        }

        return total / communities.size();
    }


    /**
     * @brief Computes the density of a temporal community.
     *
     * Density is defined as the average internal temporal
     * degree of the community nodes, following Qin et al.
     * (2022), Table 4.
     *
     * @tparam E Temporal edge type.
     * @param tg The temporal graph.
     * @param community Set of internal node IDs.
     * @param ti Inclusive interval of edge start timestamps.
     * @param mirrored_edges Whether each undirected interaction
     *        is stored in both directions.
     *
     * @return Twice the number of internal temporal edges
     *         divided by the number of community nodes.
     *
     * @throws std::invalid_argument If the community is empty.
     *
     * @note Assumes undirected interactions without self-loops.
     * @note Density is not normalized to the interval [0, 1].
     * @note Edge traversal times are not considered.
     *
     * @par Complexity
     * Expected O(m) time and O(1) auxiliary space,
     * where m is the number of temporal edges.
    */


    template<typename E>
    double density(
        OrderedEdgeList<E> const& tg,
        std::unordered_set<NodeId> const& community,
        TimeInterval ti,
        bool mirrored_edges = false
    ) {
        if (community.empty())
            throw std::invalid_argument("Empty community");

        std::size_t internal = 0;

        for (const auto& e : tg.getEdges()) {

            if (e.t < ti.first || e.t > ti.second)
                continue;

            if (mirrored_edges && e.u > e.v)
                continue;

            if (community.count(e.u) &&
                community.count(e.v)) {

                internal++;
            }
        }

        return (2.0 * internal) / community.size();
    }

    /**
     * @brief Computes the average density of temporal communities.
     *
     * @tparam E Temporal edge type.
     * @param tg The temporal graph.
     * @param communities Vector of communities represented by node sets.
     * @param ti Inclusive interval of edge start timestamps.
     * @param mirrored_edges Whether each undirected interaction
     *        is stored in both directions.
     *
     * @return Arithmetic mean of the community density values.
     *
     * @throws std::invalid_argument If the community vector
     *         or any individual community is empty.
     *
     * @note Each community contributes equally to the mean,
     *       regardless of its size.
     *
     * @par Complexity
     * Expected O(k(m + 1)) time and O(1) auxiliary space,
     * where k is the number of communities and m is the number
     * of temporal edges.
    */

    template<typename E>
    double average_density(
        OrderedEdgeList<E> const& tg,
        std::vector<std::unordered_set<NodeId>> const& communities,
        TimeInterval ti,
        bool mirrored_edges = false
    ) {
        if (communities.empty())
            throw std::invalid_argument("No communities");

        double total = 0.0;

        for (const auto& community : communities) {

            total += density(
                tg, community, ti, mirrored_edges
            );
        }

        return total / communities.size();
    }

    /**
     * @brief Computes the clustering coefficient of a temporal community.
     *
     * For each community node, computes the ratio between
     * the number of temporal edges connecting its internal
     * neighbors and its internal temporal degree.
     *
     * The contributions are summed following the mathematical
     * formulation of Qin et al. (2022), Table 4.
     *
     * @tparam E Temporal edge type.
     * @param tg The temporal graph.
     * @param community Set of internal node IDs.
     * @param ti Inclusive interval of edge start timestamps.
     * @param mirrored_edges Whether each undirected interaction
     *        is stored in both directions.
     *
     * @return Sum of the individual node contributions.
     *
     * @throws std::invalid_argument If the community is empty.
     *
     * @note Nodes with zero internal degree contribute zero.
     * @note Assumes undirected interactions without self-loops.
     * @note Edge traversal times are not considered.
     * @note The result is not normalized by community size.
     *
     * @par Complexity
     * Expected O(m + n_C * (m_C + 1)) time and
     * O(n_C + m_C) auxiliary space, where m is the number
     * of temporal edges, n_C is the community size, and
     * m_C is the number of selected internal temporal edges.
    */

    template<typename E>
    double community_clustering_coefficient(
        OrderedEdgeList<E> const& tg,
        std::unordered_set<NodeId> const& community,
        TimeInterval ti,
        bool mirrored_edges = false
    ) {
        if (community.empty())
            throw std::invalid_argument("Empty community");

        std::unordered_map<
            NodeId,
            std::unordered_set<NodeId>
        > neighbors;

        std::unordered_map<
            NodeId,
            std::size_t
        > degrees;

        std::vector<E> internal_edges;


        // STEP 1:
        // Compute internal neighbors and temporal degrees.

        for (const auto& e : tg.getEdges()) {

            if (e.t < ti.first || e.t > ti.second)
                continue;

            if (mirrored_edges && e.u > e.v)
                continue;

            if (community.count(e.u) &&
                community.count(e.v)) {

                internal_edges.push_back(e);

                neighbors[e.u].insert(e.v);
                neighbors[e.v].insert(e.u);

                degrees[e.u]++;
                degrees[e.v]++;
            }
        }


        // STEP 2:
        // Compute the contribution of each community node.

        double total = 0.0;

        for (const auto& v : community) {

            if (degrees[v] == 0)
                continue;

            std::size_t count = 0;

            const auto& node_neighbors = neighbors[v];


            // Count temporal edges between neighbors of v.

            for (const auto& e : internal_edges) {

                if (node_neighbors.count(e.u) &&
                    node_neighbors.count(e.v)) {

                        count++;
                    }

            }

            total += static_cast<double>(count)
                     / degrees[v];
        }

        return total;
    }

    /**
     * @brief Computes the average clustering coefficient
     *        of temporal communities.
     *
     * @tparam E Temporal edge type.
     * @param tg The temporal graph.
     * @param communities Vector of communities represented by node sets.
     * @param ti Inclusive interval of edge start timestamps.
     * @param mirrored_edges Whether each undirected interaction
     *        is stored in both directions.
     *
     * @return Arithmetic mean of the community clustering coefficients.
     *
     * @throws std::invalid_argument If the community vector
     *         or any individual community is empty.
     *
     * @note Each community contributes equally to the mean.
     * @note Individual community coefficients are not normalized
     *       by community size, following Qin et al. (2022), Table 4.
     *
     * @par Complexity
     * Expected O(k * m + sum_i(n_i * (m_i + 1))) time,
     * where k is the number of communities, m is the number
     * of temporal edges, n_i is the size of community i,
     * and m_i is its number of selected internal temporal edges.
    */

    template<typename E>
    double average_clustering_coefficient(
        OrderedEdgeList<E> const& tg,
        std::vector<std::unordered_set<NodeId>> const& communities,
        TimeInterval ti,
        bool mirrored_edges = false
    ) {
        if (communities.empty())
            throw std::invalid_argument("No communities");

        double total = 0.0;

        for (const auto& community : communities) {

            total += community_clustering_coefficient(
                tg, community, ti, mirrored_edges
            );
        }

        return total / communities.size();
    }

} // namespace tglib

#endif // TGLIB_TEMPORALCOMMUNITYMETRICS_H
