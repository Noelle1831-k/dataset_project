"""Entity records and the in-memory store with linear-scan lookups."""


class Restaurant:
    def __init__(self, rid, name, cuisine, rating_bp, capacity):
        self.rid = rid
        self.name = name
        self.cuisine = cuisine
        self.rating_bp = rating_bp
        self.capacity = capacity


class Dish:
    def __init__(self, did, rid, name, price, score, prep):
        self.did = did
        self.rid = rid
        self.name = name
        self.price = price
        self.score = score
        self.prep = prep


class User:
    def __init__(self, uid, name, cuisine, budget):
        self.uid = uid
        self.name = name
        self.cuisine = cuisine
        self.budget = budget


class Order:
    def __init__(self, oid, uid, did, rid, qty, mode, subtotal, fee):
        self.oid = oid
        self.uid = uid
        self.did = did
        self.rid = rid
        self.qty = qty
        self.mode = mode
        self.subtotal = subtotal
        self.fee = fee
        self.total = subtotal + fee


class Store:
    def __init__(self):
        self.restaurants = []
        self.dishes = []
        self.users = []
        self.orders = []
        self.orders_placed = 0
        self.orders_cancelled = 0

    def find(self, bucket, keyname, key):
        for item in bucket:
            if getattr(item, keyname) == key:
                return item
        return None

    def restaurant(self, rid):
        return self.find(self.restaurants, "rid", rid)

    def dish(self, did):
        return self.find(self.dishes, "did", did)

    def user(self, uid):
        return self.find(self.users, "uid", uid)

    def order(self, oid):
        return self.find(self.orders, "oid", oid)

    def active_at(self, rid):
        count = 0
        for record in self.orders:
            if record.rid == rid:
                count += 1
        return count

    def orders_of_dish(self, did):
        hits = []
        for record in self.orders:
            if record.did == did:
                hits.append(record)
        return hits

    def orders_of_user(self, uid):
        hits = []
        for record in self.orders:
            if record.uid == uid:
                hits.append(record)
        return hits

    def drop_order(self, oid):
        kept = []
        removed = None
        for record in self.orders:
            if record.oid == oid and removed is None:
                removed = record
                continue
            kept.append(record)
        self.orders = kept
        return removed

    def totals(self):
        revenue = 0
        for record in self.orders:
            revenue += record.total
        return revenue
