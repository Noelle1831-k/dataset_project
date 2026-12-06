"""Topic-scoped listing, predicate matching and distinct-key scans."""

import store as st


def list_topic(catalog, topic):
    if not isinstance(topic, str) or len(topic) == 0:
        return "ERR ARG LIST"
    matches = []
    for key in catalog["articles"]:
        article = catalog["articles"][key]
        if article["topic"] == topic:
            matches.append(article)
    if len(matches) == 0:
        return "LIST EMPTY"
    matches.sort(key=lambda item: item["id"])
    parts = []
    for article in matches:
        parts.append("%s:%d:%d" % (article["id"], article["quality"], article["freshness"]))
    return "LIST " + " ".join(parts)


def count_by_topic(catalog):
    counts = {}
    for key in catalog["articles"]:
        topic = catalog["articles"][key]["topic"]
        if topic in counts:
            counts[topic] += 1
        else:
            counts[topic] = 1
    return counts


def count_by_author(catalog):
    counts = {}
    for key in catalog["articles"]:
        author = catalog["articles"][key]["author"]
        if author in counts:
            counts[author] += 1
        else:
            counts[author] = 1
    return counts


def distinct_users(catalog):
    users = {}
    for key in catalog["prefs"]:
        users[catalog["prefs"][key]["user"]] = 1
    return len(users)


def total_reads(catalog):
    total = 0
    for key in catalog["articles"]:
        total += catalog["articles"][key]["reads"]
    return total


def topic_of(catalog, article_id):
    article = st.find_article(catalog, article_id)
    if article is None:
        return None
    return article["topic"]
