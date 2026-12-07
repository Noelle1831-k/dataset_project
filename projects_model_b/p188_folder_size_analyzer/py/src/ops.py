"""Stateful mutation operations with validation and policy enforcement."""
from lexer import (CAPACITY, ERR_BAD_ARG, MAX_FILES, MAX_SIZE, decode_int,
                   require_keys, valid_id)
from domain import ROOT, check_linkage, make_folder


class OperationEngine:
    """Applies REGISTER / UPDATE / REMOVE / ROLLBACK against registry+journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        err = require_keys(args, ("id", "size", "files"), ("parent",))
        if err:
            return [err]
        fid = args["id"]
        size = decode_int(args["size"], MAX_SIZE)
        files = decode_int(args["files"], MAX_FILES)
        parent = args.get("parent", ROOT)
        if not valid_id(fid):
            return [ERR_BAD_ARG]
        if size is None or files is None:
            return [ERR_BAD_ARG]
        if parent != ROOT and not valid_id(parent):
            return [ERR_BAD_ARG]
        if self.registry.lookup(fid) is not None:
            return ["ERR EXISTS"]
        link_err = check_linkage(self.registry.lookup, fid, parent)
        if link_err:
            return [link_err]
        if self.registry.count() >= CAPACITY:
            return ["ERR CAPACITY"]
        folder = make_folder(fid, parent, size, files)
        self.registry.add(folder)
        self.journal.record_add(folder)
        return ["OK REGISTER id=%s size=%d files=%d total=%d"
                % (fid, size, files, self.registry.count())]

    def update(self, args):
        err = require_keys(args, ("id", "size", "files"))
        if err:
            return [err]
        fid = args["id"]
        size = decode_int(args["size"], MAX_SIZE)
        files = decode_int(args["files"], MAX_FILES)
        if not valid_id(fid) or size is None or files is None:
            return [ERR_BAD_ARG]
        folder = self.registry.lookup(fid)
        if folder is None:
            return ["ERR NOT_FOUND"]
        old_size, old_files = folder.size, folder.files
        self.registry.update(fid, size, files)
        self.journal.record_update(folder, old_size, old_files)
        return ["OK UPDATE id=%s size=%d files=%d total=%d"
                % (fid, size, files, self.registry.count())]

    def remove(self, args):
        err = require_keys(args, ("id",))
        if err:
            return [err]
        fid = args["id"]
        if not valid_id(fid):
            return [ERR_BAD_ARG]
        folder = self.registry.lookup(fid)
        if folder is None:
            return ["ERR NOT_FOUND"]
        self.registry.remove(fid)
        self.journal.record_remove(folder)
        return ["OK REMOVE id=%s remaining=%d" % (fid, self.registry.count())]

    def rollback(self, args):
        err = require_keys(args, ("n",))
        if err:
            return [err]
        steps = decode_int(args["n"], 2048)
        if steps is None:
            return [ERR_BAD_ARG]
        reverted, rb_err = self.journal.rollback(steps, self.registry)
        if rb_err:
            return [rb_err]
        return ["OK ROLLBACK reverted=%d journal=%d" % (reverted, self.journal.length())]
