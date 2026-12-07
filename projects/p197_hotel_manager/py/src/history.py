"""Undo stack: snapshot capture plus labelled action recording."""

MAX_HISTORY = 400


def _copy_room(room):
    return dict(room)


def _copy_booking(booking):
    return dict(booking)


def _copy_staff(member):
    return dict(member)


def snapshot_hotel(hotel):
    return {
        "capital": hotel.capital,
        "revenue": hotel.revenue,
        "guests": hotel.guests,
        "next_booking": hotel.next_booking,
        "rooms": [_copy_room(r) for r in hotel.rooms],
        "bookings": [_copy_booking(b) for b in hotel.bookings],
        "staff": [_copy_staff(s) for s in hotel.staff],
    }


def restore_hotel(hotel, snap):
    hotel.capital = snap["capital"]
    hotel.revenue = snap["revenue"]
    hotel.guests = snap["guests"]
    hotel.next_booking = snap["next_booking"]
    hotel.rooms = [_copy_room(r) for r in snap["rooms"]]
    hotel.bookings = [_copy_booking(b) for b in snap["bookings"]]
    hotel.staff = [_copy_staff(s) for s in snap["staff"]]


class History:
    """Bounded stack of (label, snapshot) pairs; last entry is the newest."""

    def __init__(self):
        self.frames = []
        self.dropped = 0

    def clear(self):
        self.frames = []
        self.dropped = 0

    def depth(self):
        return len(self.frames)

    def last_label(self):
        if not self.frames:
            return "-"
        return self.frames[-1]["label"]

    def record(self, hotel, label):
        if len(self.frames) >= MAX_HISTORY:
            self.frames.pop(0)
            self.dropped += 1
        self.frames.append({"label": label, "snap": snapshot_hotel(hotel)})

    def undo(self, hotel):
        if not self.frames:
            return None
        frame = self.frames.pop()
        label = frame["label"]
        restore_hotel(hotel, frame["snap"])
        return label

    def peek(self, index):
        if index < 0 or index >= len(self.frames):
            return None
        return self.frames[index]["label"]

    def labels(self):
        names = []
        for frame in self.frames:
            names.append(frame["label"])
        return names
