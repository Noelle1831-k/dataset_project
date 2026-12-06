#include "app.hpp"

#include <algorithm>

using namespace std;

long long vendor_score(const Vendor &vendor, const Event &event) {
    long long fit = static_cast<long long>(vendor.capacity) * 10000LL / (event.guests * 2);
    if (fit > 10000LL) {
        fit = 10000LL;
    }
    long long raw_price = static_cast<long long>(vendor.price) * 10000LL / event.budget;
    if (raw_price > 10000LL) {
        raw_price = 10000LL;
    }
    long long price_bp = 10000LL - raw_price;
    return (static_cast<long long>(vendor.rating) * 5LL + fit * 3LL + price_bp * 2LL) / 10LL;
}

bool eligible(const Vendor &vendor, const Event &event) {
    return vendor.capacity >= event.guests && vendor.price <= event.budget;
}

bool better(const Vendor &candidate, const Vendor &current, const Event &event) {
    long long left = vendor_score(candidate, event);
    long long right = vendor_score(current, event);
    if (left != right) {
        return left > right;
    }
    if (candidate.price != current.price) {
        return candidate.price < current.price;
    }
    return candidate.vid < current.vid;
}

Plan plan_event(Store &store, const Event &event) {
    Plan plan;
    plan.remaining = event.budget;
    vector<int> used;
    for (size_t i = 0; i < event.reqs.size(); i += 1) {
        const string &category = event.reqs[i];
        const Vendor *best = NULL;
        for (size_t j = 0; j < store.vendors.size(); j += 1) {
            const Vendor &vendor = store.vendors[j];
            if (vendor.category != category) {
                continue;
            }
            if (find(used.begin(), used.end(), vendor.vid) != used.end()) {
                continue;
            }
            if (!eligible(vendor, event)) {
                continue;
            }
            if (static_cast<long long>(vendor.price) > plan.remaining) {
                continue;
            }
            if (best == NULL || better(vendor, *best, event)) {
                best = &vendor;
            }
        }
        if (best == NULL) {
            plan.missed.push_back(category);
            continue;
        }
        used.push_back(best->vid);
        plan.remaining -= best->price;
        plan.assigned.push_back(make_pair(category, best));
    }
    return plan;
}

vector<string> cmd_plan(Store &store, const vector<string> &toks) {
    if (toks.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int eid = 0;
    if (!parse_int(toks[1], 1, 9999, eid)) {
        return {"ERR ARG"};
    }
    Event *event = find_event(store, eid);
    if (event == NULL) {
        return {"ERR NOT_FOUND"};
    }
    Plan plan = plan_event(store, *event);
    long long spent = static_cast<long long>(event->budget) - plan.remaining;
    vector<string> lines;
    lines.push_back("PLAN " + to_string(eid));
    for (size_t i = 0; i < plan.assigned.size(); i += 1) {
        const string &category = plan.assigned[i].first;
        const Vendor *vendor = plan.assigned[i].second;
        lines.push_back("ASSIGN " + category + " " + to_string(vendor->vid) + " "
                        + vendor->name + " " + to_string(vendor->price));
    }
    for (size_t i = 0; i < plan.missed.size(); i += 1) {
        lines.push_back("MISS " + plan.missed[i]);
    }
    lines.push_back("TOTAL " + to_string(spent) + " " + to_string(plan.remaining));
    return lines;
}

vector<string> cmd_recommend(Store &store, const vector<string> &toks) {
    if (toks.size() != 4) {
        return {"ERR SYNTAX"};
    }
    int eid = 0;
    int limit = 0;
    string category;
    if (!parse_int(toks[1], 1, 9999, eid) || !parse_category(toks[2], category)
            || !parse_int(toks[3], 1, 20, limit)) {
        return {"ERR ARG"};
    }
    Event *event = find_event(store, eid);
    if (event == NULL) {
        return {"ERR NOT_FOUND"};
    }
    vector<const Vendor *> picked;
    for (size_t i = 0; i < store.vendors.size(); i += 1) {
        const Vendor &vendor = store.vendors[i];
        if (vendor.category == category && eligible(vendor, *event)) {
            picked.push_back(&vendor);
        }
    }
    sort(picked.begin(), picked.end(), [event](const Vendor *a, const Vendor *b) {
        long long sa = vendor_score(*a, *event);
        long long sb = vendor_score(*b, *event);
        if (sa != sb) {
            return sa > sb;
        }
        if (a->price != b->price) {
            return a->price < b->price;
        }
        return a->vid < b->vid;
    });
    size_t shown = picked.size();
    if (shown > static_cast<size_t>(limit)) {
        shown = static_cast<size_t>(limit);
    }
    vector<string> lines;
    for (size_t i = 0; i < shown; i += 1) {
        const Vendor *vendor = picked[i];
        lines.push_back("REC " + to_string(i + 1) + " " + to_string(vendor->vid) + " "
                        + vendor->name + " " + to_string(vendor_score(*vendor, *event)));
    }
    lines.push_back("END " + to_string(shown));
    return lines;
}
