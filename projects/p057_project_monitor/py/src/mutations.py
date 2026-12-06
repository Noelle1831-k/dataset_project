"""Create / update / delete transitions plus the tick clock advance."""

import history
import query
import store


def add_project(state, pid, cost, deadline, priority):
    """Validate then insert a project; returns an error code or None."""
    if not state.initialized:
        return "ERR STATE"
    if state.find(pid) is not None:
        return "ERR DUP"
    if not state.slots_free():
        return "ERR RANGE"
    if state.budget_used + cost > state.org_budget:
        return "ERR BUDGET"
    history.push(state)
    state.projects.append(store.make_project(pid, cost, deadline, priority))
    state.budget_used += cost
    return None


def alloc_project(state, pid, units):
    """Set the resource allocation of a live, unfinished project."""
    proj = state.find(pid)
    if proj is None:
        return "ERR NOENT"
    if proj["status"] == store.STATUS_DONE:
        return "ERR LOCKED"
    history.push(state)
    proj["units"] = units
    return None


def drop_project(state, pid):
    """Remove a project and refund its reserved cost."""
    proj = state.find(pid)
    if proj is None:
        return "ERR NOENT"
    history.push(state)
    proj["active"] = False
    state.budget_used -= proj["cost"]
    if state.budget_used < 0:
        state.budget_used = 0
    return None


def advance_ticks(state, steps):
    """Advance the clock, accruing progress and spend for every live project."""
    history.push(state)
    step = 0
    while step < steps:
        state.tick += 1
        step += 1
        for proj in state.projects:
            if not proj["active"]:
                continue
            if proj["status"] == store.STATUS_DONE:
                continue
            gain = proj["units"] * store.PROGRESS_PER_UNIT
            proj["progress"] += gain
            if proj["progress"] > store.PROGRESS_MAX:
                proj["progress"] = store.PROGRESS_MAX
            burn = proj["units"] * store.SPEND_PER_UNIT
            proj["spent"] += burn
            if proj["spent"] > proj["cost"]:
                proj["spent"] = proj["cost"]
            proj["status"] = query.status_of(proj, state.tick)
    return None
