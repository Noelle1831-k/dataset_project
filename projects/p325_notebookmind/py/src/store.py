"""Entity storage and graph indexes for NotebookMind."""

IDEA_CAP = 200
LINK_CAP = 400
HISTORY_CAP = 200


class Store:
    def __init__(self):
        self.ideas = {}
        self.seen = set()
        self.links = {}
        self.history = []


def new_store():
    return Store()


def find_idea(store, idea_id):
    return store.ideas.get(idea_id)


def active_count(store):
    return len(store.ideas)


def create_idea(store, idea_id, page, kind, color, label, weight):
    if idea_id in store.seen:
        return "ERR DUP_ID"
    if active_count(store) >= IDEA_CAP:
        return "ERR CAP"
    store.seen.add(idea_id)
    store.ideas[idea_id] = {
        "id": idea_id,
        "page": page,
        "kind": kind,
        "color": color,
        "label": label,
        "weight": weight,
    }
    return "OK CREATE %d" % idea_id


def remove_idea(store, idea_id):
    if idea_id not in store.ideas:
        return None
    idea = store.ideas.pop(idea_id)
    return idea


def restore_idea(store, idea):
    store.seen.add(idea["id"])
    store.ideas[idea["id"]] = dict(idea)


def find_link(store, left, right):
    return store.links.get((left, right))


def add_link(store, left, right, strength):
    key = (left, right)
    old = store.links.get(key)
    if old is None and len(store.links) >= LINK_CAP:
        return False, 0
    store.links[key] = strength
    return True, 0 if old is None else old


def remove_link(store, left, right):
    store.links.pop((left, right), None)


def set_link(store, left, right, strength):
    store.links[(left, right)] = strength


def copy_idea(idea):
    return dict(idea)
