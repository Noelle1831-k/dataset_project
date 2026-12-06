#include "app.hpp"

static const char *STATUS_NAMES[] = {"active", "paused", "done"};

Skill::Skill()
    : difficulty(1),
      target(1),
      total_reps(0),
      total_points(0),
      best(0),
      log_count(0),
      status(0) {
}

Skill::Skill(const std::string &id, const std::string &label, const std::string &cat, int diff, int tgt)
    : sid(id),
      name(label),
      category(cat),
      difficulty(diff),
      target(tgt),
      total_reps(0),
      total_points(0),
      best(0),
      log_count(0),
      status(0) {
}

Skill Skill::clone() const {
    return *this;
}

std::string Skill::status_name() const {
    if (status >= 0 && status < 3) {
        return STATUS_NAMES[status];
    }
    return STATUS_NAMES[0];
}

int progress_of(const Skill &skill) {
    if (skill.target <= 0) {
        return 0;
    }
    long long pct = (skill.total_points * 100) / skill.target;
    if (pct > 100) {
        return 100;
    }
    return (int)pct;
}

int status_index(const std::string &token) {
    for (int i = 0; i < 3; ++i) {
        if (token == STATUS_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

int Store::count() const {
    return (int)skills.size();
}

int Store::find_index(const std::string &sid) const {
    for (std::size_t i = 0; i < skills.size(); ++i) {
        if (skills[i].sid == sid) {
            return (int)i;
        }
    }
    return -1;
}

Skill *Store::get(const std::string &sid) {
    int idx = find_index(sid);
    if (idx < 0) {
        return NULL;
    }
    return &skills[(std::size_t)idx];
}

const Skill *Store::get(const std::string &sid) const {
    int idx = find_index(sid);
    if (idx < 0) {
        return NULL;
    }
    return &skills[(std::size_t)idx];
}

bool Store::add(const Skill &skill) {
    if ((int)skills.size() >= MAX_SKILLS) {
        return false;
    }
    skills.push_back(skill);
    return true;
}

bool Store::remove_at(int idx) {
    if (idx < 0 || idx >= (int)skills.size()) {
        return false;
    }
    skills.erase(skills.begin() + idx);
    return true;
}

std::vector<Skill> Store::sorted_by_id() const {
    std::vector<Skill> copy = skills;
    std::sort(copy.begin(), copy.end(), [](const Skill &left, const Skill &right) {
        return left.sid < right.sid;
    });
    return copy;
}
