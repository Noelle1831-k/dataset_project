"""Integer statistics, rounding and output formatting."""

import domain


class MetricsCalculator:
    """Pure helpers around the predictor's integer arithmetic."""

    @staticmethod
    def predict_value(neighbors):
        """Mean label of the neighbour slice, rounded half away from zero."""
        total = 0
        count = 0
        for item in neighbors:
            total += item[1]
            count += 1
        return domain.round_half_away(total, count)

    @staticmethod
    def mae_basis_points(total_error, samples):
        """Round(10000 * total_error / samples) with half-up rounding."""
        if samples <= 0:
            return 0
        return domain.round_half_away(total_error * 10000, samples)

    @staticmethod
    def exact_rate_bp(exact, samples):
        """Exact-hit rate expressed in basis points."""
        if samples <= 0:
            return 0
        return domain.round_half_away(exact * 10000, samples)

    @staticmethod
    def spread(labels):
        """Max minus min of a label list."""
        if not labels:
            return 0
        return max(labels) - min(labels)


_CALCULATOR = MetricsCalculator()


def predict_value(neighbors):
    """Module-level delegate to the shared calculator."""
    return _CALCULATOR.predict_value(neighbors)


def mae_basis_points(total_error, samples):
    """Module-level delegate for MAE basis points."""
    return _CALCULATOR.mae_basis_points(total_error, samples)


def total_distance(neighbors):
    """Summed Manhattan distance of a ranked neighbour slice."""
    total = 0
    for item in neighbors:
        total += item[0]
    return total


def format_rank(position, dataset):
    """Canonical leaderboard row."""
    return "RANK %d id=%s mae_bp=%d exact=%d samples=%d" % (
        position, dataset.ident, dataset.mae_bp, dataset.exact, len(dataset.rows))


def format_eval(dataset):
    """Canonical evaluation row."""
    return "EVAL id=%s mae_bp=%d exact=%d samples=%d" % (
        dataset.ident, dataset.mae_bp, dataset.exact, len(dataset.rows))


def format_prediction(dataset, value, used, dist):
    """Canonical prediction row."""
    return "PREDICT id=%s value=%d used=%d dist=%d" % (dataset.ident, value, used, dist)


def format_summary(datasets, evaluated):
    """Closing line of a REPORT block."""
    return "REPORT datasets=%d evaluated=%d" % (datasets, evaluated)
