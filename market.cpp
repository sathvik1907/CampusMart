#include "market.h"
#include <algorithm>
#include <stdexcept>
#include "utils.h"
using namespace std;

// ---------- Product Implementation ----------
Product::Product() {}

Product::Product(const string &n,
                 const string &d,
                 double c,
                 const string &cat,
                 const string &sid)
    : name(n), desc(d), cost(c), category(cat), sellerId(sid) {}

void Product::display() const
{
    cout << "\nName: " << name
         << "\nDescription: " << desc
         << "\nCost: " << cost
         << "\nCategory: " << category
         << "\nSeller ID: " << sellerId << "\n";
}

string Product::getCategory() const { return category; }
string Product::getSellerId() const { return sellerId; }
double Product::getCost() const { return cost; }
string Product::getName() const { return name; }

// ---------- User Implementation ----------
User::User() : wallet(1000), year(0), roll(0) {}
User::User(string id, string pass) : userId(id), password(pass), wallet(1000) {}

void User::displayProfile()
{
    cout << "\n--- Profile ---";
    cout << "\nUser ID: " << userId;
    cout << "\nBranch: " << branch;
    cout << "\nYear of Joining: 20" << year;
    cout << "\nBatch: " << batch;
    cout << "\nRoll: " << roll;
    cout << "\nWallet: " << wallet << "\n";
}

void User::addMoney(double amt)
{
    if (amt > 0)
        wallet += amt;
}

bool User::deductMoney(double amt)
{
    if (wallet >= amt)
    {
        wallet -= amt;
        return true;
    }
    return false;
}

double User::getWallet() const { return wallet; }
string User::getUserId() const { return userId; }
string User::getPassword() const { return password; }

istream &operator>>(istream &in, User &u)
{
    cout << "Enter User ID : ";
    in >> u.userId;

    if (u.userId.length() != 9)
    {
        throw invalid_argument(
            "Invalid ID format! Expected format like CS24B1034");
    }
    else
    {
        u.branch = u.userId.substr(0, 2);

        if (u.branch != "CS" &&
            u.branch != "EC" &&
            u.branch != "ME" &&
            u.branch != "EE" &&
            u.branch != "SM" &&
            u.branch != "ID")
        {
            throw invalid_argument("Invalid Branch Code!");
        }

        u.year = stoi(u.userId.substr(2, 2));

        u.batch = u.userId.substr(4, 1);

        if (u.batch != "B" && u.batch != "D")
        {
            throw invalid_argument("Invalid Batch! Use B or D.");
        }

        u.roll = stoi(u.userId.substr(5, 4));
    }

    cout << "Enter Password: ";
    in >> u.password;

    return in;
}

// ---------- Seller Implementation ----------
Seller::Seller() {}
Seller::Seller(string id, string pass) : User(id, pass) {}

void Seller::addProduct(vector<Product> &allProducts)
{
    string n, d;
    double c;
    int catChoice;
    string category;

    cout << "\nEnter product name: ";
    cin.ignore();
    getline(cin, n);
    cout << "Enter description: ";
    getline(cin, d);
    cout << "Enter cost: ";
    cin >> c;

    if (c <= 0)
    {
        cout << "Invalid price.\n";
        return;
    }

    cout << "\nSelect category:\n";
    cout << "1. Stationeries\n2. Accessories\n3. Electronics\n4. Furniture\n";
    cout << "5. Books\n6. Musical Instruments\n7. Sports Equipment\n8. Other\n";
    cout << "Enter choice: ";
    cin >> catChoice;

    switch (catChoice)
    {
    case 1:
        category = "Stationeries";
        break;
    case 2:
        category = "Accessories";
        break;
    case 3:
        category = "Electronics";
        break;
    case 4:
        category = "Furniture";
        break;
    case 5:
        category = "Books";
        break;
    case 6:
        category = "Musical Instruments";
        break;
    case 7:
        category = "Sports Equipment";
        break;
    default:
        category = "Other";
        break;
    }

    Product p(n, d, c, category, userId);
    allProducts.push_back(p);
    myProducts.push_back(p);
    cout << "\nProduct added successfully!\n";
}

