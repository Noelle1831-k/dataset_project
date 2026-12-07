"use strict";
// Entity containers, constructors and indexed lookup.
const MAX_INSTRUCTORS = 64;
const MAX_CLASSES = 64;
const MAX_BOOKINGS = 20;

function newState(cash) {
  return { cash: cash, instructors: [], classes: [], payroll: 0 };
}

function findInstructor(state, instructorId) {
  for (const item of state.instructors) {
    if (item.id === instructorId) {
      return item;
    }
  }
  return null;
}

function findClass(state, classId) {
  for (const item of state.classes) {
    if (item.id === classId) {
      return item;
    }
  }
  return null;
}

function addInstructor(state, instructorId, name, skill, rate) {
  state.instructors.push({
    id: instructorId, name: name, skill: skill, rate: rate,
    sessions: 0, revenue: 0, qualitySum: 0,
  });
  return state.instructors[state.instructors.length - 1];
}

function addClass(state, classId, title, instructorId, price, capacity) {
  state.classes.push({
    id: classId, title: title, instructorId: instructorId,
    price: price, capacity: capacity, bookings: [],
    sessions: 0, revenue: 0, students: 0, qualitySum: 0,
  });
  return state.classes[state.classes.length - 1];
}

function bookedCount(record) {
  return record.bookings.length;
}

module.exports = {
  MAX_INSTRUCTORS, MAX_CLASSES, MAX_BOOKINGS, newState,
  findInstructor, findClass, addInstructor, addClass, bookedCount,
};
