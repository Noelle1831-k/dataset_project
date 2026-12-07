#include "app.hpp"
#include <cctype>
using namespace std;

string addProfile(Store &store, History &history,
                  const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR ARG";
    }
    if (!parseId(args[0])) {
        return "ERR ID";
    }
    if (!parseWord(args[1])) {
        return "ERR NAME";
    }
    int age = 0;
    if (!parseInteger(args[2], age) || age < 18 || age > 99) {
        return "ERR AGE";
    }
    string city = normalizeCity(args[3]);
    if (city.empty()) {
        return "ERR CITY";
    }
    vector<string> interests;
    if (!parseInterests(args[4], interests)) {
        return "ERR INTERESTS";
    }
    if (storeExists(store, args[0])) {
        return "ERR EXISTS";
    }
    if (storeCount(store) >= MAX_PROFILES) {
        return "ERR CAPACITY";
    }
    historyRecord(history, "ADD " + args[0], store);
    Profile profile;
    profile.id = args[0];
    profile.name = args[1];
    profile.age = age;
    profile.city = city;
    profile.interests = interests;
    storePut(store, profile);
    return "OK ADD " + args[0];
}

string updateProfile(Store &store, History &history,
                     const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    if (!parseId(args[0])) {
        return "ERR ID";
    }
    string field = args[1];
    for (size_t i = 0; i < field.size(); ++i) {
        field[i] = (char)tolower((unsigned char)field[i]);
    }
    if (field != "name" && field != "age" && field != "city" &&
        field != "interests") {
        return "ERR FIELD";
    }
    Profile *profile = findProfile(store, args[0]);
    if (profile == nullptr) {
        return "ERR NO_USER";
    }
    string word_value;
    int age_value = 0;
    vector<string> tags;
    if (field == "name") {
        if (!parseWord(args[2])) {
            return "ERR NAME";
        }
        word_value = args[2];
    } else if (field == "city") {
        word_value = normalizeCity(args[2]);
        if (word_value.empty()) {
            return "ERR CITY";
        }
    } else if (field == "age") {
        if (!parseInteger(args[2], age_value) || age_value < 18 || age_value > 99) {
            return "ERR AGE";
        }
    } else {
        if (!parseInterests(args[2], tags)) {
            return "ERR INTERESTS";
        }
    }
    historyRecord(history, "UPDATE " + args[0] + " " + field, store);
    if (field == "name") {
        profile->name = word_value;
    } else if (field == "city") {
        profile->city = word_value;
    } else if (field == "age") {
        profile->age = age_value;
    } else {
        profile->interests = tags;
    }
    return "OK UPDATE " + args[0];
}

string deleteProfile(Store &store, History &history,
                     const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!parseId(args[0])) {
        return "ERR ID";
    }
    if (!storeExists(store, args[0])) {
        return "ERR NO_USER";
    }
    historyRecord(history, "DELETE " + args[0], store);
    storeRemove(store, args[0]);
    return "OK DELETE " + args[0];
}
