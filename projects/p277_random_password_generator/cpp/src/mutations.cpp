#include "app.hpp"

using namespace std;

string add_profile(Store &store, History &history, const string &name,
                   int length, int classes, int noambig) {
    if (store_find(store, name) != nullptr) {
        return "ERR EXISTS";
    }
    if (static_cast<int>(store.profiles.size()) >= MAX_PROFILES) {
        return "ERR FULL";
    }
    Profile profile;
    profile.name = name;
    profile.length = length;
    profile.classes = classes;
    profile.noambig = noambig;
    store.profiles.push_back(profile);
    history_record(history, "ADD", name, nullptr);
    return "";
}

string update_profile(Store &store, History &history, const string &name,
                      int length, int classes, int noambig) {
    Profile *current = store_find(store, name);
    if (current == nullptr) {
        return "ERR NOTFOUND";
    }
    Profile before = *current;
    current->length = length;
    current->classes = classes;
    current->noambig = noambig;
    history_record(history, "UPDATE", name, &before);
    return "";
}

string delete_profile(Store &store, History &history, const string &name) {
    Profile *current = store_find(store, name);
    if (current == nullptr) {
        return "ERR NOTFOUND";
    }
    Profile before = *current;
    store_remove(store, name);
    history_record(history, "DEL", name, &before);
    return "";
}

string generate_passwords(Store &store, const string &name, int count,
                          Stats &stats, vector<string> &passwords) {
    Profile *profile = store_find(store, name);
    if (profile == nullptr) {
        return "ERR NOTFOUND";
    }
    passwords.clear();
    for (int round = 0; round < count; round += 1) {
        string chars = "";
        for (int bit = 1; bit <= 8; bit *= 2) {
            string pool;
            int size = class_pool_text(profile->classes, bit, profile->noambig, pool);
            if (size > 0) {
                chars += pool[store_rand_below(store, size)];
            }
        }
        string pool;
        combined_pool_text(profile->classes, profile->noambig, pool);
        while (static_cast<int>(chars.size()) < profile->length) {
            chars += pool[store_rand_below(store, static_cast<int>(pool.size()))];
        }
        int index = static_cast<int>(chars.size()) - 1;
        while (index > 0) {
            int swap_at = store_rand_below(store, index + 1);
            char temporary = chars[index];
            chars[index] = chars[swap_at];
            chars[swap_at] = temporary;
            index -= 1;
        }
        passwords.push_back(chars);
        stats_record(stats, analyze_password(chars));
    }
    return "";
}
