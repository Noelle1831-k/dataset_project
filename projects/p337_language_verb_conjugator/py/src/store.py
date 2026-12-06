"""Entity container and indexing primitives for stored verb paradigms."""

OVR_SLOTS = 30


class Verb(object):
    """One registered verb: identity, morphology metadata and overrides."""

    __slots__ = ("vid", "lang", "inf", "group", "stem", "ovr")

    def __init__(self, vid, lang, inf, group, stem):
        self.vid = vid
        self.lang = lang
        self.inf = inf
        self.group = group
        self.stem = stem
        self.ovr = [""] * OVR_SLOTS

    def clone(self):
        copy = Verb(self.vid, self.lang, self.inf, self.group, self.stem)
        copy.ovr = list(self.ovr)
        return copy


class Store(object):
    """Identifier-indexed map with stable sorted iteration helpers."""

    def __init__(self):
        self.items = {}

    def has(self, vid):
        return vid in self.items

    def get(self, vid):
        return self.items.get(vid)

    def put(self, verb):
        self.items[verb.vid] = verb

    def remove(self, vid):
        if vid in self.items:
            del self.items[vid]
            return True
        return False

    def size(self):
        return len(self.items)

    def ids(self):
        return sorted(self.items.keys())

    def all_verbs(self):
        return [self.items[key] for key in sorted(self.items.keys())]

    def lang_ids(self):
        found = []
        for key in sorted(self.items.keys()):
            lang = self.items[key].lang
            if lang not in found:
                found.append(lang)
        return found
