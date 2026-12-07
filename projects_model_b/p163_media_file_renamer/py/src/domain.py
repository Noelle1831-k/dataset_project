"""Immutable-ish media file entities, names and field invariants."""
from dataclasses import dataclass
import lexer

KINDS = ("audio", "image", "video")
FIELDS = ("name", "kind", "size", "folder")
FILE_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-"


@dataclass
class MediaFile:
    """A catalog entry; folder is user-defined and names are globally unique."""
    fid: str
    name: str
    kind: str
    size: int
    folder: str


def clone(record):
    """Return a detached value copy used by journal snapshots."""
    return MediaFile(record.fid, record.name, record.kind, record.size, record.folder)


def split_name(name):
    """Split a validated media name at its final dot."""
    dot = name.rfind(".")
    if dot <= 0:
        return None, None
    stem, ext = name[:dot], name[dot + 1:]
    if not stem or not ext or len(ext) > 5 or not ext.isalnum():
        return None, None
    return stem, ext


def valid_name(name):
    """Validate filename length, alphabet, stem and extension."""
    if not name or len(name) > 60 or not lexer.chars_ok(name, FILE_CHARS):
        return False
    stem, ext = split_name(name)
    return stem is not None and len(stem) <= 55


def valid_id(fid):
    """Entity ids follow the same compact invariant as the lexer."""
    return lexer.parse_id(fid)[0] is not None


def build_record(fid, name, kind, size, folder):
    """Construct a record or return a stable domain error code."""
    if not valid_id(fid) or not valid_name(name):
        return None, "VALUE"
    if kind not in KINDS or size < 0 or size > lexer.MAX_SIZE:
        return None, "VALUE"
    if lexer.parse_folder(folder)[0] is None:
        return None, "VALUE"
    return MediaFile(fid, name, kind, size, folder), None


def decode_field(field, raw):
    """Decode an UPDATE value according to its target field."""
    if field == "name":
        if not valid_name(raw):
            return None, "VALUE"
        return raw, None
    if field == "kind":
        return lexer.parse_enum(raw, KINDS)
    if field == "size":
        return lexer.parse_size(raw)
    if field == "folder":
        return lexer.parse_folder(raw)
    return None, "ARG"


def assign_field(record, field, value):
    """Apply an already validated scalar to a record."""
    if field == "name":
        record.name = value
    elif field == "kind":
        record.kind = value
    elif field == "size":
        record.size = value
    else:
        record.folder = value
