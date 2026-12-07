"""Statistical rollups and fixed-format report rendering."""
from domain import status_of
from lexer import ParseError, collect_params, parse_int, valid_name


def signed_divide(total, count):
    """Divide by magnitude and restore the sign, matching C/JS exactly."""
    magnitude = abs(total) // count
    return -magnitude if total < 0 else magnitude


def integer_mean(total, count):
    """Use explicit sign handling instead of negative floor division."""
    return signed_divide(total, count)


def lower_median(values):
    """Return the lower integer median for even-sized samples."""
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return signed_divide(ordered[middle - 1] + ordered[middle], 2)


def render_report(registry, tokens):
    """Build a complete statistical report for one stream."""
    params = collect_params(tokens)
    if set(params) != {"id"}:
        raise ParseError("BAD_ARG")
    ident = params["id"]
    if not valid_name(ident):
        raise ParseError("BAD_ARG")
    series = registry.get(ident)
    count = len(series.values)
    if count == 0:
        raise ParseError("EMPTY")
    mean = integer_mean(series.total, count)
    median = lower_median(series.values)
    return [
        "REPORT id={} metric={} samples={} alerts={} min={} max={} mean={} median={} latest={} score={} status={}".format(
            series.ident, series.metric, count, series.alerts, series.low,
            series.high, mean, median, series.latest, series.score,
            status_of(series.score)
        )
    ]
