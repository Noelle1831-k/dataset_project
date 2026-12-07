from parser import MAX_PLANS, MAX_TRIPS


class Store:
    def __init__(self):
        self.plans = {}
        self.trips = {}

    def plan_count(self):
        return len(self.plans)

    def trip_count(self):
        return len(self.trips)

    def get_plan(self, plan_id):
        return self.plans.get(plan_id)

    def has_plan(self, plan_id):
        return plan_id in self.plans

    def put_plan(self, plan):
        if plan["id"] not in self.plans and len(self.plans) >= MAX_PLANS:
            return "FULL"
        self.plans[plan["id"]] = plan
        return None

    def remove_plan(self, plan_id):
        if plan_id not in self.plans:
            return "NOT_FOUND"
        del self.plans[plan_id]
        return None

    def all_plans(self):
        return list(self.plans.values())

    def get_trip(self, trip_id):
        return self.trips.get(trip_id)

    def add_trip(self, trip):
        if trip["id"] in self.trips or len(self.trips) >= MAX_TRIPS:
            return "FULL" if len(self.trips) >= MAX_TRIPS else "DUPLICATE"
        self.trips[trip["id"]] = trip
        return None

    def remove_trip(self, trip_id):
        if trip_id not in self.trips:
            return "NOT_FOUND"
        del self.trips[trip_id]
        return None

    def all_trips(self):
        return list(self.trips.values())

    def clear(self):
        self.plans.clear()
        self.trips.clear()
