"""Indexed artifact repository and aggregate counters."""


class Registry:
    def __init__(self, state):
        self.state = state

    def bind(self, state):
        """Attach the registry to a restored state object."""
        self.state = state

    def find(self, ident):
        """Look up an artifact by its monotonically assigned id."""
        for item in self.state.finds:
            if item.ident == ident:
                return item
        return None

    def add(self, artifact):
        self.state.finds.append(artifact)
        return artifact

    def collect(self, artifact):
        """Mark a find collected and fold its weight/value into cargo."""
        artifact.collected = True
        self.state.cargo_count += 1
        self.state.cargo_weight += artifact.weight
        self.state.cargo_value += artifact.value
        return self.state.cargo_count

    def archive(self, record):
        self.state.runs.append(record)
        return len(self.state.runs)

    def counters(self):
        """Expose compact counters for reports and state lines."""
        state = self.state
        return (len(state.finds), len(state.runs), state.dives,
                state.cargo_count, state.cargo_weight, state.cargo_value)
