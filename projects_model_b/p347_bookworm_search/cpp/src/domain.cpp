#include "common.hpp"

namespace engine {

namespace {

const char *kStatuses[] = {"available", "borrowed", "wishlist", "lost"};

std::string textField(const std::string &value) {
    std::string text = trim(value);
    if (text.empty() || text.find('|') != std::string::npos || text.size() > 120) {
        throw EngineError(Status::BadArg);
    }
    return text;
}

std::string genreField(const std::string &value) {
    std::string text = toLower(trim(value));
    if (text.empty() || text.size() > 40) {
        throw EngineError(Status::BadArg);
    }
    return text;
}

std::string statusField(const std::string &value) {
    std::string text = toLower(trim(value));
    bool known = false;
    for (const char *name : kStatuses) {
        if (text == name) {
            known = true;
        }
    }
    if (!known) {
        throw EngineError(Status::BadArg);
    }
    return text;
}

}  // namespace

Book buildBook(const std::vector<std::string> &fields) {
    if (fields.size() != 8) {
        throw EngineError(Status::Syntax);
    }
    if (!validId(fields[0])) {
        throw EngineError(Status::BadArg);
    }
    Book book;
    book.bid = trim(fields[0]);
    book.title = textField(fields[1]);
    book.author = textField(fields[2]);
    book.year = parseInteger(fields[3], 1000, 2100, "year");
    book.genre = genreField(fields[4]);
    book.keywords = keywordList(fields[5]);
    book.rating = parseInteger(fields[6], 0, 1000, "rating");
    book.pages = parseInteger(fields[7], 1, 100000, "pages");
    book.status = "available";
    return book;
}

Book patchBook(const Book &book, const std::vector<std::pair<std::string, std::string>> &patch) {
    Book next = book;
    i64 touched = 0;
    for (const auto &pair : patch) {
        const std::string &key = pair.first;
        const std::string &raw = pair.second;
        if (key == "title") {
            next.title = textField(raw);
        } else if (key == "author") {
            next.author = textField(raw);
        } else if (key == "year") {
            next.year = parseInteger(raw, 1000, 2100, "year");
        } else if (key == "genre") {
            next.genre = genreField(raw);
        } else if (key == "keywords") {
            next.keywords = keywordList(raw);
        } else if (key == "rating") {
            next.rating = parseInteger(raw, 0, 1000, "rating");
        } else if (key == "pages") {
            next.pages = parseInteger(raw, 1, 100000, "pages");
        } else if (key == "status") {
            next.status = statusField(raw);
        } else {
            throw EngineError(Status::BadArg);
        }
        touched += 1;
    }
    if (touched == 0) {
        throw EngineError(Status::BadArg);
    }
    return next;
}

std::string renderBook(const Book &book) {
    std::string kw;
    for (std::size_t i = 0; i < book.keywords.size(); i += 1) {
        if (i > 0) {
            kw += ";";
        }
        kw += book.keywords[i];
    }
    if (kw.empty()) {
        kw = "-";
    }
    std::string out = book.bid + "|" + book.title + "|" + book.author + "|";
    out += std::to_string(book.year) + "|" + book.genre + "|" + kw + "|";
    out += std::to_string(book.rating) + "|" + std::to_string(book.pages) + "|" + book.status;
    return out;
}

}  // namespace engine
