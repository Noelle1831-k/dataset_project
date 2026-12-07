class History:
    def __init__(self, capacity=64):
        self.capacity = capacity
        self.entries = []

    def push(self, label, snapshot):
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append((label, snapshot))

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        return len(self.entries)

    def peek(self):
        if not self.entries:
            return None
        return self.entries[-1]

    def resize(self, capacity):
        self.capacity = max(1, capacity)
        while len(self.entries) > self.capacity:
            self.entries.pop(0)

    def clear(self):
        self.entries = []
