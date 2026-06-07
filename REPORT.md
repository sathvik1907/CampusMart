# 🛒 CampusMart — Project Report
**Course**: Object Oriented Programming  
**Language**: C++  
**Type**: Console-Based Application

---

## 1. Introduction

CampusMart is a console-based campus marketplace built in C++. It allows college students to register as **Sellers** or **Buyers**, list products for sale, browse and purchase items, manage a wallet, and communicate with each other — all within a single session.

The project was built to demonstrate core OOP principles including inheritance, polymorphism, friend functions, operator overloading, templates, and exception handling.

---

## 2. Problem Statement

Students often need to buy and sell second-hand items (books, electronics, stationery, etc.) within their campus. There is no structured platform for this. CampusMart simulates such a marketplace where:

- Sellers can list products and receive queries/payments
- Buyers can browse, search, filter, cart, and buy products
- Both can communicate via an inbox system

---

## 3. Features

### Seller Features
| Feature | Description |
|--------|-------------|
| Register & Login | Validated using college ID format (e.g. `CS24B1034`) |
| Add Product | Add items with name, description, cost, and category |
| View Inbox | Read buyer messages and reply directly |
| Wallet | Receive payment automatically on sale; add money manually |
| Profile | View branch, year, batch, roll, and wallet |

### Buyer Features
| Feature | Description |
|--------|-------------|
| Register & Login | Same validated ID system |
| Browse by Category | Filter products by 8 categories |
| Search by Keyword | Case-insensitive template-based search |
| Price Filter | Filter items below a max price using templates |
| Cart | Add items, remove items, buy from cart |
| Buy Directly | Purchase instantly from browse or search |
| Ask Query | Send message to seller from product page |
| Inbox | Receive and view replies from sellers |
| Wallet | Deduct on purchase; add money manually |

---

## 4. OOP Concepts Used

### 4.1 Classes and Objects
Four main classes are used: `Product`, `User`, `Seller`, and `Buyer`. Each encapsulates its own data and provides well-defined public interfaces.

```cpp
class Product {
private:
    string name, desc, category, sellerId;
    double cost;
public:
    void display() const;
    string getName() const;
    double getCost() const;
    // ...
};
```

### 4.2 Inheritance
`Seller` and `Buyer` both inherit from the abstract base class `User`, reusing common fields like `userId`, `password`, `wallet`, `branch`, `batch`, `year`, and `roll`.

```
        User  (abstract)
       /    \
  Seller    Buyer
```

```cpp
class User {
protected:
    string userId, password, branch, batch;
    int year, roll;
    double wallet;
public:
    virtual void menu() = 0;   // pure virtual
    // ...
};

class Seller : public User { ... };
class Buyer  : public User { ... };
```

### 4.3 Polymorphism (Virtual Functions)
`menu()` is declared as a **pure virtual function** in `User` and overridden in both `Seller` and `Buyer`, displaying role-specific menus.

```cpp
// User
virtual void menu() = 0;

// Seller override
void Seller::menu() {
    cout << "1. View Profile\n2. Add Product\n3. View Inbox\n4. Add Money\n5. Logout\n";
}

// Buyer override
void Buyer::menu() {
    cout << "1. View Profile\n2. View Products\n3. View Cart\n...7. Logout\n";
}
```

### 4.4 Friend Function & Operator Overloading
`operator>>` is declared as a `friend` of `User`, allowing it to directly access private/protected fields while reading input. It also validates the college ID format and throws exceptions on invalid input.

```cpp
friend istream& operator>>(istream& in, User& u);

istream& operator>>(istream& in, User& u) {
    in >> u.userId;
    if (u.userId.length() != 9)
        throw invalid_argument("Invalid ID format!");
    u.branch = u.userId.substr(0, 2);
    u.year   = stoi(u.userId.substr(2, 2));
    u.batch  = u.userId.substr(4, 1);
    u.roll   = stoi(u.userId.substr(5, 4));
    in >> u.password;
    return in;
}
```

### 4.5 Templates (Generic Programming)
`utils.h` defines a generic search function `genericSearch<T>` that accepts any container and a lambda condition, returning matching indices. It is reused for both keyword search and price filtering.

```cpp
template <typename T, typename Func>
vector<int> genericSearch(const vector<T>& items, Func condition) {
    vector<int> result;
    for (size_t i = 0; i < items.size(); i++)
        if (condition(items[i])) result.push_back(i);
    return result;
}
```

**Used in keyword search:**
```cpp
auto found = genericSearch(allProducts, [&](const Product& p) {
    return containsIgnoreCase(p.getName(), key);
});
```

**Used in price filter:**
```cpp
auto filtered = genericSearch(indexes, [&](int idx) {
    return allProducts[idx].getCost() <= limit;
});
```

### 4.6 Exception Handling
Exceptions are thrown during ID validation in `operator>>` and during search in `searchProducts`. They are caught at the call site in `main.cpp` and `searchProducts`, preventing crashes on invalid input.

```cpp
// Throwing
throw invalid_argument("Invalid Branch Code!");
throw runtime_error("No products available!");

// Catching
try { cin >> s; }
catch (exception& e) { cout << e.what(); continue; }
```

