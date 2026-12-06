"""In-memory entity containers and state primitives."""

MAX_SITES = 200
MAX_TRIPS = 100
MAX_VISITS = 120
HISTORY_LIMIT = 512


class State:
    def __init__(self):
        self.sites = {}
        self.trips = {}
        self.history = []

    def site(self, site_id):
        return self.sites.get(site_id)

    def trip(self, trip_id):
        return self.trips.get(trip_id)

    def add_site(self, record):
        self.sites[record["id"]] = record
        return record

    def add_trip(self, record):
        self.trips[record["id"]] = record
        return record

    def drop_site(self, site_id):
        if site_id in self.sites:
            del self.sites[site_id]

    def drop_trip(self, trip_id):
        if trip_id in self.trips:
            del self.trips[trip_id]

    def visit_count(self, trip):
        return len(trip["visits"])

    def find_visit(self, trip, site_id):
        for visit in trip["visits"]:
            if visit["site"] == site_id:
                return visit
        return None

    def day_load(self, trip, day):
        load = 0
        for visit in trip["visits"]:
            if visit["day"] == day:
                site = self.site(visit["site"])
                if site is not None:
                    load += site["duration"]
        return load

    def spent(self, trip):
        total = 0
        for visit in trip["visits"]:
            site = self.site(visit["site"])
            if site is not None:
                total += site["fee"]
        return total

    def record(self, entry):
        self.history.append(entry)
        if len(self.history) > HISTORY_LIMIT:
            del self.history[0]

    def pop_record(self):
        if not self.history:
            return None
        return self.history.pop()

    def site_list(self):
        return [self.sites[key] for key in self.sites]

    def trip_list(self):
        return [self.trips[key] for key in self.trips]
