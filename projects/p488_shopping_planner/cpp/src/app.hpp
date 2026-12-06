#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct ShoppingList {
    int id = 0;
    string name;
    int capacity = 0;
};

struct Item {
    int id = 0;
    int list_id = 0;
    string name;
    string category;
    int qty = 0;
    long long price = 0;
    int zone = 0;
    int priority = 0;
    int done = 0;
};

struct HistoryEntry {
    string kind;
    int item_id = 0;
    int list_id = 0;
    int qty = 0;
    long long price = 0;
    int priority = 0;
    Item record;
};

struct ParseResult {
    int status;
    int value;
};

const int MAX_LISTS = 256;
const int MAX_ITEMS = 2048;
const int MAX_HISTORY = 4096;
const int MAX_TOKENS = 20;
const int INT_CAP = 1000000000;

extern vector<ShoppingList> lists;
extern vector<Item> items;
extern vector<HistoryEntry> undoStack;

/* parser.cpp */
int splitWs(const string &line, vector<string> &out);
ParseResult parseIntStrict(const string &token, int low, int high);
bool validWord(const string &token, int maxLen);
int requireInt(const string &token, int low, int high, bool &ok);
int requireCapacity(const string &token, bool &ok);
int requireZone(const string &token, bool &ok);
int requirePriority(const string &token, bool &ok);

/* store.cpp */
void resetStore();
ShoppingList *findList(int listId);
Item *findItem(int itemId);
int listIndex(int listId);
int itemIndex(int itemId);
bool addList(int listId, const string &name, int capacity);
bool addItem(const Item &record);
bool removeItemById(int itemId);
bool removeListById(int listId);
int countInList(int listId);
vector<Item> itemsOfList(int listId);

/* mutations.cpp */
void handleListAdd(const vector<string> &tokens);
void handleItemAdd(const vector<string> &tokens);
void handleItemUpdate(const vector<string> &tokens);
void handleItemRemove(const vector<string> &tokens);
void handleCheck(const vector<string> &tokens);

/* history.cpp */
void resetHistory();
void pushListAdd(int listId);
void pushItemAdd(int itemId);
void pushItemUpdate(const Item &item);
void pushItemRemove(const Item &item);
void pushCheck(int itemId);
void undoCommand();

/* query.cpp */
vector<Item> uncheckedOf(int listId);
bool routeKeyLess(const Item &left, const Item &right, int currentZone);
void planRoute(int listId, vector<Item> &ordered, long long &distance);
void handleRoute(const vector<string> &tokens);
void handleFilter(const vector<string> &tokens);

/* ranking.cpp */
long long lineCost(const Item &item);
vector<Item> rankedUnchecked(int listId);
void handleTop(const vector<string> &tokens);

/* analytics.cpp */
long long lineDiscount(const Item &item);
void handleTotal(const vector<string> &tokens);
void handleStats(const vector<string> &tokens);

#endif
