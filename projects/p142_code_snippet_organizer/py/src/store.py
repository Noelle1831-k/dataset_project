"""Catalog containers, lookup helpers, and snapshot cloning."""

from dataclasses import dataclass


@dataclass
class Snippet:
    sid: str
    lang: str
    size: int
    score: int
    uses: int
    tags: list


class Store:
    def __init__(self):
        self.items = []
        self.index = {}

    def count(self):
        return len(self.items)

    def find(self, sid):
        return self.index.get(sid)

    def insert(self, snippet):
        self.items.append(snippet)
        self.index[snippet.sid] = snippet

    def remove(self, sid):
        snippet = self.index.pop(sid, None)
        if snippet is None:
            return None
        for pos in range(len(self.items)):
            if self.items[pos].sid == sid:
                self.items.pop(pos)
                break
        return snippet

    def all(self):
        return self.items

    def snapshot(self):
        copy = Store()
        for item in self.items:
            copy.insert(Snippet(item.sid, item.lang, item.size, item.score,
                                item.uses, list(item.tags)))
        return copy

    def restore(self, snapshot):
        self.items = snapshot.items
        self.index = snapshot.index

    def unique_languages(self):
        langs = set()
        for item in self.items:
            langs.add(item.lang)
        return len(langs)

    def unique_tags(self):
        tags = set()
        for item in self.items:
            for tag in item.tags:
                tags.add(tag)
        return len(tags)
