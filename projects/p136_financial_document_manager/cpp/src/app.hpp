#pragma once

#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

const int AS_OF_DATE = 20260101;
const int MAX_AMOUNT = 1000000000;

enum class DocType {
    Invoice,
    Receipt,
    Payment,
    Tax
};

struct Document {
    std::string id;
    DocType dtype;
    int amount;
    int due;
    std::string tag;

    std::string typeName() const;
    std::string status() const;
    std::string line() const;
};

struct Store {
    std::vector<Document> docs;

    int find(const std::string &docId) const;
    Document *get(const std::string &docId);
    bool contains(const std::string &docId) const;
    void add(const Document &doc);
    void removeAt(int index);
    std::vector<Document> snapshot() const;
    void restore(const std::vector<Document> &snapshot);
};

struct HistoryEntry {
    std::vector<Document> snapshot;
    std::string label;
    std::string docId;

    HistoryEntry(const std::vector<Document> &state, const std::string &action,
                 const std::string &target);
};

struct History {
    static const int LIMIT = 64;
    std::vector<HistoryEntry> entries;

    void record(Store &store, const std::string &label, const std::string &docId);
    std::string undo(Store &store);
};

std::string trim(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int &value);
bool validId(const std::string &token);
bool validTag(const std::string &token);
bool validDate(const std::string &token);
bool parseType(const std::string &token, DocType &dtype);
bool parseTypeOrAll(const std::string &token, bool &isAll, DocType &dtype);
bool validAmount(const std::string &token, int &amount);
bool validK(const std::string &token, int &k);
const char *typeName(DocType dtype);

std::string addDocument(Store &store, History &history, const std::vector<std::string> &args);
std::string updateDocument(Store &store, History &history, const std::vector<std::string> &args);
std::string deleteDocument(Store &store, History &history, const std::vector<std::string> &args);

std::vector<std::string> listDocuments(Store &store, const std::vector<std::string> &args);
std::vector<std::string> topDocuments(Store &store, const std::vector<std::string> &args);
std::string statsDocuments(Store &store, const std::vector<std::string> &args);

std::string dispatch(const std::vector<std::string> &tokens, Store &store, History &history);
int run();
