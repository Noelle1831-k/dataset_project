#include "app.hpp"

bool mut_add(Store &st, History &hist, const std::string &id,
             const std::string &lang, const std::string &tags_text,
             const std::string &title, const std::string &body_text,
             int &lines_out, std::string &err) {
    err = "";
    if (store_find(st, id) >= 0) {
        err = "DUP_ID";
        return false;
    }
    if (store_full(st)) {
        err = "FULL";
        return false;
    }
    std::vector<std::string> tags;
    if (!parse_tags(tags_text, tags)) {
        err = "TAGS";
        return false;
    }
    if (!valid_title(title)) {
        err = "TITLE";
        return false;
    }
    std::vector<std::string> body;
    if (!decode_body(body_text, body)) {
        err = "BODY";
        return false;
    }
    Snippet snip;
    snip.id = id;
    snip.lang = lang;
    snip.tags = tags;
    snip.body = body;
    snip.title = title;
    snip.revs = 1;
    store_put(st, snip);
    history_record_add(hist, id);
    lines_out = static_cast<int>(body.size());
    return true;
}

bool mut_update(Store &st, History &hist, const std::string &id,
                const std::string &field, const std::string &value,
                std::string &err) {
    err = "";
    Snippet *snip = store_get(st, id);
    if (snip == NULL) {
        err = "NO_ID";
        return false;
    }
    if (field != "lang" && field != "tags" && field != "title" && field != "body") {
        err = "FIELD";
        return false;
    }
    Snippet before = *snip;
    std::string old_lang = snip->lang;
    if (field == "lang") {
        if (!valid_lang(value)) {
            err = "LANG";
            return false;
        }
        snip->lang = value;
        store_reindex(st, *snip, old_lang);
    } else if (field == "tags") {
        std::vector<std::string> tags;
        if (!parse_tags(value, tags)) {
            err = "TAGS";
            return false;
        }
        snip->tags = tags;
    } else if (field == "title") {
        if (!valid_title(value)) {
            err = "TITLE";
            return false;
        }
        snip->title = value;
    } else {
        std::vector<std::string> body;
        if (!decode_body(value, body)) {
            err = "BODY";
            return false;
        }
        snip->body = body;
    }
    snip->revs = before.revs + 1;
    history_record_update(hist, id, before);
    return true;
}

bool mut_delete(Store &st, History &hist, const std::string &id,
                std::string &err) {
    err = "";
    Snippet *snip = store_get(st, id);
    if (snip == NULL) {
        err = "NO_ID";
        return false;
    }
    Snippet before = *snip;
    store_remove(st, id);
    history_record_delete(hist, id, before);
    return true;
}
