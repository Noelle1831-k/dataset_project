"""Entity container, capacity guard and language indexing."""

CAPACITY = 512


class Snippet:
    """A single stored snippet with derived integer metrics."""

    def __init__(self, sid, lang, tags, body_lines, title):
        self.id = sid
        self.lang = lang
        self.tags = list(tags)
        self.body = list(body_lines)
        self.title = title
        self.revs = 1

    def line_count(self):
        return len(self.body)

    def tag_count(self):
        return len(self.tags)

    def char_count(self):
        total = 0
        for line in self.body:
            total += len(line)
        return total

    def score(self):
        total = self.line_count() * 10
        total += self.tag_count() * 4
        total += self.char_count() // 8
        return total

    def snapshot(self):
        return {
            "id": self.id,
            "lang": self.lang,
            "tags": list(self.tags),
            "body": list(self.body),
            "title": self.title,
            "revs": self.revs,
        }


class Store:
    """Dictionary registry with a per-language index."""

    def __init__(self):
        self.items = {}
        self.order = []
        self.by_lang = {}
        for lang in ("py", "js", "cpp", "c", "go", "rs", "java", "sh"):
            self.by_lang[lang] = []

    def count(self):
        return len(self.order)

    def is_full(self):
        return len(self.order) >= CAPACITY

    def has(self, sid):
        return sid in self.items

    def get(self, sid):
        return self.items.get(sid)

    def put(self, snippet):
        if snippet.id not in self.items:
            self.order.append(snippet.id)
            self.by_lang[snippet.lang].append(snippet.id)
        self.items[snippet.id] = snippet

    def remove(self, sid):
        item = self.items.pop(sid, None)
        if item is None:
            return None
        if sid in self.order:
            self.order.remove(sid)
        bucket = self.by_lang.get(item.lang, [])
        if sid in bucket:
            bucket.remove(sid)
        return item

    def ids(self):
        return list(self.order)

    def in_lang(self, lang):
        bucket = self.by_lang.get(lang, [])
        return [sid for sid in bucket if sid in self.items]

    def distinct_langs(self):
        found = []
        for lang in self.by_lang:
            if self.by_lang[lang]:
                found.append(lang)
        return found

    def total_lines(self):
        total = 0
        for sid in self.order:
            total += self.items[sid].line_count()
        return total

    def reindex(self, snippet, old_lang):
        if old_lang == snippet.lang:
            return
        old = self.by_lang.get(old_lang, [])
        if snippet.id in old:
            old.remove(snippet.id)
        self.by_lang[snippet.lang].append(snippet.id)
