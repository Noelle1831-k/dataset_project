#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::bmi_tenths(const Member& member) {
    const i64 height = member.height_cm;
    return (member.weight10 * 10000LL) / (height * height);
}

int engine::health_score(const Member& member) {
    int score = 100;
    const i64 bmi = bmi_tenths(member);
    if (bmi >= 300) {
        score -= 20;
    } else if (bmi > 249) {
        score -= min(20LL, ((bmi - 249) * 10) / 50);
    } else if (bmi < 185) {
        score -= min(20LL, ((185 - bmi) * 10) / 50);
    }
    if (member.bp_sys >= 0) {
        if (member.bp_sys >= 140) {
            score -= 20;
        } else if (member.bp_sys >= 130) {
            score -= 10;
        }
    }
    if (member.bp_dia >= 0) {
        if (member.bp_dia >= 90) {
            score -= 20;
        } else if (member.bp_dia >= 80) {
            score -= 10;
        }
    }
    if (member.steps < 0) {
        score -= 5;
    } else if (member.goal > 0 && member.steps >= member.goal) {
        score += 10;
    } else if (member.goal > 0 && static_cast<i64>(member.steps) * 2 < member.goal) {
        score -= 10;
    }
    return max(0, min(100, score));
}

i64 engine::metric_value(const Member& member, const string& metric) {
    if (metric == "score") {
        return health_score(member);
    }
    if (metric == "bmi") {
        return bmi_tenths(member);
    }
    if (metric == "steps") {
        return member.steps < 0 ? -1 : member.steps;
    }
    if (metric == "weight") {
        return member.weight10;
    }
    return member.logs;
}

string engine::format_tenths(i64 value) {
    return to_string(value / 10) + "." + to_string(value % 10);
}

string engine::rank_line(int position, const Member& member, const string& metric) {
    const int score = health_score(member);
    if (metric == "score") {
        return "RANK pos=" + to_string(position) + " id=" + member.id +
               " score=" + to_string(score);
    }
    string value;
    if (metric == "bmi") {
        value = format_tenths(bmi_tenths(member));
    } else if (metric == "weight") {
        value = format_tenths(member.weight10);
    } else {
        value = to_string(metric_value(member, metric));
    }
    return "RANK pos=" + to_string(position) + " id=" + member.id + " " +
           metric + "=" + value + " score=" + to_string(score);
}

string engine::member_report(const Member& member, size_t appointments, int next_day) {
    string bp = "--/--";
    if (member.bp_sys >= 0 && member.bp_dia >= 0) {
        bp = to_string(member.bp_sys) + "/" + to_string(member.bp_dia);
    }
    const string steps = member.steps < 0 ? "--" : to_string(member.steps);
    const string next_text = next_day < 0 ? "--" : to_string(next_day);
    return "REPORT id=" + member.id + " name=" + member.name +
           " age=" + to_string(member.age) + " role=" + role_name(member.role) +
           " bmi=" + format_tenths(bmi_tenths(member)) +
           " score=" + to_string(health_score(member)) +
           " logs=" + to_string(member.logs) +
           " goal=" + to_string(member.goal) +
           " weight=" + format_tenths(member.weight10) +
           " height=" + to_string(member.height_cm) + " bp=" + bp +
           " steps=" + steps + " next_appt=" + next_text +
           " appts=" + to_string(appointments);
}

string engine::summary_line(const vector<Member>& members) {
    if (members.empty()) {
        return "SUMMARY count=0 mean_score=0 median_score=0 p90_score=0 outliers=0";
    }
    vector<int> scores;
    scores.reserve(members.size());
    i64 total = 0;
    for (const Member& member : members) {
        const int score = health_score(member);
        scores.push_back(score);
        total += score;
    }
    sort(scores.begin(), scores.end());
    const int mean = static_cast<int>(total / static_cast<i64>(scores.size()));
    const size_t middle = scores.size() / 2;
    int median = scores[middle];
    if (scores.size() % 2 == 0) {
        median = (scores[middle - 1] + scores[middle]) / 2;
    }
    const size_t p90_index = (9 * (scores.size() - 1)) / 10;
    const int p90 = scores[p90_index];
    int outliers = 0;
    for (int score : scores) {
        if (score < 60) {
            outliers += 1;
        }
    }
    return "SUMMARY count=" + to_string(members.size()) + " mean_score=" +
           to_string(mean) + " median_score=" + to_string(median) +
           " p90_score=" + to_string(p90) + " outliers=" + to_string(outliers);
}
