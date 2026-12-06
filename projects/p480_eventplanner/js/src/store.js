"use strict";

const MAX_VENDORS = 256;
const MAX_EVENTS = 128;

function make_vendor(vid, category, name, price, capacity, rating, tags) {
  return {
    vid: vid,
    category: category,
    name: name,
    price: price,
    capacity: capacity,
    rating: rating,
    tags: tags,
  };
}

function make_event(eid, etype, guests, budget, date, reqs) {
  return {
    eid: eid,
    etype: etype,
    guests: guests,
    budget: budget,
    date: date,
    reqs: reqs.slice(),
  };
}

class Store {
  constructor() {
    this.vendors = {};
    this.events = {};
  }

  add_vendor(vendor) {
    if (Object.keys(this.vendors).length >= MAX_VENDORS) {
      return false;
    }
    if (this.vendors[vendor.vid] !== undefined) {
      return false;
    }
    this.vendors[vendor.vid] = vendor;
    return true;
  }

  add_event(event) {
    if (Object.keys(this.events).length >= MAX_EVENTS) {
      return false;
    }
    if (this.events[event.eid] !== undefined) {
      return false;
    }
    this.events[event.eid] = event;
    return true;
  }

  vendor(vid) {
    return this.vendors[vid];
  }

  event(eid) {
    return this.events[eid];
  }

  vendor_count() {
    return Object.keys(this.vendors).length;
  }
}

function snapshot(store) {
  const vendors = {};
  Object.keys(store.vendors).forEach(function (key) {
    const v = store.vendors[key];
    vendors[key] = make_vendor(v.vid, v.category, v.name, v.price,
                               v.capacity, v.rating, v.tags);
  });
  const events = {};
  Object.keys(store.events).forEach(function (key) {
    const e = store.events[key];
    events[key] = make_event(e.eid, e.etype, e.guests, e.budget, e.date, e.reqs);
  });
  return { vendors: vendors, events: events };
}

function restore(store, snap) {
  store.vendors = snap.vendors;
  store.events = snap.events;
}

module.exports = {
  MAX_VENDORS,
  MAX_EVENTS,
  make_vendor,
  make_event,
  Store,
  snapshot,
  restore,
};
