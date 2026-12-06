#include "app.hpp"

std::string store_trim_body(const std::string &text) {
    std::string body = text;
    while (!body.empty() && proto_is_space(body.back())) {
        body.pop_back();
    }
    size_t head = 0;
    while (head < body.size() && proto_is_space(body[head])) {
        head++;
    }
    return body.substr(head);
}

int store_next_id(const std::map<int, Entry> &entries, int hint) {
    long long cand = hint;
    if (cand < 1) {
        cand = 1;
    }
    while (entries.find((int)cand) != entries.end()) {
        cand++;
    }
    return (int)cand;
}

Entry store_make_entry(int id, const std::string &text, const Report &report) {
    Entry ent;
    ent.id = id;
    ent.text = text;
    ent.rev = 1;
    ent.report = report;
    HistoryPoint point;
    point.rev = 1;
    point.chars = (int)text.size();
    point.millis = report.millis;
    ent.history.push_back(point);
    return ent;
}

void store_touch_entry(Entry &ent, const std::string &text, const Report &report) {
    ent.text = text;
    ent.rev += 1;
    HistoryPoint point;
    point.rev = ent.rev;
    point.chars = (int)text.size();
    point.millis = report.millis;
    ent.history.push_back(point);
    ent.report = report;
}
