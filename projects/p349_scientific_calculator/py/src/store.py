MAX_VARS = 256


class Store:
    def __init__(self):
        self.variables = {}

    def size(self):
        return len(self.variables)

    def contains(self, name):
        return name in self.variables

    def get(self, name):
        return self.variables.get(name)

    def set(self, name, value):
        if name not in self.variables and len(self.variables) >= MAX_VARS:
            return False
        self.variables[name] = value
        return True

    def delete(self, name):
        if name not in self.variables:
            return False
        del self.variables[name]
        return True

    def names(self):
        ordered = []
        for name in self.variables:
            ordered.append(name)
        ordered.sort()
        return ordered

    def values(self):
        ordered = []
        for name in self.names():
            ordered.append((name, self.variables[name]))
        return ordered

    def total(self):
        result = 0
        for value in self.variables.values():
            result += value
        return result

    def minimum(self):
        return min(self.variables.values())

    def maximum(self):
        return max(self.variables.values())
