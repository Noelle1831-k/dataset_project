"""Indexed table repository with deterministic aggregate counters."""
from domain import Dataset, ST_ARG, ST_NOT_FOUND
from lexer import CliError


class Registry:
    """Insertion-ordered collection of tables keyed by identifier."""

    def __init__(self):
        self._items = {}
        self._mutation_count = 0

    def add(self, dataset):
        """Insert one unique dataset."""
        if not isinstance(dataset, Dataset):
            raise CliError(ST_ARG)
        if dataset.ident in self._items:
            raise CliError(ST_ARG)
        self._items[dataset.ident] = dataset
        self._mutation_count += 1
        return dataset

    def get(self, ident):
        """Look up a dataset or report a stable missing-id error."""
        dataset = self._items.get(ident)
        if dataset is None:
            raise CliError(ST_NOT_FOUND)
        return dataset

    def values(self):
        """Return datasets in insertion order."""
        return list(self._items.values())

    def size(self):
        """Number of registered tables."""
        return len(self._items)

    def total_rows(self):
        """Sum of row counts across the repository."""
        total = 0
        for dataset in self._items.values():
            total += len(dataset.rows)
        return total
