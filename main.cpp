#include <iostream>
#include <vector>
#include <string>
#include <memory> // Required for smart pointers
#include <cmath>  // For M_PI

// 1. ABSTRACTION: Abstract Base Class
// We define a general concept of a "Shape" that cannot exist on its own.
class Shape {
protected:
    int id;
    std::string type;

public:
    Shape(int id, std::string type) : id(id), type(type) {}

    // VIRTUAL DESTRUCTOR: Crucial for cleanup when using pointers to base classes
    virtual ~Shape() {} 

    // PURE VIRTUAL METHODS: Forces children to implement these (Polymorphism)
    virtual void draw() const = 0;
    virtual double getArea() const = 0;

    // Standard Getter
    std::string getType() const { return type; }
    int getId() const { return id; }
};

// 2. INHERITANCE: Derived Class Circle
class Circle : public Shape {
private:
    double radius;

public:
    Circle(int id, double r) : Shape(id, "Circle"), radius(r) {}

    // OVERRIDING methods
    void draw() const override {
        std::cout << "[Graphic Engine]: Drawing Circle (ID: " << id 
                  << ") with radius " << radius << std::endl;
    }

    double getArea() const override {
        return M_PI * radius * radius;
    }
};

// 3. INHERITANCE: Derived Class Rectangle
class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(int id, double w, double h) : Shape(id, "Rectangle"), width(w), height(h) {}

    void draw() const override {
        std::cout << "[Graphic Engine]: Drawing Rectangle (ID: " << id 
                  << ") with dimensions " << width << "x" << height << std::endl;
    }

    double getArea() const override {
        return width * height;
    }
};

// 4. ENCAPSULATION: The "Canvas" or Manager Class
// This manages the lifecycle of the objects.
class CADSystem {
private:
    // POLYMORPHISM IN ACTION: A vector of pointers to the Base class.
    // We use unique_ptr to handle memory automatically (no 'delete' needed).
    std::vector<std::unique_ptr<Shape>> shapes;
    int nextId = 1;

public:
    void addCircle(double radius) {
        // make_unique creates the object and wraps it in a smart pointer
        shapes.push_back(std::make_unique<Circle>(nextId++, radius));
        std::cout << ">> Added Circle." << std::endl;
    }

    void addRectangle(double width, double height) {
        shapes.push_back(std::make_unique<Rectangle>(nextId++, width, height));
        std::cout << ">> Added Rectangle." << std::endl;
    }

    void renderAll() {
        std::cout << "\n--- Rendering 2D View ---" << std::endl;
        if (shapes.empty()) {
            std::cout << "Canvas is empty." << std::endl;
            return;
        }
        // Range-based for loop using const reference
        for (const auto& shape : shapes) {
            shape->draw(); // Dynamic Binding: Decides at runtime which draw() to call
        }
        std::cout << "-----------------------\n" << std::endl;
    }

    void showStats() {
        std::cout << "\n--- Project Statistics ---" << std::endl;
        double totalArea = 0;
        for (const auto& shape : shapes) {
            std::cout << "ID: " << shape->getId() << " | Type: " << shape->getType() 
                      << " | Area: " << shape->getArea() << std::endl;
            totalArea += shape->getArea();
        }
        std::cout << "Total Geomtery Area: " << totalArea << std::endl;
    }
};

// Main Menu Logic
int main() {
    CADSystem myCad;
    int choice;
    double v1, v2;

    std::cout << "Welcome to Mini-MicroStation (CLI)" << std::endl;

    while (true) {
        std::cout << "\n1. Add Circle\n2. Add Rectangle\n3. Render/Draw\n4. Show Stats\n5. Exit\nSelect: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            std::cout << "Enter Radius: ";
            std::cin >> v1;
            myCad.addCircle(v1);
            break;
        case 2:
            std::cout << "Enter Width and Height: ";
            std::cin >> v1 >> v2;
            myCad.addRectangle(v1, v2);
            break;
        case 3:
            myCad.renderAll();
            break;
        case 4:
            myCad.showStats();
            break;
        case 5:
            std::cout << "Exiting..." << std::endl;
            return 0;
        default:
            std::cout << "Invalid command." << std::endl;
        }
    }
    return 0;
}