"use strict";

const MAX_SITES = 200;
const MAX_TRIPS = 100;
const MAX_VISITS = 120;
const HISTORY_LIMIT = 512;

class State {
  constructor() {
    this.sites = new Map();
    this.trips = new Map();
    this.history = [];
  }

  site(siteId) {
    return this.sites.get(siteId);
  }

  trip(tripId) {
    return this.trips.get(tripId);
  }

  addSite(record) {
    this.sites.set(record.id, record);
    return record;
  }

  addTrip(record) {
    this.trips.set(record.id, record);
    return record;
  }

  dropSite(siteId) {
    this.sites.delete(siteId);
  }

  dropTrip(tripId) {
    this.trips.delete(tripId);
  }

  visitCount(trip) {
    return trip.visits.length;
  }

  findVisit(trip, siteId) {
    for (const visit of trip.visits) {
      if (visit.site === siteId) {
        return visit;
      }
    }
    return null;
  }

  dayLoad(trip, day) {
    let load = 0;
    for (const visit of trip.visits) {
      if (visit.day === day) {
        const site = this.site(visit.site);
        if (site !== undefined) {
          load += site.duration;
        }
      }
    }
    return load;
  }

  spent(trip) {
    let total = 0;
    for (const visit of trip.visits) {
      const site = this.site(visit.site);
      if (site !== undefined) {
        total += site.fee;
      }
    }
    return total;
  }

  record(entry) {
    this.history.push(entry);
    if (this.history.length > HISTORY_LIMIT) {
      this.history.shift();
    }
  }

  popRecord() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }

  siteList() {
    const list = [];
    for (const site of this.sites.values()) {
      list.push(site);
    }
    return list;
  }

  tripList() {
    const list = [];
    for (const trip of this.trips.values()) {
      list.push(trip);
    }
    return list;
  }
}

module.exports = { State, MAX_SITES, MAX_TRIPS, MAX_VISITS, HISTORY_LIMIT };
