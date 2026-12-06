from parser import TODAY


class Document:
    __slots__ = ("id", "dtype", "amount", "due", "tag")

    def __init__(self, doc_id, dtype, amount, due, tag):
        self.id = doc_id
        self.dtype = dtype
        self.amount = amount
        self.due = due
        self.tag = tag

    def copy(self):
        return Document(self.id, self.dtype, self.amount, self.due, self.tag)

    def status(self):
        return "ACTIVE" if self.due >= TODAY else "EXPIRED"

    def line(self):
        return "DOC %s %s %d %d %s %s" % (
            self.id, self.dtype, self.amount, self.due, self.tag, self.status()
        )


class Store:
    def __init__(self):
        self.docs = []

    def find(self, doc_id):
        index = 0
        while index < len(self.docs):
            if self.docs[index].id == doc_id:
                return index
            index += 1
        return -1

    def get(self, doc_id):
        index = self.find(doc_id)
        if index < 0:
            return None
        return self.docs[index]

    def contains(self, doc_id):
        return self.find(doc_id) >= 0

    def add(self, doc):
        self.docs.append(doc)

    def remove_at(self, index):
        return self.docs.pop(index)

    def snapshot(self):
        return [doc.copy() for doc in self.docs]

    def restore(self, snapshot):
        self.docs = [doc.copy() for doc in snapshot]

    def count(self):
        return len(self.docs)
