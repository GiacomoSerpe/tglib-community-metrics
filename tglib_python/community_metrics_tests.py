import pytglib as tgl
import doctest

from pathlib import Path
from tempfile import TemporaryDirectory


def community_metrics_test(mirrored_edges=False):
    """
    >>> community_metrics_test()
    (1.1, 1.8333, 0.8333)

    >>> community_metrics_test(True)
    (1.1, 1.8333, 0.8333)
    """

    with TemporaryDirectory() as directory:
        path = Path(directory) / "community_graph.tg"

        path.write_text(
            "0 1 1 1\n"
            "0 1 2 1\n"
            "0 2 3 1\n"
            "1 2 4 1\n"
            "1 3 5 1\n"
            "4 2 6 1\n"
        )

        tg = tgl.load_ordered_edge_list(
            str(path), not mirrored_edges
        )

        communities = [{0, 1, 2}, {1, 2}]
        ti = (1, 7)

        as_value = tgl.average_separability(
            tg, communities, ti, mirrored_edges
        )

        ad_value = tgl.average_density(
            tg, communities, ti, mirrored_edges
        )

        acc_value = tgl.average_clustering_coefficient(
            tg, communities, ti, mirrored_edges
        )

        return (
            round(as_value, 4),
            round(ad_value, 4),
            round(acc_value, 4)
        )


if __name__ == "__main__":
    doctest.testmod()