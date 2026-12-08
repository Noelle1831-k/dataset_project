"""Integer rollups and canonical statistics rendering."""
import domain
import lexer


def _median(values):
    return values[(len(values) - 1) // 2]


def _p90(values):
    n = len(values)
    index = (90 * n + 99) // 100 - 1
    return values[max(0, index)]


def report_column(registry, ident, column_name):
    """Compute count/sum/extrema/mean/median/p90 for an integer column."""
    dataset = registry.get(ident)
    if dataset is None:
        return "ERR NOT_FOUND"
    column = dataset.column(column_name)
    if column is None:
        return "ERR NOT_FOUND"
    if column.kind != domain.INT:
        return "ERR TYPE"
    if not dataset.rows:
        return "ERR EMPTY"
    index = dataset.columns.index(column)
    values = sorted(int(row[index]) for row in dataset.rows)
    total = 0
    for value in values:
        total += value
    mean = lexer.trunc_div(total, len(values))
    line = "STAT id=%s col=%s count=%d sum=%d min=%d max=%d mean=%d median=%d p90=%d"
    return line % (ident, column_name, len(values), total, values[0],
                   values[-1], mean, _median(values), _p90(values))
