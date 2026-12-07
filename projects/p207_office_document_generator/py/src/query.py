"""Read-only scans: document filters, block walks and pagination."""

import store


def docs_in_order(state):
    result = []
    for doc_id in state["order"]:
        doc = state["docs"].get(doc_id)
        if doc is not None:
            result.append(doc)
    return result


def docs_of_type(state, doc_type):
    result = []
    for doc in docs_in_order(state):
        if doc["type"] == doc_type:
            result.append(doc)
    return result


def all_blocks(state):
    result = []
    for doc in docs_in_order(state):
        for block in doc["blocks"]:
            result.append((doc, block))
    return result


def block_costs(state):
    costs = []
    for _doc, block in all_blocks(state):
        costs.append(store.block_cost(block["kind"], block["units"]))
    return costs


def paginate(doc):
    """Simulate page filling; returns the used units of every page."""
    capacity = store.page_capacity(doc)
    pages = []
    current = 0
    for block in doc["blocks"]:
        cost = store.block_cost(block["kind"], block["units"])
        if block["kind"] == "TEXT":
            left = cost
            while left > 0:
                space = capacity - current
                if space == 0:
                    pages.append(current)
                    current = 0
                    continue
                take = space if left > space else left
                current += take
                left -= take
                if left > 0:
                    pages.append(current)
                    current = 0
        else:
            if current > 0 and cost > capacity - current:
                pages.append(current)
                current = 0
            left = cost
            while left > capacity:
                pages.append(capacity)
                left -= capacity
            current += left
    if current > 0:
        pages.append(current)
    return pages


def format_page(doc):
    pages = paginate(doc)
    used = store.doc_cost(doc)
    if pages:
        fill = ",".join(str(n) for n in pages)
    else:
        fill = "-"
    return "PAGE %s pages=%d used=%d fill=%s" % (doc["id"], len(pages), used, fill)
