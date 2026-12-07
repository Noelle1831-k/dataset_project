"""Domain entities and invariant-preserving builders for animation tracks."""

from dataclasses import dataclass, field

from lexer import LexError, EASINGS, decode_enum, decode_int, decode_name, require_keys

MAX_TRACKS = 32
MAX_KEYS = 256
MAX_DURATION = 10000
MAX_VALUE = 10000


@dataclass
class Keyframe:
    """A symbolic pose at one frame of a track."""
    frame: int
    value: int
    easing: str


@dataclass
class Track:
    """A registered animation timeline with ordered keyframes."""
    name: str
    fps: int
    duration: int
    keys: list = field(default_factory=list)

    def find(self, frame):
        for key in self.keys:
            if key.frame == frame:
                return key
        return None

    def sort_keys(self):
        self.keys.sort(key=lambda key: key.frame)


def build_track(args):
    """Build a track from REGISTER arguments, enforcing domain bounds."""
    require_keys(args, {"track", "fps", "duration"}, {"track", "fps", "duration"})
    return Track(
        name=decode_name(args["track"]),
        fps=decode_int(args["fps"], 1, 120),
        duration=decode_int(args["duration"], 1, MAX_DURATION),
    )


def build_keyframe(args, track):
    """Build a keyframe for an existing track and enforce timeline bounds."""
    require_keys(args, {"track", "frame", "value", "easing"},
                 {"track", "frame", "value", "easing"})
    frame = decode_int(args["frame"], 0, track.duration)
    value = decode_int(args["value"], 0, MAX_VALUE)
    easing = decode_enum(args["easing"], EASINGS)
    if len(track.keys) >= MAX_KEYS:
        raise LexError("LIMIT")
    if track.find(frame) is not None:
        raise LexError("DUPLICATE")
    return Keyframe(frame, value, easing)


def valid_name(name):
    """Return whether a name can be used as a track key."""
    return decode_name(name) == name
