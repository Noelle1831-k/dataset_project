"""State transitions: create, view count, reaction sentiment, delete."""
import history
import ranking
from store import Article
from parser import is_valid_category, is_valid_id, parse_int, clamp

SENT_MIN = -10000
SENT_MAX = 10000
MAX_VIEWS = 1000000000000


def _take_int(tokens, index):
    if index >= len(tokens):
        return None
    return parse_int(tokens[index])


def cmd_add(store, frames, tokens):
    if len(tokens) < 6:
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not is_valid_id(ident):
        return ["ERR BAD_ID"]
    category = tokens[2]
    if not is_valid_category(category):
        return ["ERR BAD_CATEGORY"]
    sentiment = _take_int(tokens, 3)
    if sentiment is None:
        return ["ERR BAD_NUM"]
    if sentiment < SENT_MIN or sentiment > SENT_MAX:
        return ["ERR BAD_SENT"]
    views = _take_int(tokens, 4)
    if views is None:
        return ["ERR BAD_NUM"]
    if views < 0:
        return ["ERR BAD_VIEWS"]
    if store.has(ident):
        return ["ERR DUP_ID"]
    title = " ".join(tokens[5:])
    created = store.tick()
    article = Article(ident, category, sentiment, min(views, MAX_VIEWS),
                              title, created)
    store.insert(article)
    history.record(frames, history.OP_ADD, article)
    return ["OK ADD %s %d" % (ident, ranking.score_of(article, store.clock))]


def cmd_view(store, frames, tokens):
    if len(tokens) != 3:
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not is_valid_id(ident):
        return ["ERR BAD_ID"]
    article = store.get(ident)
    if article is None:
        return ["ERR NO_ID"]
    amount = _take_int(tokens, 2)
    if amount is None:
        return ["ERR BAD_NUM"]
    if amount < 0:
        return ["ERR BAD_VIEWS"]
    history.record(frames, history.OP_UPD, article)
    store.tick()
    article.views = min(article.views + amount, MAX_VIEWS)
    return ["OK VIEW %s %d %d" % (ident, article.views,
                                  ranking.score_of(article, store.clock))]


def cmd_react(store, frames, tokens):
    if len(tokens) != 3:
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not is_valid_id(ident):
        return ["ERR BAD_ID"]
    article = store.get(ident)
    if article is None:
        return ["ERR NO_ID"]
    delta = _take_int(tokens, 2)
    if delta is None:
        return ["ERR BAD_NUM"]
    history.record(frames, history.OP_UPD, article)
    store.tick()
    article.sentiment = clamp(article.sentiment + delta, SENT_MIN, SENT_MAX)
    article.reactions += 1
    return ["OK REACT %s %d %d" % (ident, article.sentiment,
                                   ranking.score_of(article, store.clock))]


def cmd_del(store, frames, tokens):
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not is_valid_id(ident):
        return ["ERR BAD_ID"]
    article = store.get(ident)
    if article is None:
        return ["ERR NO_ID"]
    history.record(frames, history.OP_DEL, article)
    store.tick()
    store.remove(ident)
    return ["OK DEL %s" % ident]
