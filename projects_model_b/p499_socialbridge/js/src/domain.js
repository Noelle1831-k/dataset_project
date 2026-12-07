"use strict";

const ROLE_STUDENT = "student";
const ROLE_PRO = "pro";
const ROLES = [ROLE_STUDENT, ROLE_PRO];
const REQUEST_PENDING = "pending";
const REQUEST_ACCEPTED = "accepted";
const REQUEST_DECLINED = "declined";
const MAX_YOE = 60;
const MAX_CAPACITY = 10;

function buildProfile(uid, name, role, field, city, yoe, capacity) {
  if (role === ROLE_STUDENT) {
    if (yoe !== 0 || capacity !== 0) {
      throw new Error("students require yoe=0 and capacity=0");
    }
  } else if (yoe < 0 || yoe > MAX_YOE || capacity < 0 || capacity > MAX_CAPACITY) {
    throw new Error("professional values are out of range");
  }
  return { id: uid, name, role, field, city, yoe, capacity, active: true };
}

function buildRequest(rid, mentor, mentee) {
  return { rid, mentor, mentee, status: REQUEST_PENDING };
}

function profileScore(profile, accepted, declined) {
  const value = 100 * profile.yoe + 10 * profile.capacity + 5 * accepted - 2 * declined;
  return value > 0 ? value : 0;
}

function formatProfileRow(profile, accepted, declined) {
  return `id=${profile.id} name=${profile.name} role=${profile.role} field=${profile.field} ` +
    `city=${profile.city} yoe=${profile.yoe} capacity=${profile.capacity} ` +
    `accepted=${accepted} declined=${declined} score=${profileScore(profile, accepted, declined)}`;
}

module.exports = {
  ROLE_STUDENT, ROLE_PRO, ROLES, REQUEST_PENDING, REQUEST_ACCEPTED,
  REQUEST_DECLINED, MAX_YOE, MAX_CAPACITY,
  buildProfile, buildRequest, profileScore, formatProfileRow,
};
