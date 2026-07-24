#include <iostream>
#include <string>

using namespace std;

class Product {
  private:
    double price;

  public:
    Product(double p) : price(p) {}
    double virtual getPrice() const = 0;
    virtual ~Product() = default;
};

class Laptop : public Product {
  private:
    double price;

  public:
    Laptop(double p) : Product(p) {}
    double getPrice() const override {
      return price;
    };
};

class Mouse : public Product {
  private:
    double price;

  public:
    Mouse(double p) : Product(p) {}
    double getPrice() const override {
      return price;
    };
};

int main() {
  Product* laptop = new Laptop(1200.0);
  Product* mouse = new Mouse(25.0);

  return 0;
}