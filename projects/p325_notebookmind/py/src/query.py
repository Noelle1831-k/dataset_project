"""Filtering and page scans over active notebook ideas."""

from store import find_idea


def ideas_on_page(store, page):
    result = []
    for idea_id in sorted(store.ideas.keys()):
        idea = store.ideas[idea_id]
        if page == 0 or idea["page"] == page:
            result.append(idea)
    return result


def matches_text(idea, text):
    if text in idea["label"]:
        return True
    if text in idea["color"]:
        return True
    if text in idea["kind"]:
        return True
    return False


def find_matches(store, page, text):
    result = []
    for idea in ideas_on_page(store, page):
        if matches_text(idea, text):
            result.append(idea)
    return result


def inbound_strength(store, idea_id):
    total = 0
    for (left, right), strength in store.links.items():
        if right != idea_id:
            continue
        if find_idea(store, left) is None:
            continue
        total += strength
    return total


def active_links(store):
    count = 0
    for left, right in store.links:
        if find_idea(store, left) is not None and find_idea(store, right) is not None:
            count += 1
    return count
