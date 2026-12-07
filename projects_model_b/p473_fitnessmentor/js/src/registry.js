// Indexed collections with stable lookup and aggregate counters.
function createRegistry() {
  const profiles = new Map();
  const exercises = new Map();

  function getProfile(user) {
    return profiles.get(user);
  }

  function upsertProfile(profile) {
    profiles.set(profile.user, profile);
  }

  function removeProfile(user) {
    return profiles.delete(user);
  }

  function addExercise(exercise) {
    exercises.set(exercise.ex, exercise);
  }

  function getExercise(ex) {
    return exercises.get(ex);
  }

  function truncateExercises(count) {
    const ordered = Array.from(exercises.values()).slice(0, count);
    exercises.clear();
    for (const exercise of ordered) {
      exercises.set(exercise.ex, exercise);
    }
  }

  function profileCount() {
    return profiles.size;
  }

  function exerciseCount() {
    return exercises.size;
  }

  function orderedProfiles() {
    return Array.from(profiles.values()).sort((left, right) => {
      if (left.user < right.user) {
        return -1;
      }
      if (left.user > right.user) {
        return 1;
      }
      return 0;
    });
  }

  function exerciseValues() {
    return Array.from(exercises.values());
  }

  return {
    getProfile, upsertProfile, removeProfile, addExercise, getExercise,
    truncateExercises, profileCount, exerciseCount, orderedProfiles, exerciseValues,
  };
}

module.exports = { createRegistry };
