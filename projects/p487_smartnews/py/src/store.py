"""Catalog containers, index lookups and full-state snapshots for rollback."""

MAX_ARTICLES = 128
MAX_PREFS = 128
DEFAULT_WEIGHT = 3000
FRESH_CAP = 10000


def new_store():
    return {"articles": {}, "prefs": {}, "now_ms": 0}


def article_count(store):
    return len(store["articles"])


def pref_count(store):
    return len(store["prefs"])


def find_article(store, article_id):
    if article_id in store["articles"]:
        return store["articles"][article_id]
    return None


def find_pref(store, user, topic):
    key = (user, topic)
    if key in store["prefs"]:
        return store["prefs"][key]
    return None


def pref_weight(store, user, topic):
    entry = find_pref(store, user, topic)
    if entry is None:
        return DEFAULT_WEIGHT
    return entry["weight"]


def make_pref(user, topic, weight):
    return {"user": user, "topic": topic, "weight": weight}


def clone_state(store):
    articles = {}
    for key in store["articles"]:
        articles[key] = dict(store["articles"][key])
    prefs = {}
    for key in store["prefs"]:
        prefs[key] = dict(store["prefs"][key])
    return {"articles": articles, "prefs": prefs, "now_ms": store["now_ms"]}


def restore_state(store, snapshot):
    store["articles"] = {}
    for key in snapshot["articles"]:
        store["articles"][key] = dict(snapshot["articles"][key])
    store["prefs"] = {}
    for key in snapshot["prefs"]:
        store["prefs"][key] = dict(snapshot["prefs"][key])
    store["now_ms"] = snapshot["now_ms"]


def sorted_articles(store):
    keys = []
    for key in store["articles"]:
        keys.append(key)
    keys.sort()
    result = []
    for key in keys:
        result.append(store["articles"][key])
    return result
