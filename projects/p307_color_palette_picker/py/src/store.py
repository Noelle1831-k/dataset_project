"""Core entity containers and lookup/index state for the palette engine."""


class Photo:
    def __init__(self, pid, colors):
        self.pid = pid
        self.colors = list(colors)
        self.palette = None
        self.harmony = {}

    def color_count(self):
        return len(self.colors)


class Store:
    def __init__(self):
        self.photos = {}
        self.order = []

    def has(self, pid):
        return pid in self.photos

    def get(self, pid):
        return self.photos.get(pid)

    def insert(self, photo):
        if photo.pid not in self.photos:
            self.order.append(photo.pid)
        self.photos[photo.pid] = photo

    def remove(self, pid):
        if pid not in self.photos:
            return False
        del self.photos[pid]
        for index in range(len(self.order)):
            if self.order[index] == pid:
                self.order.pop(index)
                break
        return True

    def photo_count(self):
        return len(self.photos)

    def all_photos(self):
        result = []
        for pid in self.order:
            record = self.photos.get(pid)
            if record is not None:
                result.append(record)
        return result

    def total_colors(self):
        total = 0
        for record in self.all_photos():
            total += record.color_count()
        return total

    def palette_count(self):
        done = 0
        for record in self.all_photos():
            if record.palette is not None:
                done += 1
        return done

    def snapshot(self):
        frozen = {}
        for pid, record in self.photos.items():
            frozen[pid] = (list(record.colors), clone_palette(record.palette))
        return (frozen, list(self.order))

    def restore(self, snapshot):
        frozen, order = snapshot
        self.photos = {}
        self.order = list(order)
        for pid in self.order:
            colors, palette = frozen[pid]
            record = Photo(pid, list(colors))
            record.palette = clone_palette(palette)
            self.photos[pid] = record


def clone_palette(palette):
    if palette is None:
        return None
    copied = []
    for entry in palette:
        copied.append((entry[0], entry[1], entry[2], entry[3]))
    return copied
