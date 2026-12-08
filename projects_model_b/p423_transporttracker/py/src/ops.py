"""Stateful domain operations, policy rules and journaled mutations."""

import domain
import lexer


class OperationEngine:
    """Applies validated mutations to a repository while journaling snapshots."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, args):
        if len(args) != 4:
            raise lexer.LexError(lexer.ERR_SYNTAX, "REGISTER")
        vid = lexer.decode_word(args[0], 1, 24)
        mode = args[1]
        if mode not in domain.MODES:
            raise lexer.LexError(lexer.ERR_BADARG, mode)
        route = lexer.decode_word(args[2], 1, 16)
        capacity = lexer.decode_int(args[3], domain.CAP_MIN, domain.CAP_MAX)
        if self.repo.has(vid):
            raise lexer.LexError(lexer.ERR_EXISTS, vid)
        vehicle = domain.Vehicle(vid, mode, route, capacity)
        self.journal.record(vid, None)
        self.repo.insert(vehicle)
        return ["OK REGISTER " + vid]

    def update(self, args):
        if len(args) != 4:
            raise lexer.LexError(lexer.ERR_SYNTAX, "UPDATE")
        vid = lexer.decode_word(args[0], 1, 24)
        vehicle = self.repo.get(vid)
        if vehicle is None:
            raise lexer.LexError(lexer.ERR_NOTFOUND, vid)
        stop = lexer.decode_int(args[1], domain.MIN_STOP_INDEX, domain.MAX_STOP_INDEX)
        delay = lexer.decode_int(args[2], domain.MIN_DELAY_SEC, domain.MAX_DELAY_SEC)
        passengers = lexer.decode_int(args[3], 0, vehicle.capacity)
        if not domain.passengers_fit(vehicle, passengers):
            raise lexer.LexError(lexer.ERR_BADARG, args[3])
        self.journal.record(vid, vehicle.clone())
        vehicle.stop_index = stop
        vehicle.delay_sec = delay
        vehicle.passengers = passengers
        status = domain.status_of(vehicle)
        score = domain.score_of(vehicle)
        return ["OK UPDATE {0} {1} {2}".format(vid, status, score)]

    def remove(self, args):
        if len(args) != 1:
            raise lexer.LexError(lexer.ERR_SYNTAX, "REMOVE")
        vid = lexer.decode_word(args[0], 1, 24)
        old = self.repo.get(vid)
        if old is None:
            raise lexer.LexError(lexer.ERR_NOTFOUND, vid)
        self.journal.record(vid, old.clone())
        self.repo.drop(vid)
        return ["OK REMOVE " + vid]

    def rollback(self, args):
        if len(args) != 1:
            raise lexer.LexError(lexer.ERR_SYNTAX, "ROLLBACK")
        count = lexer.decode_int(args[0], 1, lexer.MAX_ROLLBACK)
        pending = self.journal.remaining()
        if pending == 0:
            raise lexer.LexError(lexer.ERR_EMPTY, "journal")
        if count > pending:
            raise lexer.LexError(lexer.ERR_RANGE, args[0])
        restored = self.journal.replay(count, self.repo)
        left = self.journal.remaining()
        return ["OK ROLLBACK {0} {1}".format(restored, left)]