void Seller::addMessage(const string &msg)
{
    inbox.push_back(msg);
}
void Seller::viewInbox(vector<Buyer> &buyers)
{
    cout << "\n--- Inbox Messages ---\n";

    if (inbox.empty())
    {
        cout << "No messages.\n";
        return;
    }

    for (size_t i = 0; i < inbox.size(); i++)
    {
        cout << "\n[" << i + 1 << "] " << inbox[i] << "\n";
    }

    cout << "\n1. Delete All Messages";
    cout << "\n2. Reply";
    cout << "\n3. Back";
    cout << "\nChoice: ";
    int ch;
    cin >> ch;

    if (ch == 1)
    {
        inbox.clear();
        cout << "Inbox cleared.\n";
    }
    else if (ch == 2)
    {
        int msgNo;

        cout << "Reply to message number: ";
        cin >> msgNo;

        cin.ignore();

        string reply;

        if (msgNo < 1 || msgNo > (int)inbox.size())
        {
            cout << "Invalid message number.\n";
            return;
        }

        cout << "Enter reply: ";
        getline(cin, reply);

        string buyerID;

        string selected = inbox[msgNo - 1];

        size_t start = selected.find("(");
        size_t end = selected.find(")");

        if (start != string::npos &&
            end != string::npos)
        {
            buyerID = selected.substr(
                start + 1,
                end - start - 1);
        }

        for (auto &b : buyers)
        {
            if (b.getUserId() == buyerID)
            {
                b.addMessage(
                    "Reply from Seller (" +
                    userId +
                    "): " +
                    reply);

                cout << "Reply sent.\n";

                break;
            }
        }
    }
}

void Seller::removeProduct(const string &productName)
{
    for (auto it = myProducts.begin(); it != myProducts.end(); ++it)
    {
        if (it->getName() == productName)
        {
            myProducts.erase(it);
            return;
        }
    }
}

void Seller::menu()
{
    cout << "\n--- Seller Menu ---";
    cout << "\n1. View Profile\n2. Add Product\n3. View Inbox\n4. Add Money\n5. Logout\n";
}

// ---------- Buyer Implementation ----------
Buyer::Buyer() : sellers(nullptr) {}
void Buyer::addMessage(const string &msg)
{
    inbox.push_back(msg);
}

void Buyer::viewInbox()
{
    cout << "\n---Buyer Inbox ---\n";

    if (inbox.empty())
    {
        cout << "No messages.\n";
        return;
    }

    for (size_t i = 0; i < inbox.size(); i++)
    {
        cout << "\n[" << i + 1 << "] "
             << inbox[i] << endl;
    }
}
Buyer::Buyer(string id, string pass) : User(id, pass) {}

void Buyer::setSellers(vector<Seller> *s)
{
    sellers = s;
}

