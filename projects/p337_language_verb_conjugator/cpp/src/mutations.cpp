#include "app.hpp"

std::string add_verb(Store &store, const std::string &vid, const std::string &lang,
                     const std::string &inf, const std::string &group,
                     const std::string &stem, Frame &frame) {
    if (store.has(vid)) {
        return "ERR DUP";
    }
    Verb verb(vid, lang, inf, group, stem);
    store.put(verb);
    frame.op = "ADD";
    frame.id = vid;
    frame.had_prev = false;
    return "";
}

std::string set_field(Store &store, const std::string &vid, const std::string &key,
                      const std::string &value, Frame &frame) {
    Verb *verb = store.find(vid);
    if (verb == NULL) {
        return "ERR NOTFOUND";
    }
    frame.op = "SET";
    frame.id = vid;
    frame.had_prev = true;
    frame.prev = verb->clone();
    if (key == "stem") {
        verb->stem = value;
    } else if (key == "inf") {
        verb->inf = value;
    } else if (key == "group") {
        verb->group = value;
    } else {
        return "ERR KEY";
    }
    return "";
}

std::string set_override(Store &store, const std::string &vid,
                         const std::string &tense, const std::string &person,
                         const std::string &form, Frame &frame) {
    Verb *verb = store.find(vid);
    if (verb == NULL) {
        return "ERR NOTFOUND";
    }
    const int slot = find_index(tense, TENSES) * PERSON_COUNT + find_index(person, PERSONS);
    if (slot < 0 || slot >= OVR_SLOTS) {
        return "ERR ARG";
    }
    frame.op = "OVR";
    frame.id = vid;
    frame.had_prev = true;
    frame.prev = verb->clone();
    verb->ovr[slot] = form;
    return "";
}

std::string delete_verb(Store &store, const std::string &vid, Frame &frame) {
    Verb *verb = store.find(vid);
    if (verb == NULL) {
        return "ERR NOTFOUND";
    }
    frame.op = "DEL";
    frame.id = vid;
    frame.had_prev = true;
    frame.prev = verb->clone();
    store.remove(vid);
    return "";
}
