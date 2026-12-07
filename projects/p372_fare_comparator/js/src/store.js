const { MAX_PLANS, MAX_TRIPS } = require("./parser");

class Store {
  constructor() {
    this.plans = new Map();
    this.trips = new Map();
  }

  planCount() {
    return this.plans.size;
  }

  tripCount() {
    return this.trips.size;
  }

  getPlan(planId) {
    return this.plans.get(planId);
  }

  hasPlan(planId) {
    return this.plans.has(planId);
  }

  putPlan(plan) {
    if (!this.plans.has(plan.id) && this.plans.size >= MAX_PLANS) {
      return "FULL";
    }
    this.plans.set(plan.id, plan);
    return null;
  }

  removePlan(planId) {
    if (!this.plans.has(planId)) {
      return "NOT_FOUND";
    }
    this.plans.delete(planId);
    return null;
  }

  allPlans() {
    return Array.from(this.plans.values());
  }

  getTrip(tripId) {
    return this.trips.get(tripId);
  }

  addTrip(trip) {
    if (this.trips.has(trip.id)) {
      return "DUPLICATE";
    }
    if (this.trips.size >= MAX_TRIPS) {
      return "FULL";
    }
    this.trips.set(trip.id, trip);
    return null;
  }

  removeTrip(tripId) {
    if (!this.trips.has(tripId)) {
      return "NOT_FOUND";
    }
    this.trips.delete(tripId);
    return null;
  }

  allTrips() {
    return Array.from(this.trips.values());
  }
}

module.exports = { Store };