void Buyer::viewProducts(vector<Product> &allProducts)
{

    if (sellers == nullptr)
    {
        cout << "Seller database unavailable!\n";
        return;
    }
    if (allProducts.empty())
    {
        cout << "\nNo items available yet!\n";
        return;
    }

    cout << "\nAvailable Categories:\n";
    cout << "1. Stationeries\n2. Accessories\n3. Electronics\n4. Furniture\n";
    cout << "5. Books\n6. Musical Instruments\n7. Sports Equipment\n8. Other\n";
    cout << "Select category number: ";
    int catChoice;
    cin >> catChoice;

    if (catChoice < 1 || catChoice > 8)
    {
        cout << "Invalid category!\n";
        return;
    }
    string chosenCat;
    switch (catChoice)
    {
    case 1:
        chosenCat = "Stationeries";
        break;
    case 2:
        chosenCat = "Accessories";
        break;
    case 3:
        chosenCat = "Electronics";
        break;
    case 4:
        chosenCat = "Furniture";
        break;
    case 5:
        chosenCat = "Books";
        break;
    case 6:
        chosenCat = "Musical Instruments";
        break;
    case 7:
        chosenCat = "Sports Equipment";
        break;
    default:
        chosenCat = "Other";
        break;
    }

    cout << "\n--- " << chosenCat << " Items ---\n";
    vector<int> indexes;
    int i = 1;
    for (size_t j = 0; j < allProducts.size(); ++j)
    {
        if (allProducts[j].getCategory() == chosenCat)
        {
            cout << "\n[" << i << "] ";
            allProducts[j].display();
            indexes.push_back(j);
            i++;
        }
    }

    if (indexes.empty())
    {
        cout << "\nNo items in this category.\n";
        return;
    }

    cout << "\nSelect item number to view options (0 to exit): ";
    int sel;
    cin >> sel;
    if (sel <= 0 || sel > (int)indexes.size())
        return;

    Product chosen = allProducts[indexes[sel - 1]];
    cout << "\n1. Buy Item\n2. Add to Cart\n3. Ask Query / Meeting Request\n4. Filter by Max Price\nChoice: ";
    int op;
    cin >> op;

    if (op == 1)
    {
        if (deductMoney(chosen.getCost()))
        {
            cout << "\nPurchase successful for " << chosen.getName()
                 << "! Remaining wallet: " << getWallet() << "\n";

            string targetName = chosen.getName();
            string sellerID = chosen.getSellerId();

            for (auto it = allProducts.begin(); it != allProducts.end(); ++it)
            {
                if (it->getName() == targetName && it->getSellerId() == sellerID)
                {
                    allProducts.erase(it);
                    break;
                }
            }

            for (auto &s : *sellers)
            {
                if (s.getUserId() == sellerID)
                {

                    s.addMoney(chosen.getCost());

                    s.removeProduct(targetName);

                    break;
                }
            }
        }
        else
            cout << "\nInsufficient balance!\n";
    }
    else if (op == 2)
    {
        cart.push_back(chosen);
        cout << "\nItem added to cart.\n";
    }
    else if (op == 3)
    {

        cin.ignore();

        cout << "\nEnter your query or meeting request: ";

        string msg;
        getline(cin, msg);

        string fullMessage = "From User (" + userId + "): " + msg;

        for (auto &s : *sellers)
        {

            if (s.getUserId() == chosen.getSellerId())
            {

                s.addMessage(fullMessage);

                cout << "\nMessage sent to seller.\n";

                break;
            }
        }
    }

    else if (op == 4)
    {
        double limit;
        cout << "\nEnter maximum price you can spend: ";
        cin >> limit;

        // TEMPLATE SEARCH: filter all items in this category with price < limit
        auto filteredIndexes = genericSearch(indexes, [&](int idx)
                                             { return allProducts[idx].getCost() <= limit; });

        if (filteredIndexes.empty())
        {
            cout << "\nNo items under this price.\n";
            return;
        }

        cout << "\n--- Products Below ₹" << limit << " ---\n";
        for (size_t i = 0; i < filteredIndexes.size(); i++)
        {
            cout << "\n[" << i + 1 << "] ";
            allProducts[indexes[filteredIndexes[i]]].display();
        }
        return;
    }
}

