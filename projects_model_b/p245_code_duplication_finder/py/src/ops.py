"""Stateful domain operations, policy checks and scan orchestration."""

from domain import (DEFAULT_MIN_BLOCK, MAX_BLOCK_RECORDS, MAX_FILES,
                    MAX_HISTORY, MAX_MIN_BLOCK, MAX_TOKENS, MIN_BLOCK,
                    make_source_file)
from lexer import (Fault, parse_int, parse_name, parse_optional, parse_tokens,
                   read_pairs)
from metrics import summarize
import search


class OperationEngine:
    """Mutates the repository and owns the most recent scan snapshot."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal
        self.blocks = []
        self.scan_min = 0
        self.truncated = False

    def _invalidate(self):
        self.blocks = []
        self.scan_min = 0
        self.truncated = False

    def _token_ids(self, raw):
        words = parse_tokens(raw, MAX_TOKENS)
        ids = [self.repo.intern(word) for word in words]
        if any(ident < 0 for ident in ids):
            raise Fault("ERR RANGE")
        return ids

    def handle_register(self, args):
        fields = read_pairs(args, {"file", "tokens"}, {"file", "tokens"})
        name = parse_name(fields["file"])
        if self.repo.has(name):
            raise Fault("ERR DUPLICATE")
        if self.repo.size() >= MAX_FILES:
            raise Fault("ERR RANGE")
        ids = self._token_ids(fields["tokens"])
        self.journal.record("REGISTER", name, [])
        self.repo.add(make_source_file(name, ids))
        self._invalidate()
        return ["OK REGISTER file={} tokens={}".format(name, len(ids))]

    def handle_update(self, args):
        fields = read_pairs(args, {"file", "tokens"}, {"file", "tokens"})
        name = parse_name(fields["file"])
        entry = self.repo.get(name)
        if entry is None:
            raise Fault("ERR NOT_FOUND")
        ids = self._token_ids(fields["tokens"])
        self.journal.record("UPDATE", name, entry.copy_ids())
        self.repo.set_tokens(name, ids)
        self._invalidate()
        return ["OK UPDATE file={} tokens={}".format(name, len(ids))]

    def handle_remove(self, args):
        fields = read_pairs(args, {"file"}, {"file"})
        name = parse_name(fields["file"])
        entry = self.repo.get(name)
        if entry is None:
            raise Fault("ERR NOT_FOUND")
        self.journal.record("REMOVE", name, entry.copy_ids())
        self.repo.drop(name)
        self._invalidate()
        return ["OK REMOVE file={}".format(name)]

    def handle_scan(self, args):
        fields = read_pairs(args, {"minlen"}, set())
        size = parse_optional(fields, "minlen", DEFAULT_MIN_BLOCK, MIN_BLOCK,
                              MAX_MIN_BLOCK)
        files = self.repo.files_in_order()
        self.blocks, self.truncated = search.detect_blocks(
            files, size, MAX_BLOCK_RECORDS, self.repo.word)
        self.scan_min = size
        pairs = len(files) * (len(files) - 1) // 2
        return ["OK SCAN files={} pairs={} blocks={} truncated={}".format(
            len(files), pairs, len(self.blocks), int(self.truncated))]

    def handle_filter(self, args):
        if self.scan_min == 0:
            raise Fault("ERR NO_SCAN")
        fields = read_pairs(args, {"file", "minlen"}, {"file"})
        name = parse_name(fields["file"])
        if not self.repo.has(name):
            raise Fault("ERR NOT_FOUND")
        size = parse_optional(fields, "minlen", self.scan_min, MIN_BLOCK,
                              MAX_MIN_BLOCK)
        chosen = search.filter_blocks(self.blocks, name, size)
        lines = ["OK FILTER file={} minlen={} blocks={}".format(
            name, size, len(chosen))]
        lines.extend(block.render() for block in chosen)
        return lines

    def handle_report(self, args):
        if self.scan_min == 0:
            raise Fault("ERR NO_SCAN")
        fields = read_pairs(args, {"top"}, set())
        top = parse_optional(fields, "top", 5, 1, 50)
        chosen = search.top_blocks(self.blocks, top)
        lines = ["OK REPORT top={} blocks={} total={}".format(
            top, len(chosen), len(self.blocks))]
        lines.extend(block.render() for block in chosen)
        return lines

    def handle_rollback(self, args):
        fields = read_pairs(args, {"n"}, {"n"})
        if self.journal.depth() == 0:
            raise Fault("ERR EMPTY")
        count = parse_int(fields["n"], 1, MAX_HISTORY)
        if count > self.journal.depth():
            raise Fault("ERR RANGE")
        remaining = self.journal.rollback(count, self.repo)
        self._invalidate()
        return ["OK ROLLBACK reverted={} remaining={} files={}".format(
            count, remaining, self.repo.size())]

    def handle_metrics(self, args):
        read_pairs(args, set(), set())
        if self.scan_min == 0:
            raise Fault("ERR NO_SCAN")
        return summarize(self.repo.files_in_order(), self.blocks)
