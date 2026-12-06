"""Deterministic integer trending score and top-K ranking."""
from parser import div_trunc


def score_of(article, clock):
    """Pure integer score; every division operand is non-negative."""
    age = clock - article.created_at
    if age < 0:
        age = 0
    fresh = 5000 - age * 7
    if fresh < 0:
        fresh = 0
    engage = article.views * 100 + article.reactions * 50
    quality = 1000 + div_trunc(article.sentiment, 10)
    if quality < 0:
        quality = 0
    return (engage * quality) // 1000 + fresh


def rank_key(store, article):
    """Sort ascending by (-score, id) so plain sort() yields the ranking."""
    return (-score_of(article, store.clock), article.ident)


def ranked(store):
    items = list(store.articles.values())
    return sorted(items, key=lambda a: rank_key(store, a))


def top_k(store, k):
    ordered = ranked(store)
    if k < len(ordered):
        return ordered[:k]
    return ordered
