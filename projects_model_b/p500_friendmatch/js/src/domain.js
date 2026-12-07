const MIN_AGE = 18;
const MAX_AGE = 99;
const STATUS_ACTIVE = "ACTIVE";
function buildProfile(pid, age, city, interests) {
  if (pid.length < 2 || pid.length > 12) throw new Error("BAD_ARG");
  if (age < MIN_AGE || age > MAX_AGE) throw new Error("BAD_ARG");
  if (city.length < 2 || city.length > 12) throw new Error("BAD_ARG");
  if (interests.length < 1 || interests.length > 8) throw new Error("BAD_ARG");
  return { pid, age, city, interests: interests.slice(), status: STATUS_ACTIVE };
}
function cloneProfile(profile) {
  if (profile === null || profile === undefined) return null;
  return { ...profile, interests: profile.interests.slice() };
}
function sharedCount(left, right) {
  let shared = 0;
  for (const value of left.interests) {
    if (right.interests.includes(value)) shared += 1;
  }
  return shared;
}
function compatibility(left, right) {
  const shared = sharedCount(left, right);
  const union = new Set([...left.interests, ...right.interests]).size;
  const interestBp = union === 0 ? 0 : Math.floor(10000 * shared / union);
  const ageComponent = Math.max(0, 3000 - 150 * Math.abs(left.age - right.age));
  const cityComponent = left.city === right.city ? 1000 : 0;
  return { score: Math.floor(interestBp * 60 / 100) + ageComponent + cityComponent, shared };
}
module.exports = { MIN_AGE, MAX_AGE, STATUS_ACTIVE, buildProfile, cloneProfile, sharedCount, compatibility };
