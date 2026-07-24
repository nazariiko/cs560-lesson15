#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Customer {
  public:
    string name;
    Customer(const string& n): name(n) {}
};

class Product {
  private:
    double price;

  public:
    Product(double p) : price(p) {}
    double getPrice() const { return price; }
    virtual string getName() const = 0;
    virtual ~Product() = default;
};

class Laptop : public Product {
  public:
    Laptop(double p) : Product(p) {}
    string getName() const override { return "Laptop"; }
};

class Mouse : public Product {
  public:
    Mouse(double p) : Product(p) {}
    string getName() const override { return "Mouse"; }
};

class OrderItem {
  public:
    Product* product;
    int quantity;
    OrderItem(Product* p, int q) : product(p), quantity(q) {}
};

class Order {
  private:
    vector<OrderItem*> orderItems;

  public:
    Customer& customer;
    Order(Customer& c) : customer(c) {}
    void addItem(Product* p, int quantity) {
      orderItems.push_back(new OrderItem(p, quantity));
    }
    void printInvoice() {
      cout << "Customer: " << customer.name << " | Items: ";
      double total = 0.0;
      for (size_t i = 0; i < orderItems.size(); ++i) {
        OrderItem* item = orderItems[i];
        cout << item->product->getName() << " (x" << item->quantity << ")";
        if (i + 1 < orderItems.size()) cout << ", ";
        total += item->product->getPrice() * item->quantity;
      }
      cout << " | Total: " << total << "\n";
    }
    ~Order() {
      for (OrderItem* orderItem : orderItems) {
        delete orderItem;
      }
    }
};

void test1() {
  Product* laptop = new Laptop(1200.0);
  Product* mouse = new Mouse(25.0);

  Customer customer("Ivan");
  Order order(customer);

  order.addItem(laptop, 1);
  order.addItem(mouse, 2);

  order.printInvoice();

  delete laptop;
  delete mouse;
}

void test2() {
  Customer customer("Olena");

  Product* laptop = new Laptop(999.0);
  Product* mouse = new Mouse(20.0);

  Order order1(customer);
  order1.addItem(laptop, 1);
  order1.printInvoice();

  Order order2(customer);
  order2.addItem(mouse, 3);
  order2.printInvoice();

  delete laptop;
  delete mouse;
}

void test3() {
  Customer customer("Petro");
  Order order(customer);

  order.printInvoice();
}

int main() {
  test1();
  test2();
  test3();

  return 0;
}