"""Stateful feed operations, policy rules and alert triggers."""

from domain import COUNT_SPIKE, DWELL_LONG, Feed, build_feed, decode_window
from journal import Entry, JOP_INGEST, JOP_REGISTER, JOP_REMOVE, JOP_UPDATE
from lexer import LexError, check_keys, decode_int, decode_label, take


def bad_arg(key):
    return LexError("ERR BAD_ARG", key, "field=" + key)


def no_id(cam):
    return LexError("ERR NO_ID", "cam", "cam=" + cam)


def apply_record(registry, entry):
    """Apply one journal record; shared by live replay and rollback."""
    if entry.op == JOP_REGISTER:
        if registry.get(entry.cam) is None:
            registry.add(Feed(entry.cam, entry.zone, entry.fps, entry.conf))
        return
    feed = registry.get(entry.cam)
    if feed is None:
        return
    if entry.op == JOP_UPDATE:
        feed.zone = entry.zone
        feed.fps = entry.fps
        feed.conf = entry.conf
    elif entry.op == JOP_REMOVE:
        registry.drop(entry.cam)
    elif entry.op == JOP_INGEST:
        if entry.obs < feed.conf:
            feed.rejected += 1
            return
        agg = feed.aggregate(entry.cls)
        agg.absorb(entry.count, entry.dwell, entry.motion)
        feed.count += entry.count
        feed.dwell += entry.dwell
        feed.motion += entry.motion
        feed.windows += 1
        if entry.count >= COUNT_SPIKE:
            feed.alerts += 1
        if entry.dwell >= DWELL_LONG:
            feed.alerts += 1


class OperationEngine:
    """Mutating command handlers wired to a registry and a journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a feed and journal its configuration."""
        check_keys(fields, ("cam", "zone", "fps", "conf"))
        feed = build_feed(take(fields, "cam"), take(fields, "zone"),
                          take(fields, "fps"), take(fields, "conf"))
        if not self.registry.add(feed):
            raise LexError("ERR DUP_ID", "cam", "cam=" + feed.cam)
        self.journal.record(Entry(JOP_REGISTER, feed.cam, zone=feed.zone,
                                  fps=feed.fps, conf=feed.conf))
        return ["OK REGISTER cam=%s zone=%s fps=%d conf=%d"
                % (feed.cam, feed.zone, feed.fps, feed.conf)]

    def update(self, fields):
        """Change one configuration field of an existing feed."""
        check_keys(fields, ("cam", "key", "value"))
        cam = decode_label(take(fields, "cam"), "cam")
        feed = self.registry.get(cam)
        if feed is None:
            raise no_id(cam)
        key = take(fields, "key")
        raw = take(fields, "value")
        if key == "zone":
            value = decode_label(raw, "zone")
            feed.zone = value
        elif key == "fps":
            value = decode_int(raw, 1, 120, "fps")
            feed.fps = value
        elif key == "conf":
            value = decode_int(raw, 0, 10000, "conf")
            feed.conf = value
        else:
            raise bad_arg("key")
        self.journal.record(Entry(JOP_UPDATE, cam, zone=feed.zone,
                                  fps=feed.fps, conf=feed.conf))
        return ["OK UPDATE cam=%s key=%s value=%s" % (cam, key, raw)]

    def ingest(self, fields):
        """Record one detection window subject to the feed threshold."""
        check_keys(fields, ("cam", "cls", "conf", "count", "dwell", "motion"))
        cam = decode_label(take(fields, "cam"), "cam")
        feed = self.registry.get(cam)
        if feed is None:
            raise no_id(cam)
        cls, conf, count, dwell, motion = decode_window(
            take(fields, "cls"), take(fields, "conf"), take(fields, "count"),
            take(fields, "dwell"), take(fields, "motion"))
        record = Entry(JOP_INGEST, cam, obs=conf, cls=cls,
                       count=count, dwell=dwell, motion=motion)
        self.journal.record(record)
        if conf < feed.conf:
            feed.rejected += 1
            return ["OK INGEST cam=%s cls=%s status=rejected rejected=%d"
                    % (cam, cls, feed.rejected)]
        agg = feed.aggregate(cls)
        agg.absorb(count, dwell, motion)
        feed.count += count
        feed.dwell += dwell
        feed.motion += motion
        feed.windows += 1
        lines = ["OK INGEST cam=%s cls=%s status=accepted windows=%d count=%d"
                 % (cam, cls, feed.windows, agg.count)]
        if count >= COUNT_SPIKE:
            feed.alerts += 1
            lines.append("ALERT cam=%s code=COUNT_SPIKE value=%d" % (cam, count))
        if dwell >= DWELL_LONG:
            feed.alerts += 1
            lines.append("ALERT cam=%s code=DWELL_LONG value=%d" % (cam, dwell))
        return lines

    def remove(self, fields):
        """Delete a feed, reporting the traffic it had accumulated."""
        check_keys(fields, ("cam",))
        cam = decode_label(take(fields, "cam"), "cam")
        feed = self.registry.get(cam)
        if feed is None:
            raise no_id(cam)
        lines = ["OK REMOVE cam=%s windows=%d count=%d"
                 % (cam, feed.windows, feed.count)]
        self.registry.drop(cam)
        self.journal.record(Entry(JOP_REMOVE, cam))
        return lines

    def rollback(self, fields):
        """Drop the newest n records and replay the surviving history."""
        check_keys(fields, ("n",))
        n = decode_int(take(fields, "n"), 1, 1000, "n")
        available = self.journal.available()
        if n > available:
            raise LexError("ERR RANGE", "n",
                           "n=%d available=%d" % (n, available))
        self.journal.drop_last(n)
        applied = self.journal.replay(self.registry, apply_record)
        return ["OK ROLLBACK n=%d feeds=%d records=%d"
                % (n, self.registry.size(), applied)]
