#include "app.h"

Store *store_create(void) {
  Store *state = (Store *)calloc(1, sizeof(Store));
  if (state == NULL) {
    return NULL;
  }
  state->athlete_count = 0;
  state->exercise_count = 0;
  state->injury_count = 0;
  return state;
}

void store_destroy(Store *state) {
  free(state);
}

Athlete *get_athlete(Store *state, const char *aid) {
  int index;
  for (index = 0; index < state->athlete_count; index += 1) {
    if (strcmp(state->athletes[index].aid, aid) == 0) {
      return &state->athletes[index];
    }
  }
  return NULL;
}

Exercise *get_exercise(Store *state, const char *eid) {
  int index;
  for (index = 0; index < state->exercise_count; index += 1) {
    if (strcmp(state->exercises[index].eid, eid) == 0) {
      return &state->exercises[index];
    }
  }
  return NULL;
}

Injury *get_injury(Store *state, const char *iid) {
  int index;
  for (index = 0; index < state->injury_count; index += 1) {
    if (strcmp(state->injuries[index].iid, iid) == 0) {
      return &state->injuries[index];
    }
  }
  return NULL;
}

int add_athlete(Store *state, const Athlete *athlete) {
  if (state->athlete_count >= MAX_ATHLETES) {
    return 0;
  }
  state->athletes[state->athlete_count] = *athlete;
  state->athlete_count += 1;
  return 1;
}

int add_exercise(Store *state, const Exercise *exercise) {
  if (state->exercise_count >= MAX_EXERCISES) {
    return 0;
  }
  state->exercises[state->exercise_count] = *exercise;
  state->exercise_count += 1;
  return 1;
}

int add_injury(Store *state, const Injury *injury) {
  if (state->injury_count >= MAX_INJURIES) {
    return 0;
  }
  state->injuries[state->injury_count] = *injury;
  state->injury_count += 1;
  return 1;
}

void remove_athlete(Store *state, const char *aid) {
  int index;
  for (index = 0; index < state->athlete_count; index += 1) {
    if (strcmp(state->athletes[index].aid, aid) == 0) {
      memmove(&state->athletes[index], &state->athletes[index + 1],
              sizeof(Athlete) * (size_t)(state->athlete_count - index - 1));
      state->athlete_count -= 1;
      return;
    }
  }
}

void remove_exercise(Store *state, const char *eid) {
  int index;
  for (index = 0; index < state->exercise_count; index += 1) {
    if (strcmp(state->exercises[index].eid, eid) == 0) {
      memmove(&state->exercises[index], &state->exercises[index + 1],
              sizeof(Exercise) * (size_t)(state->exercise_count - index - 1));
      state->exercise_count -= 1;
      return;
    }
  }
}

void remove_injury(Store *state, const char *iid) {
  int index;
  for (index = 0; index < state->injury_count; index += 1) {
    if (strcmp(state->injuries[index].iid, iid) == 0) {
      memmove(&state->injuries[index], &state->injuries[index + 1],
              sizeof(Injury) * (size_t)(state->injury_count - index - 1));
      state->injury_count -= 1;
      return;
    }
  }
}

static int compare_injuries(const void *left, const void *right) {
  const Injury *a = *(const Injury * const *)left;
  const Injury *b = *(const Injury * const *)right;
  return strcmp(a->iid, b->iid);
}

static int compare_athletes(const void *left, const void *right) {
  const Athlete *a = *(const Athlete * const *)left;
  const Athlete *b = *(const Athlete * const *)right;
  return strcmp(a->aid, b->aid);
}

static int compare_exercises(const void *left, const void *right) {
  const Exercise *a = *(const Exercise * const *)left;
  const Exercise *b = *(const Exercise * const *)right;
  return strcmp(a->eid, b->eid);
}

int injuries_of(Store *state, const char *aid, Injury **out, int cap) {
  int index;
  int count = 0;
  for (index = 0; index < state->injury_count; index += 1) {
    if (strcmp(state->injuries[index].aid, aid) != 0) {
      continue;
    }
    if (count >= cap) {
      break;
    }
    out[count] = &state->injuries[index];
    count += 1;
  }
  qsort(out, (size_t)count, sizeof(Injury *), compare_injuries);
  return count;
}

int athletes_of(Store *state, const char *sport, Athlete **out, int cap) {
  int index;
  int count = 0;
  for (index = 0; index < state->athlete_count; index += 1) {
    if (strcmp(state->athletes[index].sport, sport) != 0) {
      continue;
    }
    if (count >= cap) {
      break;
    }
    out[count] = &state->athletes[index];
    count += 1;
  }
  qsort(out, (size_t)count, sizeof(Athlete *), compare_athletes);
  return count;
}

int exercises_of(Store *state, const char *sport, Exercise **out, int cap) {
  int index;
  int count = 0;
  for (index = 0; index < state->exercise_count; index += 1) {
    if (strcmp(state->exercises[index].sport, sport) != 0) {
      continue;
    }
    if (count >= cap) {
      break;
    }
    out[count] = &state->exercises[index];
    count += 1;
  }
  qsort(out, (size_t)count, sizeof(Exercise *), compare_exercises);
  return count;
}
