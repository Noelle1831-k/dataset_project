"""Variable containers, sparse sample storage and deep snapshot/restore."""

from parser import is_name, SAMPLE_CAP, IDX_LIMIT


class Variable:
    def __init__(self, name, group):
        self.name = name
        self.group = group
        self.samples = []

    def count(self):
        return len(self.samples)

    def find_sample(self, index):
        for pos in range(len(self.samples)):
            if self.samples[pos][0] == index:
                return pos
        return -1

    def put_sample(self, index, value):
        pos = self.find_sample(index)
        if pos >= 0:
            self.samples[pos][1] = value
            return True
        if len(self.samples) >= SAMPLE_CAP:
            return False
        self.samples.append([index, value])
        self.sort_samples()
        return True

    def drop_sample(self, index):
        pos = self.find_sample(index)
        if pos < 0:
            return False
        del self.samples[pos]
        return True

    def sort_samples(self):
        self.samples.sort(key=lambda pair: pair[0])

    def value_map(self):
        table = {}
        for pair in self.samples:
            table[pair[0]] = pair[1]
        return table

    def sums(self):
        total = 0
        squares = 0
        for pair in self.samples:
            total += pair[1]
            squares += pair[1] * pair[1]
        return total, squares

    def mean_milli(self):
        if len(self.samples) == 0:
            return 0
        total, _ = self.sums()
        magnitude = abs(total) * 1000
        rounded = (2 * magnitude + len(self.samples)) // (2 * len(self.samples))
        if total < 0:
            rounded = -rounded
        return rounded

    def var_num(self):
        total, squares = self.sums()
        n = len(self.samples)
        return n * squares - total * total


class Store:
    def __init__(self):
        self.variables = []

    def lookup(self, name):
        for var in self.variables:
            if var.name == name:
                return var
        return None

    def create(self, name, group):
        if not is_name(name) or not is_name(group):
            return None
        if self.lookup(name) is not None:
            return None
        var = Variable(name, group)
        self.variables.append(var)
        return var

    def remove_sample(self, name, index):
        var = self.lookup(name)
        if var is None:
            return None
        if not var.drop_sample(index):
            return None
        return var

    def ordered(self):
        result = sorted(self.variables, key=lambda var: var.name)
        return result

    def groups(self):
        known = []
        for var in self.variables:
            if var.group not in known:
                known.append(var.group)
        return sorted(known)

    def total_samples(self):
        total = 0
        for var in self.variables:
            total += var.count()
        return total

    def snapshot(self):
        copy = Store()
        for var in self.variables:
            clone = Variable(var.name, var.group)
            for pair in var.samples:
                clone.samples.append([pair[0], pair[1]])
            copy.variables.append(clone)
        return copy

    def restore(self, snapshot):
        self.variables = []
        for var in snapshot.variables:
            clone = Variable(var.name, var.group)
            for pair in var.samples:
                clone.samples.append([pair[0], pair[1]])
            self.variables.append(clone)
