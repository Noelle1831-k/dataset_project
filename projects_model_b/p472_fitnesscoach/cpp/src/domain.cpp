#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
static const char *MUSCLE_NAMES[] = {"CHEST", "BACK", "LEGS", "CORE", "ARMS", "CARDIO"};
static const char *GOAL_NAMES[] = {"STRENGTH", "FATLOSS", "ENDURANCE", "MOBILITY"};
static const char *EQUIP_NAMES[] = {"NONE", "DB", "BAR", "MACH", "CARDIO", "ANY"};

const char *muscle_name(Muscle muscle) { return MUSCLE_NAMES[static_cast<int>(muscle)]; }
const char *goal_name(Goal goal) { return GOAL_NAMES[static_cast<int>(goal)]; }
const char *equip_name(Equip equip) { return EQUIP_NAMES[static_cast<int>(equip)]; }

bool muscle_from(const string &text, Muscle &out) {
    for (int i = 0; i < 6; ++i) {
        if (text == MUSCLE_NAMES[i]) { out = static_cast<Muscle>(i); return true; }
    }
    return false;
}

bool goal_from(const string &text, Goal &out) {
    for (int i = 0; i < 4; ++i) {
        if (text == GOAL_NAMES[i]) { out = static_cast<Goal>(i); return true; }
    }
    return false;
}

bool equip_from(const string &text, Equip &out) {
    for (int i = 0; i < 6; ++i) {
        if (text == EQUIP_NAMES[i]) { out = static_cast<Equip>(i); return true; }
    }
    return false;
}

const vector<Muscle> &focus_cycle(Goal goal) {
    static const vector<Muscle> STRENGTH = {Muscle::Chest, Muscle::Back, Muscle::Legs, Muscle::Arms};
    static const vector<Muscle> FATLOSS = {Muscle::Cardio, Muscle::Legs, Muscle::Core};
    static const vector<Muscle> ENDURANCE = {Muscle::Cardio, Muscle::Legs, Muscle::Core};
    static const vector<Muscle> MOBILITY = {Muscle::Core, Muscle::Back, Muscle::Legs};
    if (goal == Goal::Strength) return STRENGTH;
    if (goal == Goal::FatLoss) return FATLOSS;
    if (goal == Goal::Endurance) return ENDURANCE;
    return MOBILITY;
}

void prescription(Goal goal, int &sets, int &reps) {
    if (goal == Goal::Strength) { sets = 4; reps = 8; }
    else if (goal == Goal::FatLoss) { sets = 3; reps = 15; }
    else if (goal == Goal::Endurance) { sets = 3; reps = 20; }
    else { sets = 2; reps = 12; }
}

Exercise build_exercise(const Line &line) {
    require_keys(line, {"id", "name", "muscle", "level", "equip", "dur"});
    Exercise exercise;
    const string *name = lookup(line, "name");
    if (name == nullptr || name->empty() || name->size() > 20) throw CliError(Err::BadArg);
    for (char ch : *name) {
        if (!isalnum(static_cast<unsigned char>(ch))) throw CliError(Err::BadArg);
    }
    exercise.id = parse_id(line, "id");
    exercise.name = *name;
    if (!muscle_from(*lookup(line, "muscle"), exercise.muscle)) throw CliError(Err::BadArg);
    exercise.level = static_cast<int>(parse_int(line, "level", 1, 5));
    if (!equip_from(*lookup(line, "equip"), exercise.equip)) throw CliError(Err::BadArg);
    exercise.dur = static_cast<int>(parse_int(line, "dur", 5, 90));
    return exercise;
}

Client build_client(const Line &line) {
    require_keys(line, {"id", "goal", "level", "equip", "minutes"});
    Client client;
    client.id = parse_id(line, "id");
    if (!goal_from(*lookup(line, "goal"), client.goal)) throw CliError(Err::BadArg);
    client.level = static_cast<int>(parse_int(line, "level", 1, 5));
    if (!equip_from(*lookup(line, "equip"), client.equip)) throw CliError(Err::BadArg);
    client.minutes = static_cast<int>(parse_int(line, "minutes", 15, 120));
    return client;
}

bool compatible(const Client &client, const Exercise &exercise) {
    if (exercise.level > client.level) return false;
    return exercise.equip == Equip::None || client.equip == Equip::Any || exercise.equip == client.equip;
}
}
