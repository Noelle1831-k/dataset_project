"""Core containers: frames, categories, photos and tag registry."""

from parser import is_lower_ident

MAX_FRAMES = 4096
MAX_CATS = 512
MAX_TAGS = 8192


class Frame:
    def __init__(self, fid, name, category, width, height, rating):
        self.fid = fid
        self.name = name
        self.category = category
        self.width = width
        self.height = height
        self.rating = rating
        self.tags = []

    def has_tag(self, tag):
        return tag in self.tags

    def add_tag(self, tag):
        if self.has_tag(tag):
            return False
        self.tags.append(tag)
        return True

    def drop_tag(self, tag):
        if not self.has_tag(tag):
            return False
        self.tags = [t for t in self.tags if t != tag]
        return True


class Category:
    def __init__(self, name, theme):
        self.name = name
        self.theme = theme
        self.frames = 0


class Store:
    """Indexed registry with insertion-order fallback ordering."""

    def __init__(self):
        self.frames = {}
        self.order = []
        self.categories = {}
        self.cat_order = []
        self.tags_total = 0
        self.applied = 0
        self.photos = {}

    def frame_count(self):
        return len(self.order)

    def cat_count(self):
        return len(self.cat_order)

    def get_frame(self, fid):
        if fid in self.frames:
            return self.frames[fid]
        return None

    def get_category(self, name):
        if name in self.categories:
            return self.categories[name]
        return None

    def put_frame(self, frame):
        if frame.fid in self.frames:
            return False
        if len(self.order) >= MAX_FRAMES:
            return False
        self.frames[frame.fid] = frame
        self.order.append(frame.fid)
        cat = self.get_category(frame.category)
        if cat is not None:
            cat.frames += 1
        return True

    def remove_frame(self, fid):
        frame = self.get_frame(fid)
        if frame is None:
            return None
        del self.frames[fid]
        self.order = [x for x in self.order if x != fid]
        cat = self.get_category(frame.category)
        if cat is not None and cat.frames > 0:
            cat.frames -= 1
        self.tags_total -= len(frame.tags)
        return frame

    def put_category(self, category):
        if category.name in self.categories:
            return False
        if len(self.cat_order) >= MAX_CATS:
            return False
        self.categories[category.name] = category
        self.cat_order.append(category.name)
        return True

    def remove_category(self, name):
        cat = self.get_category(name)
        if cat is None:
            return None
        del self.categories[name]
        self.cat_order = [x for x in self.cat_order if x != name]
        return cat

    def all_frames(self):
        result = []
        for fid in self.order:
            frame = self.frames.get(fid)
            if frame is not None:
                result.append(frame)
        return result

    def alive(self, fid):
        return is_lower_ident(fid) and fid in self.frames
