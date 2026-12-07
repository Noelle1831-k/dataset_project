"use strict";

const MAX_VEHICLES = 64;

class Vehicle {
    constructor(vid, speed, fuel, grip) {
        this.vid = vid;
        this.speed = speed;
        this.fuel = fuel;
        this.grip = grip;
        this.progress = 0;
        this.damage = 0;
        this.ticks = 0;
        this.finished = false;
        this.finish_time = 0;
    }

    clone() {
        const copy = new Vehicle(this.vid, this.speed, this.fuel, this.grip);
        copy.progress = this.progress;
        copy.damage = this.damage;
        copy.ticks = this.ticks;
        copy.finished = this.finished;
        copy.finish_time = this.finish_time;
        return copy;
    }
}

class Race {
    constructor() {
        this.initialized = false;
        this.track_len = 0;
        this.clock = 0;
        this.vehicles = new Map();
        this.order = [];
    }

    initialize(trackLength) {
        this.initialized = true;
        this.track_len = trackLength;
        this.clock = 0;
        this.vehicles = new Map();
        this.order = [];
    }

    add(vehicle) {
        if (this.vehicles.size >= MAX_VEHICLES) {
            return false;
        }
        this.vehicles.set(vehicle.vid, vehicle);
        this.order.push(vehicle.vid);
        return true;
    }

    get(vid) {
        return this.vehicles.get(vid);
    }

    allVehicles() {
        const result = [];
        for (let index = 0; index < this.order.length; index += 1) {
            const vehicle = this.vehicles.get(this.order[index]);
            if (vehicle !== undefined) {
                result.push(vehicle);
            }
        }
        return result;
    }

    clone() {
        const copy = new Race();
        copy.initialized = this.initialized;
        copy.track_len = this.track_len;
        copy.clock = this.clock;
        copy.order = this.order.slice();
        for (let index = 0; index < this.order.length; index += 1) {
            const vid = this.order[index];
            copy.vehicles.set(vid, this.vehicles.get(vid).clone());
        }
        return copy;
    }
}

module.exports = { MAX_VEHICLES, Vehicle, Race };
