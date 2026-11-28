#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Food
{
public:
    virtual void Show() = 0;
    virtual ~Food() {}
};

class Pizza : public Food
{
public:
    void Show() override
    {
        cout << "Pizza" << endl;
    }
};

class Burger : public Food
{
public:
    void Show() override
    {
        cout << "Burger" << endl;
    }
};

class Sushi : public Food
{
public:
    void Show() override
    {
        cout << "Sushi" << endl;
    }
};

class Order
{
private:
    unique_ptr<Food> food;
    int status;

public:
    Order(unique_ptr<Food> f)
    {
        food = move(f);
        status = 1;
    }

    void Show()
    {
        cout << "Food: ";
        food->Show();

        if (status == 1)
            cout << "Status: Accepted" << endl;

        else if (status == 2)
            cout << "Status: Cooking" << endl;

        else if (status == 3)
            cout << "Status: Delivered" << endl;
    }

    void NextStatus()
    {
        if (status < 3)
        {
            status++;
        }
        else
        {
            cout << "Order already delivered!" << endl;
        }
    }
};

int main()
{
    unique_ptr<Food> food;
    int choice;

    cout << "1. Pizza" << endl;
    cout << "2. Burger" << endl;
    cout << "3. Sushi" << endl;

    cout << "Choose food: ";
    cin >> choice;

    if (choice == 1)
        food = make_unique<Pizza>();

    else if (choice == 2)
        food = make_unique<Burger>();

    else if (choice == 3)
        food = make_unique<Sushi>();

    else
    {
        cout << "Error!" << endl;
        return 0;
    }

    Order order(move(food));

    order.Show();

    order.NextStatus();
    order.Show();

    order.NextStatus();
    order.Show();

    order.NextStatus();

    return 0;
}