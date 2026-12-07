"""Team statistical rollups and deterministic detail formatters."""

from domain import band_for, efficiency
from lexer import parse_kv, valid_id


def _stats(registry):
    """Render aggregate statistics for the current population."""
    employees = registry.all()
    if not employees:
        return "ERR EMPTY"
    values = sorted(efficiency(item) for item in employees)
    total = 0
    for value in values:
        total += value
    count = len(values)
    high_load = 0
    low_morale = 0
    for item in employees:
        if item.load >= 80:
            high_load += 1
        if item.morale < 50:
            low_morale += 1
    return ("STATS count={} avg_eff={} median_eff={} max_eff={} min_eff={} "
            "high_load={} low_morale={}").format(
                count, total // count, values[count // 2],
                values[-1], values[0], high_load, low_morale)


def _detail(registry, args):
    """Render one employee or the appropriate validation error."""
    if len(args) != 1:
        return "ERR SYNTAX"
    values = parse_kv(args, {"id"})
    if values is None or "id" not in values:
        return "ERR SYNTAX"
    ident = values["id"]
    if not valid_id(ident):
        return "ERR ARG"
    employee = registry.get(ident)
    if employee is None:
        return "ERR NOT_FOUND"
    eff = efficiency(employee)
    return ("DETAIL id={} role={} skill={} morale={} load={} eff={} band={}"
            .format(employee.ident, employee.role, employee.skill,
                    employee.morale, employee.load, eff, band_for(eff)))


def report(registry, args):
    """Dispatch REPORT statistics or REPORT id=<identifier> detail."""
    if not args:
        return _stats(registry)
    return _detail(registry, args)