void Buyer::viewCart(vector<Product> &allProducts)
{
    if (sellers == nullptr)
    {
        cout << "Seller database unavailable!\n";
        return;
    }

    if (cart.empty())
    {
        cout << "\nYour cart is empty.\n";
        return;
    }

    cout << "\n--- Your Cart ---";

    for (size_t i = 0; i < cart.size(); ++i)
    {
        cout << "\n[" << i + 1 << "] "
             << cart[i].getName()
             << " - ₹"
             << cart[i].getCost();
    }

    cout << "\n\n1. Remove Item";
    cout << "\n2. Buy Item";
    cout << "\n3. Back";
    cout << "\nChoice: ";

    int choice;
    cin >> choice;

    if (choice == 1)
    {
        cout << "Enter item number to remove: ";

        int idx;
        cin >> idx;

        if (idx > 0 && idx <= (int)cart.size())
        {
            cout << cart[idx - 1].getName()
                 << " removed from cart.\n";

            cart.erase(cart.begin() + idx - 1);
        }
        else
        {
            cout << "Invalid item number.\n";
        }
    }

    else if (choice == 2)
    {
        cout << "Enter item number to buy: ";

        int idx;
        cin >> idx;

        if (idx > 0 && idx <= (int)cart.size())
        {
            Product chosen = cart[idx - 1];
            string sellerID = chosen.getSellerId();
            string productName = chosen.getName();

            // Check if item still exists in marketplace (wasn't already sold)
            bool stillAvailable = false;
            for (auto &p : allProducts)
            {
                if (p.getName() == productName && p.getSellerId() == sellerID)
                {
                    stillAvailable = true;
                    break;
                }
            }

            if (!stillAvailable)
            {
                cout << "\nSorry, this item is no longer available (already sold).\n";
                cart.erase(cart.begin() + idx - 1); // auto-remove stale cart entry
                return;
            }

            if (deductMoney(chosen.getCost()))
            {
                cout << "\nPurchase successful!\n";

                // Add money to seller
                for (auto &s : *sellers)
                {
                    if (s.getUserId() == sellerID)
                    {
                        s.addMoney(chosen.getCost());
                        s.removeProduct(productName);
                        break;
                    }
                }

                // Remove from marketplace
                for (auto it = allProducts.begin(); it != allProducts.end(); ++it)
                {
                    if (it->getName() == productName && it->getSellerId() == sellerID)
                    {
                        allProducts.erase(it);
                        break;
                    }
                }

                // Remove from cart
                cart.erase(cart.begin() + idx - 1);

                cout << "Remaining wallet balance: ₹" << getWallet() << "\n";
            }
            else
            {
                cout << "\nInsufficient balance!\n";
            }
        }
        else
        {
            cout << "Invalid item number.\n";
        }
    }

    else if (choice == 3)
    {
        return;
    }

    else
    {
        cout << "Invalid choice.\n";
    }
}
void Buyer::searchProducts(vector<Product> &allProducts)
{
    if (sellers == nullptr)
    {
        cout << "Seller database unavailable!\n";
        return;
    }
    try
    {
        if (allProducts.empty())
            throw runtime_error("No products available!");

        cin.ignore();
        cout << "\nEnter product keyword: ";
        string key;
        getline(cin, key);

        if (key.empty())
            throw invalid_argument("Search key cannot be empty!");

        // ------ TEMPLATE SEARCH ------
        auto foundIndexes = genericSearch(allProducts, [&](const Product &p)
                                          { return containsIgnoreCase(p.getName(), key); });

        // ------ No matches ------
        if (foundIndexes.empty())
            throw runtime_error("No matching products found!");

        cout << "\n--- Search Results ---\n";
        for (size_t i = 0; i < foundIndexes.size(); i++)
        {
            cout << "\n[" << i + 1 << "] ";
            allProducts[foundIndexes[i]].display();
        }

        cout << "\nSelect item number (0 to cancel): ";
        int sel;
        cin >> sel;

        if (sel <= 0 || sel > (int)foundIndexes.size())
            return;

        Product chosen = allProducts[foundIndexes[sel - 1]];

        cout << "\n1. Buy Item\n2. Add to Cart\n3. Ask Query / Meeting Request\nChoice: ";
        int op;
        cin >> op;

        if (op == 1)
        {
            if (!deductMoney(chosen.getCost()))
                throw runtime_error("Insufficient balance!");

            cout << "Purchase successful!\n";

            string sellerID = chosen.getSellerId();
            string productName = chosen.getName();

            // Remove from allProducts
            for (auto it = allProducts.begin(); it != allProducts.end(); ++it)
            {
                if (it->getName() == productName && it->getSellerId() == sellerID)
                {
                    allProducts.erase(it);
                    break;
                }
            }

            // Remove from seller's myProducts

            for (auto &s : *sellers)
            {

                if (s.getUserId() == sellerID)
                {

                    s.addMoney(chosen.getCost());

                    s.removeProduct(productName);

                    break;
                }
            }
        }

        else if (op == 2)
        {
            cart.push_back(chosen);
            cout << "Added to cart.\n";
        }

        else if (op == 3)
        {
            cin.ignore();
            cout << "Enter your query: ";
            string msg;
            getline(cin, msg);

            string full = "From User (" + userId + "): " + msg;

            for (auto &s : *sellers)
            {
                if (s.getUserId() == chosen.getSellerId())
                {
                    s.addMessage(full);
                    cout << "Message sent.\n";
                    break;
                }
            }
        }

        else
        {
            throw invalid_argument("Invalid option!");
        }
    }
    catch (exception &e)
    {
        cout << "\nError: " << e.what() << "\n";
    }
}
void Buyer::menu()
{
    cout << "\n--- Buyer Menu ---";
    cout << "\n1. View Profile";
    cout << "\n2. View Products";
    cout << "\n3. View Cart";
    cout << "\n4. Add Money";
    cout << "\n5. Search Items";
    cout << "\n6. View Inbox";
    cout << "\n7. Logout\n";
}
