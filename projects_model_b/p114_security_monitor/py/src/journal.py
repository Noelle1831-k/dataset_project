from lexer import LexError


class JournalLog:
    def __init__(self):
        self.states = [{}]
        self.version = 0

    def commit(self, state):
        self.version += 1
        del self.states[self.version:]
        self.states.append(state)

    def rollback(self, target):
        if target < 0 or target > self.version or target >= len(self.states):
            raise LexError("NO_REV")
        state = self.states[target]
        self.states = self.states[:target + 1]
        self.version = target
        return state

    def revisions(self):
        return self.version + 1

    def latest(self):
        return self.states[self.version]