---

## 5. File Structure

```
CampusMart/
│
├── src/
│   ├── main.cpp       — Entry point; main menu loop; user management
│   ├── market.h       — Class declarations for Product, User, Seller, Buyer
│   ├── market.cpp     — Full implementation of all class methods
│   └── utils.h        — Template search utility + case-insensitive helpers
│
├── REPORT.md          — This report
└── README.md          — Quick start guide
```

### File Responsibilities

| File | Responsibility |
|------|---------------|
| `main.cpp` | Program entry, registration, login, menu loop |
| `market.h` | Class declarations, forward declarations |
| `market.cpp` | All method implementations |
| `utils.h` | `genericSearch<T>`, `toLowerCase`, `containsIgnoreCase` |

---

## 6. Class Diagram (UML)

```
┌─────────────────────────────┐
│           <<abstract>>      │
│             User            │
├─────────────────────────────┤
│ # userId   : string         │
│ # password : string         │
│ # branch   : string         │
│ # batch    : string         │
│ # year     : int            │
│ # roll     : int            │
│ # wallet   : double         │
├─────────────────────────────┤
│ + displayProfile()          │
│ + addMoney(double)          │
│ + deductMoney(double): bool │
│ + getWallet(): double       │
│ + getUserId(): string       │
│ + menu() = 0  [pure virtual]│
│ friend operator>>           │
└────────────┬────────────────┘
             │
    ┌────────┴────────┐
    │                 │
┌───▼──────────┐  ┌──▼──────────────────┐
│    Seller    │  │        Buyer         │
├──────────────┤  ├──────────────────────┤
│-myProducts   │  │ - cart: vector       │
│-inbox        │  │ - inbox: vector      │
├──────────────┤  │ - sellers*: ptr      │
│+addProduct() │  ├──────────────────────┤
│+removeProduct│  │ + viewProducts()     │
│+addMessage() │  │ + viewCart()         │
│+viewInbox()  │  │ + searchProducts()   │
│+menu()       │  │ + viewInbox()        │
└──────────────┘  │ + addMessage()       │
                  │ + setSellers()       │
                  │ + menu()             │
                  └──────────────────────┘

┌────────────────────┐
│      Product       │
├────────────────────┤
│ - name   : string  │
│ - desc   : string  │
│ - category: string │
│ - sellerId: string │
│ - cost   : double  │
├────────────────────┤
│ + display()        │
│ + getName()        │
│ + getCost()        │
│ + getCategory()    │
│ + getSellerId()    │
└────────────────────┘
```

---

## 7. How to Compile and Run

### Requirements
- g++ compiler (C++11 or later)
- Terminal / Command Prompt

### Compile
```bash
g++ src/main.cpp src/market.cpp -o campusmart
```

### Run
```bash
# Linux / macOS
./campusmart

# Windows
campusmart.exe
```

---

## 8. Sample Walkthrough

```
========= CAMPUS MART =========
1. New User
2. Seller Login
3. Buyer Login
4. Exit

> 1  →  Register as Seller
  Enter User ID : CS24B1034
  Enter Password: pass123
  Seller registered successfully!

> 2  →  Seller Login
  Add Product → "Graph Theory Book", ₹150, Category: Books

> 1  →  Register as Buyer
  Enter User ID : EC24B0021

> 3  →  Buyer Login
  Search: "graph"  →  finds "Graph Theory Book"
  Buy  →  ₹150 deducted from buyer, credited to seller
```

---

## 9. Key Design Decisions

**Wallet initialized to ₹1000** — Every new user starts with a default balance so testing is possible without manually adding money first.

**Cart availability check** — Before buying from the cart, the system verifies the product still exists in `allProducts`. If it was purchased by another buyer in the same session, the stale cart entry is auto-removed and the buyer is notified.

**ID validation via exception** — Using `throw` inside `operator>>` and `catch` in `main.cpp` cleanly separates validation logic from registration logic, following good OOP design.

**Pointer to sellers in Buyer** — `Buyer` holds a `vector<Seller>*` set at login time. This allows buyers to send messages to actual seller objects and receive replies, enabling a live messaging system within a session.

---

## 10. Limitations

- Data is not persisted — all users and products are lost when the program exits (no file I/O).
- Product names are not unique system-wide — two sellers can list items with the same name.
- Single-session only — multiple buyers cannot run concurrently.

---

## 11. Conclusion

CampusMart successfully demonstrates the core pillars of Object Oriented Programming in C++:

| Concept | Where Used |
|---------|-----------|
| Classes & Encapsulation | `Product`, `User`, `Seller`, `Buyer` |
| Inheritance | `Seller` and `Buyer` extend `User` |
| Polymorphism | Virtual `menu()` overridden in subclasses |
| Friend & Operator Overloading | `operator>>` for validated input |
| Templates | `genericSearch<T>` in `utils.h` |
| Exception Handling | ID validation, search edge cases |

The project simulates a real-world marketplace scenario and handles edge cases like invalid IDs, insufficient wallet balance, stale cart items, and empty search results gracefully.
