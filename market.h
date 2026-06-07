#ifndef MARKET_H
#define MARKET_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Forward declaration
class Buyer;

class Product
{
private:
    string name;
    string desc;
    string category;
    string sellerId;
    double cost;

public:
    Product();

    Product(const string &n,
            const string &d,
            double c,
            const string &cat,
            const string &sid);

    void display() const;

    string getCategory() const;
    string getSellerId() const;
    double getCost() const;
    string getName() const;
};

class User
{
protected:
    string userId;
    string password;
    string branch;
    string batch;

    int year;
    int roll;

    double wallet;

public:
    User();
    User(string id, string pass);

    virtual ~User() {}

    virtual void menu() = 0;

    void displayProfile();

    void addMoney(double amt);
    bool deductMoney(double amt);

    double getWallet() const;

    string getUserId() const;
    string getPassword() const;

    friend istream &operator>>(istream &in, User &u);
};

class Seller : public User
{
private:
    vector<Product> myProducts;
    vector<string> inbox;

public:
    Seller();
    Seller(string id, string pass);

    void addProduct(vector<Product> &allProducts);

    void removeProduct(const string &productName);

    void addMessage(const string &msg);

    // Seller can reply to buyers
    void viewInbox(vector<Buyer> &buyers);

    void menu() override;
};

class Buyer : public User
{
private:
    vector<Product> cart;

    // Inbox for seller replies
    vector<string> inbox;

    vector<Seller> *sellers;

public:
    Buyer();
    Buyer(string id, string pass);

    void setSellers(vector<Seller> *s);

    // Inbox functions
    void addMessage(const string &msg);
    void viewInbox();

    void viewProducts(vector<Product> &allProducts);

    void searchProducts(vector<Product> &allProducts);

    // Updated cart function
    void viewCart(vector<Product> &allProducts);

    void menu() override;
};

#endif