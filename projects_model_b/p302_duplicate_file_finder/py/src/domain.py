"""File entities, protocol constants, and immutable record builders."""

import lexer

MAX_SIZE = 2_000_000_000
MAX_ACTIVE = 1_000
DEFAULT_TOP = 5
MAX_TOP = 20
DEFAULT_LIMIT = 20
MAX_LIMIT = 50
MAX_ROLLBACK = 1_000

ST_OK = "OK"
ST_BAD_ARG = "ERR ARG"
ST_NOT_FOUND = "ERR NOT_FOUND"
ST_DUPLICATE = "ERR DUPLICATE"
ST_EMPTY = "ERR EMPTY"
ST_RANGE = "ERR RANGE"
ST_SYNTAX = "ERR SYNTAX"


class FileRecord:
    """Immutable active-file entity."""

    __slots__ = ("id", "name", "size", "hash", "path")

    def __init__(self, ident, name, size, digest, path):
        self.id = ident
        self.name = name
        self.size = size
        self.hash = digest
        self.path = path

    def changed(self, fields):
        """Build a replacement record from validated update fields."""
        name = lexer.valid_name(fields["name"]) if "name" in fields else self.name
        size = lexer.parse_uint(fields["size"], 0, MAX_SIZE) if "size" in fields else self.size
        digest = lexer.valid_hash(fields["hash"]) if "hash" in fields else self.hash
        path = lexer.valid_path(fields["path"]) if "path" in fields else self.path
        return FileRecord(self.id, name, size, digest, path)

    def key(self):
        """Return the duplicate identity tuple."""
        return self.size, self.hash

    def line(self, with_size=False):
        """Render a canonical FILE line."""
        if with_size:
            return "FILE id=%s name=%s size=%d hash=%s path=%s" % (
                self.id, self.name, self.size, self.hash, self.path)
        return "FILE id=%s name=%s path=%s" % (self.id, self.name, self.path)


def create_record(fields):
    """Validate required INDEX fields and construct a record."""
    for key in ("id", "name", "size", "hash"):
        if key not in fields:
            raise lexer.TokenError(ST_BAD_ARG)
    ident = lexer.valid_id(fields["id"])
    name = lexer.valid_name(fields["name"])
    size = lexer.parse_uint(fields["size"], 0, MAX_SIZE)
    digest = lexer.valid_hash(fields["hash"])
    path = lexer.valid_path(fields["path"]) if "path" in fields else "/" + name
    return FileRecord(ident, name, size, digest, path)


def validate_update_id(fields):
    """Return a validated update/remove identifier."""
    if "id" not in fields:
        raise lexer.TokenError(ST_BAD_ARG)
    return lexer.valid_id(fields["id"])


def has_update_value(fields):
    """True when UPDATE carries at least one mutable field."""
    return any(key in fields for key in ("name", "size", "hash", "path"))


def sort_key_files(records):
    """Stable display ordering for duplicate-group members."""
    return sorted(records, key=lambda rec: (rec.name, rec.path, rec.id))
