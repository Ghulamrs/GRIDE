// shapes.cpp - C++ as the cpp examples write it
#include <vector>
#include <string>

namespace geo {

class Shape {
public:
    Shape(const std::string &name) : name_(name) {}
    virtual ~Shape() {}
    virtual double area() const = 0;
    const std::string &name() const { return name_; }
private:
    std::string name_;
    int id_;
};

class Circle : public Shape {
public:
    explicit Circle(double r);
    double area() const;
private:
    double radius_;
};

Circle::Circle(double r) : Shape("circle"), radius_(r) {}

double Circle::area() const
{
    const double pi = 3.14159;
    return pi * radius_ * radius_;
}

} // namespace geo

static std::vector<geo::Shape *> registry;
int counter;

template <typename T>
T largest(const std::vector<T> &items)
{
    T best = items[0];
    for (std::size_t i = 1; i < items.size(); ++i)
        if (best < items[i]) best = items[i];
    return best;
}

int main()
{
    geo::Circle c(2.0);
    std::vector<double> sizes;
    sizes.push_back(c.area());
    double big = largest(sizes);
    auto count = sizes.size();
    registry.push_back(&c);
    try {
        counter = static_cast<int>(big + count);
    } catch (const std::exception &e) {
        counter = -1;
    }
    return counter;
}
