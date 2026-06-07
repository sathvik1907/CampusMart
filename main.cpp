#include "market.h"
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<Product> allProducts;
    vector<Seller> sellers;
    vector<Buyer> buyers;

    while (true)
    {
        cout << "\n========= CAMPUS MART =========";
        cout << "\n1. New User\n2. Seller Login\n3. Buyer Login\n4. Exit\n";
        cout << "Enter choice: ";
        int ch;
        cin >> ch;

        if (ch == 1)
        {
            cout << "\nAre you a (1) Seller or (2) Buyer? ";
            int type;
            cin >> type;
            if (type == 1)
            {

                Seller s;

                try
                {
                    cin >> s;
                }
                catch (exception &e)
                {
                    cout << e.what() << "\n";
                    continue;
                }
                bool exists = false;

                for (auto &x : sellers)
                {
                    if (x.getUserId() == s.getUserId())
                    {
                        exists = true;
                        break;
                    }
                }

                if (exists)
                {
                    cout << "Seller ID already exists!\n";
                }
                else
                {
                    sellers.push_back(s);
                    cout << "\nSeller registered successfully!\n";
                }
            }
            else
            {
                Buyer b;

                try
                {
                    cin >> b;
                }
                catch (exception &e)
                {
                    cout << e.what() << "\n";
                    continue;
                }

                bool exists = false;

                for (auto &x : buyers)
                {
                    if (x.getUserId() == b.getUserId())
                    {
                        exists = true;
                        break;
                    }
                }

                if (exists)
                {
                    cout << "Buyer ID already exists!\n";
                }
                else
                {
                    buyers.push_back(b);
                    cout << "\nBuyer registered successfully!\n";
                }
            }
        }

        else if (ch == 2)
        { // Seller login
            if (sellers.empty())
            {
                cout << "No sellers yet!\n";
                continue;
            }
            string id, pass;
            cout << "Enter Seller ID: ";
            cin >> id;
            cout << "Enter Password: ";
            cin >> pass;

            bool found = false;
            for (auto &s : sellers)
            {
                if (s.getUserId() == id && s.getPassword() == pass)
                {
                    found = true;
                    int opt;
                    do
                    {
                        s.menu();
                        cout << "\nEnter choice: ";
                        cin >> opt;
                        switch (opt)
                        {
                        case 1:
                            s.displayProfile();
                            break;
                        case 2:
                            s.addProduct(allProducts);
                            break;
                        case 3:
                            s.viewInbox(buyers);
                            break;
                        case 4:
                        {
                            double amt;
                            cout << "Enter amount to add: ";
                            cin >> amt;
                            s.addMoney(amt);
                            cout << "Amount added. New balance: " << s.getWallet() << "\n";
                            break;
                        }
                        }
                    } while (opt != 5);
                    break;
                }
            }
            if (!found)
                cout << "Invalid credentials.\n";
        }

        else if (ch == 3)
        { // Buyer login
            if (buyers.empty())
            {
                cout << "No buyers yet!\n";
                continue;
            }
            string id, pass;
            cout << "Enter Buyer ID: ";
            cin >> id;
            cout << "Enter Password: ";
            cin >> pass;

            bool found = false;
            for (auto &b : buyers)
            {
                if (b.getUserId() == id && b.getPassword() == pass)
                {
                    b.setSellers(&sellers);
                    found = true;
                    int opt;
                    do
                    {
                        b.menu();
                        cout << "\nEnter choice: ";
                        cin >> opt;
                        switch (opt)
                        {
                        case 1:
                            b.displayProfile();
                            break;
                        case 2:
                            b.viewProducts(allProducts);
                            break;
                        case 3:
                            b.viewCart(allProducts);
                            break;
                        case 4:
                        {
                            double amt;
                            cout << "Enter amount to add: ";
                            cin >> amt;
                            b.addMoney(amt);
                            cout << "Amount added. New balance: " << b.getWallet() << "\n";
                            break;
                        }
                        case 5:
                            b.searchProducts(allProducts);
                            break;
                        case 6:
                            b.viewInbox();
                            break;
                        }
                    } while (opt != 7);
                    break;
                }
            }
            if (!found)
                cout << "Invalid credentials.\n";
        }

        else if (ch == 4)
            break;
    }

    return 0;
}
