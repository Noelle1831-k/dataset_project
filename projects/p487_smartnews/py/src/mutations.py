"""Create/update/delete transitions and their validation guards."""

import parser
import store as st


def cmd_add(catalog, args):
    if len(args) != 5:
        return "ERR ARGS ADD"
    aid, topic, quality_text, fresh_text, author = args
    if not (parser.is_identifier(aid) and parser.is_identifier(topic)):
        return "ERR ARG ADD"
    if not parser.is_identifier(author):
        return "ERR ARG ADD"
    quality = parser.parse_int(quality_text)
    if quality is None:
        return "ERR ARG ADD"
    if quality < 0 or quality > 10000:
        return "ERR RANGE quality"
    fresh = parser.parse_int(fresh_text)
    if fresh is None:
        return "ERR ARG ADD"
    if fresh < 0 or fresh > 10000:
        return "ERR RANGE freshness"
    if st.find_article(catalog, aid) is not None:
        return "ERR DUP " + aid
    if st.article_count(catalog) >= st.MAX_ARTICLES:
        return "ERR CAP articles"
    catalog["articles"][aid] = {
        "id": aid,
        "topic": topic,
        "quality": quality,
        "freshness": fresh,
        "author": author,
        "reads": 0,
    }
    return "OK ADD " + aid


def cmd_del(catalog, args):
    if len(args) != 1:
        return "ERR ARGS DEL"
    aid = args[0]
    if not parser.is_identifier(aid):
        return "ERR ARG DEL"
    if st.find_article(catalog, aid) is None:
        return "ERR NOENT " + aid
    del catalog["articles"][aid]
    return "OK DEL " + aid


def cmd_pref(catalog, args):
    if len(args) != 3:
        return "ERR ARGS PREF"
    user, topic, weight_text = args
    if not (parser.is_identifier(user) and parser.is_identifier(topic)):
        return "ERR ARG PREF"
    weight = parser.parse_int(weight_text)
    if weight is None:
        return "ERR ARG PREF"
    if weight < 0 or weight > 10000:
        return "ERR RANGE weight"
    if st.find_pref(catalog, user, topic) is None:
        if st.pref_count(catalog) >= st.MAX_PREFS:
            return "ERR CAP prefs"
    catalog["prefs"][(user, topic)] = st.make_pref(user, topic, weight)
    return "OK PREF %s %s %d" % (user, topic, weight)


def cmd_touch(catalog, args):
    if len(args) != 1:
        return "ERR ARGS TOUCH"
    aid = args[0]
    if not parser.is_identifier(aid):
        return "ERR ARG TOUCH"
    article = st.find_article(catalog, aid)
    if article is None:
        return "ERR NOENT " + aid
    article["reads"] += 1
    fresh = article["freshness"] + 250
    if fresh > st.FRESH_CAP:
        fresh = st.FRESH_CAP
    article["freshness"] = fresh
    return "OK TOUCH %s reads=%d fresh=%d" % (aid, article["reads"], fresh)


def cmd_tick(catalog, args):
    if len(args) != 1:
        return "ERR ARGS TICK"
    delta = parser.parse_int(args[0])
    if delta is None:
        return "ERR ARG TICK"
    if delta < 0 or delta > parser.INT_MAX:
        return "ERR RANGE delta"
    drop = delta // 100
    for key in catalog["articles"]:
        article = catalog["articles"][key]
        if drop >= article["freshness"]:
            article["freshness"] = 0
        else:
            article["freshness"] -= drop
    catalog["now_ms"] += delta
    return "OK TICK now=%d articles=%d" % (catalog["now_ms"], st.article_count(catalog))
