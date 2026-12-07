"""Stateful register/update/rename/remove operations and policy validation."""
import lexer
import domain
from domain import KINDS, FIELDS, clone


def shape(fields, required, optional=()):
    """Enforce exact key presence for a command's argument map."""
    if any(key not in fields for key in required):
        return "ARG"
    if any(key not in required and key not in optional for key in fields):
        return "ARG"
    return None


def valid_component(text, limit):
    """Validate a prefix/suffix fragment that will join a media stem."""
    return 0 < len(text) <= limit and lexer.chars_ok(text, domain.FILE_CHARS)


def valid_template(text):
    """Validate a rename template containing only supported placeholders."""
    if not text or len(text) > 40:
        return False
    index = 0
    while index < len(text):
        char = text[index]
        if char == "{":
            close = text.find("}", index + 1)
            if close < 0 or text[index + 1:close] not in ("id", "kind", "idx"):
                return False
            index = close + 1
        elif char == "}" or not lexer.chars_ok(char, domain.FILE_CHARS):
            return False
        else:
            index += 1
    return True


def render_template(template, record, index):
    """Expand supported placeholders left-to-right without reflection."""
    out = []
    pos = 0
    while pos < len(template):
        if template[pos] != "{":
            out.append(template[pos])
            pos += 1
            continue
        close = template.find("}", pos + 1)
        key = template[pos + 1:close]
        if key == "id":
            out.append(record.fid)
        elif key == "kind":
            out.append(record.kind)
        else:
            out.append(str(index))
        pos = close + 1
    return "".join(out)


class OperationEngine:
    """Applies validated mutations and journals their before-images."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create one media record."""
        code = shape(fields, ("id", "name", "kind", "size", "folder"))
        if code:
            return [], code
        fid, code = lexer.parse_id(fields["id"])
        if code:
            return [], code
        size, code = lexer.parse_size(fields["size"])
        if code:
            return [], code
        record, code = domain.build_record(fid, fields["name"], fields["kind"],
                                           size, fields["folder"])
        if code:
            return [], code
        if not self.registry.add(record):
            return [], "EXISTS"
        self.journal.record({fid: None})
        return ["OK REGISTER id=%s total=%d" % (fid, self.registry.count())], None

    def update(self, fields):
        """Change one validated field and snapshot the prior record."""
        code = shape(fields, ("id", "field", "value"))
        if code:
            return [], code
        fid, code = lexer.parse_id(fields["id"])
        if code:
            return [], code
        record = self.registry.get(fid)
        if record is None:
            return [], "NOTFOUND"
        field = fields["field"]
        if field not in FIELDS:
            return [], "ARG"
        value, code = domain.decode_field(field, fields["value"])
        if code:
            return [], code
        if field == "name" and self.registry.name_used(value, exclude=fid):
            return [], "EXISTS"
        before = clone(record)
        domain.assign_field(record, field, value)
        self.journal.record({fid: before})
        return ["OK UPDATE id=%s field=%s value=%s" % (fid, field, value)], None

    def remove(self, fields):
        """Delete one record while retaining a restorable snapshot."""
        code = shape(fields, ("id",))
        if code:
            return [], code
        fid, code = lexer.parse_id(fields["id"])
        if code:
            return [], code
        record = self.registry.remove(fid)
        if record is None:
            return [], "NOTFOUND"
        self.journal.record({fid: record})
        return ["OK REMOVE id=%s total=%d" % (fid, self.registry.count())], None

    def rename(self, fields):
        """Plan and apply deterministic batch stem renaming."""
        code = shape(fields, ("mode", "value"),
                     ("kind", "folder", "dest", "dry"))
        if code:
            return [], code
        mode, value = fields["mode"], fields["value"]
        if mode not in ("prefix", "suffix", "template"):
            return [], "VALUE"
        if mode == "template":
            if not valid_template(value):
                return [], "VALUE"
        elif not valid_component(value, 20):
            return [], "VALUE"
        kind, code = (fields.get("kind", "all"), None)
        if kind != "all":
            kind, code = lexer.parse_enum(kind, KINDS)
            if code:
                return [], code
        folder, code = (fields.get("folder", "all"), None)
        if folder != "all":
            folder, code = lexer.parse_folder(folder)
            if code:
                return [], code
        dest = None
        if "dest" in fields:
            dest, code = lexer.parse_folder(fields["dest"])
            if code:
                return [], code
        dry, code = 0, None
        if "dry" in fields:
            dry, code = lexer.parse_int(fields["dry"], 0, 1)
            if code:
                return [], code
        matches = [record for record in self.registry.records()
                   if (kind == "all" or record.kind == kind)
                   and (folder == "all" or record.folder == folder)]
        used = {record.name for record in self.registry.all_records()
                if record not in matches}
        plan = []
        for index, record in enumerate(matches, 1):
            stem, ext = domain.split_name(record.name)
            if stem is None:
                return [], "VALUE"
            if mode == "prefix":
                base = value + stem
            elif mode == "suffix":
                base = stem + value
            else:
                base = render_template(value, record, index)
            if not base or len(base) > 55:
                return [], "VALUE"
            candidate, serial = base, 1
            new_name = candidate + "." + ext
            while new_name in used:
                serial += 1
                candidate = base + "_" + str(serial)
                new_name = candidate + "." + ext
            if len(new_name) > 60 or not domain.valid_name(new_name):
                return [], "VALUE"
            used.add(new_name)
            plan.append((record, record.name, new_name))
        lines = ["RENAME id=%s old=%s new=%s" % (record.fid, old, new)
                 for record, old, new in plan]
        if dry == 0 and plan:
            snapshots = {}
            for record, _old, new in plan:
                snapshots[record.fid] = clone(record)
                record.name = new
                if dest is not None:
                    record.folder = dest
            self.journal.record(snapshots)
        lines.append("OK RENAME dry=%d changed=%d" % (dry, len(plan)))
        return lines, None

    def rollback(self, fields):
        """Revert a requested number of latest transactions."""
        code = shape(fields, (), ("steps",))
        if code:
            return [], code
        steps = 1
        if "steps" in fields:
            steps, code = lexer.parse_int(fields["steps"], 1, 1000)
            if code:
                return [], code
        if self.journal.count() == 0:
            return [], "EMPTY"
        actual = self.journal.rollback(steps, self.registry)
        return ["OK ROLLBACK steps=%d remaining=%d" % (actual, self.journal.count())], None
