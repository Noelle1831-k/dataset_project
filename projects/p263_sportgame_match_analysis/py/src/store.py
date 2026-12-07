from parser import AppError


class StoreError(AppError):
    pass


def make_match(fields):
    return {
        "id": fields["id"],
        "sport": fields["sport"],
        "player": fields["player"],
        "goals": fields["goals"],
        "assists": fields["assists"],
        "minutes": fields["minutes"],
        "rating": fields["rating"],
    }


def copy_match(record):
    return {
        "id": record["id"],
        "sport": record["sport"],
        "player": record["player"],
        "goals": record["goals"],
        "assists": record["assists"],
        "minutes": record["minutes"],
        "rating": record["rating"],
    }


class Store:
    def __init__(self):
        self._records = {}

    def add(self, record):
        key = record["id"]
        if key in self._records:
            raise StoreError("EXISTS")
        self._records[key] = copy_match(record)

    def get(self, key):
        return self._records.get(key)

    def replace(self, record):
        key = record["id"]
        if key not in self._records:
            raise StoreError("NOT_FOUND")
        self._records[key] = copy_match(record)

    def remove(self, key):
        if key not in self._records:
            raise StoreError("NOT_FOUND")
        del self._records[key]

    def all(self):
        return [self._records[key] for key in sorted(self._records)]

    def size(self):
        return len(self._records)
