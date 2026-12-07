#include "common.hpp"

namespace engine {
using namespace std;

const vector<string> SPORTS = {"SPRINT", "JUMP", "LIFT", "SWIM", "SERVE", "DUNK"};
const vector<string> JOINTS = {"KNEE", "ELBOW", "HIP", "ANKLE", "SHOULDER", "TORSO"};
const unordered_map<string, i64> JOINT_TARGETS = {
    {"KNEE", 90}, {"ELBOW", 120}, {"HIP", 45},
    {"ANKLE", 20}, {"SHOULDER", 160}, {"TORSO", 10},
};

bool isSport(const string &token) {
    return std::find(SPORTS.begin(), SPORTS.end(), token) != SPORTS.end();
}

bool isJoint(const string &token) {
    return JOINT_TARGETS.find(token) != JOINT_TARGETS.end();
}

string gradeFor(i64 score) {
    if (score >= 9000) {
        return "ELITE";
    }
    if (score >= 8000) {
        return "STRONG";
    }
    if (score >= 6500) {
        return "SOLID";
    }
    if (score >= 5000) {
        return "DEVELOPING";
    }
    return "NEEDS_WORK";
}

pair<i64, i64> sampleAccuracy(const string &joint, i64 angle) {
    i64 target = JOINT_TARGETS.at(joint);
    i64 deviation = angle > target ? angle - target : target - angle;
    i64 accuracy = SCORE_MAX - (deviation * SCORE_MAX) / DEVIATION_SPAN;
    return make_pair(deviation, accuracy);
}

Athlete buildAthlete(const string &aid, const string &sport) {
    if (!isSport(sport)) {
        throw EngineError("SPORT");
    }
    Athlete athlete;
    athlete.aid = aid;
    athlete.sport = sport;
    athlete.lastTick = -1;
    return athlete;
}

i64 appendSample(Athlete &athlete, i64 tick, const string &joint, i64 angle) {
    if (!isJoint(joint)) {
        throw EngineError("JOINT");
    }
    if (tick <= athlete.lastTick) {
        throw EngineError("TICK_ORDER");
    }
    pair<i64, i64> measured = sampleAccuracy(joint, angle);
    Sample sample;
    sample.tick = tick;
    sample.joint = joint;
    sample.angle = angle;
    sample.deviation = measured.first;
    sample.accuracy = measured.second;
    athlete.samples.push_back(sample);
    athlete.lastTick = tick;
    return measured.second;
}

vector<string> flagsFor(const Athlete &athlete) {
    vector<string> flags;
    if (athlete.samples.size() < LOW_SAMPLE_LIMIT) {
        flags.push_back("LOW_SAMPLE");
    }
    for (const Sample &sample : athlete.samples) {
        if (sample.deviation > OVEREXTEND_LIMIT) {
            flags.push_back("OVEREXTEND");
            break;
        }
    }
    return flags;
}

string flagsText(const vector<string> &flags) {
    if (flags.empty()) {
        return "NONE";
    }
    string text;
    for (size_t i = 0; i < flags.size(); ++i) {
        if (i > 0) {
            text.push_back(',');
        }
        text += flags[i];
    }
    return text;
}

}  // namespace engine
