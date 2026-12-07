"""Transaction journal holding registry snapshots for rollback."""

import domain


class Journal:
    """Bounded stack of pre-mutation snapshots."""

    def __init__(self, limit=domain.JOURNAL_LIMIT):
        self.limit = limit
        self.states = []

    def push(self, snapshot):
        """Record the state that the next mutation is about to replace."""
        self.states.append(snapshot)
        if len(self.states) > 4 * self.limit:
            del self.states[0]

    def length(self):
        """Number of replayable steps."""
        return len(self.states)

    def is_empty(self):
        """True when nothing has been journaled yet."""
        return len(self.states) == 0

    def rewind(self, steps):
        """Pop `steps` snapshots and return the oldest one popped."""
        target = self.states[-steps]
        del self.states[-steps:]
        return target
