"""Integer-only rollups, attainment logic and canonical report formatting."""
from domain import CLOSED, OPEN


def floor_median(values):
    """Median with integer floor for an even-sized sample."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def attainment(revenue, goal):
    """Return (bps, status) without float arithmetic."""
    if goal is None:
        return None, "NO_GOAL"
    basis_points = revenue * 10000 // goal
    return basis_points, ("ON_TRACK" if basis_points >= 10000 else "BEHIND")


def report_line(registry, rep):
    """Render one representative report or a stable EMPTY error."""
    sales = registry.for_rep(rep)
    goal = registry.goal_for(rep)
    if not sales and goal is None:
        return "ERR EMPTY"
    closed = [sale for sale in sales if sale.status == CLOSED]
    revenue = sum(sale.amount for sale in closed)
    average = revenue // len(closed) if closed else 0
    median = floor_median([sale.amount for sale in closed])
    basis_points, status = attainment(revenue, goal)
    goal_text = "-" if goal is None else str(goal)
    bps_text = "-" if basis_points is None else str(basis_points)
    opened = sum(1 for sale in sales if sale.status == OPEN)
    return ("REPORT rep={0} deals={1} open={2} closed={3} revenue={4} "
            "avg={5} median={6} goal={7} bps={8} status={9}").format(
                rep, len(sales), opened, len(closed), revenue,
                average, median, goal_text, bps_text, status)


def board_line(registry, rank, rep, revenue, deals):
    """Format a single leaderboard position with the rep's target if present."""
    goal = registry.goal_for(rep)
    basis_points, _ = attainment(revenue, goal)
    goal_text = "-" if goal is None else str(goal)
    bps_text = "-" if basis_points is None else str(basis_points)
    return "BOARD rank={0} rep={1} revenue={2} deals={3} goal={4} bps={5}".format(
        rank, rep, revenue, deals, goal_text, bps_text)
