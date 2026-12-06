#include "app.hpp"

using namespace std;

Restaurant *findRest(State &st, const string &rid) {
  for (size_t i = 0; i < st.rest.size(); i += 1) {
    if (st.rest[i].id == rid) {
      return &st.rest[i];
    }
  }
  return nullptr;
}

Dish *findDish(State &st, const string &did) {
  for (size_t i = 0; i < st.dish.size(); i += 1) {
    if (st.dish[i].id == did) {
      return &st.dish[i];
    }
  }
  return nullptr;
}

Menu *findMenu(State &st, const string &mid) {
  for (size_t i = 0; i < st.menu.size(); i += 1) {
    if (st.menu[i].id == mid) {
      return &st.menu[i];
    }
  }
  return nullptr;
}

Line *findLine(Menu &menu, const string &did) {
  for (size_t i = 0; i < menu.lines.size(); i += 1) {
    if (menu.lines[i].did == did) {
      return &menu.lines[i];
    }
  }
  return nullptr;
}

int menuItems(const Menu &menu) {
  int total = 0;
  for (size_t i = 0; i < menu.lines.size(); i += 1) {
    total += menu.lines[i].qty;
  }
  return total;
}

long long menuSubtotal(State &st, const Menu &menu) {
  long long total = 0;
  for (size_t i = 0; i < menu.lines.size(); i += 1) {
    Dish *dish = findDish(st, menu.lines[i].did);
    if (dish != nullptr) {
      total += (long long)dish->price * menu.lines[i].qty;
    }
  }
  return total;
}

int dishCountOf(State &st, const string &rid) {
  int total = 0;
  for (size_t i = 0; i < st.dish.size(); i += 1) {
    if (st.dish[i].rid == rid) {
      total += 1;
    }
  }
  return total;
}
