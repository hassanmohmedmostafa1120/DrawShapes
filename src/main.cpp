#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

using namespace sf;

class MyShape {
protected:
    float x, y;
    Color color;

public:
    MyShape(float x, float y, Color col)
        : x(x), y(y), color(col) {}

    virtual void draw(RenderWindow& window) {};   
};

class Rectangle : public MyShape {
private:
    float width, height;

public:
    Rectangle(float x, float y, float w, float h, Color col)
        : MyShape(x, y, col), width(w), height(h) {}

    void draw(RenderWindow& window) override {
        RectangleShape rect(Vector2f(width, height));
        rect.setPosition({x, y});
        rect.setFillColor(color);
        window.draw(rect);
    }
};

class Circle : public MyShape {
private:
    float radius;

public:
    Circle(float x, float y, float r, Color col)
        : MyShape(x, y, col), radius(r) {}

    void draw(RenderWindow& window) override {
        CircleShape circle(radius);
        circle.setPosition({x, y});
        circle.setFillColor(color);
        window.draw(circle);
    }
};

class Triangle : public MyShape {
private:
    float radius;   
public:
    Triangle(float x, float y, float r, Color col)
        : MyShape(x, y, col), radius(r) {}

    void draw(RenderWindow& window) override {
        CircleShape triangle(radius, 3);
        triangle.setPosition({x, y});
        triangle.setFillColor(color);
        window.draw(triangle);
    }
};

class Square : public MyShape {
private:
    float side;

public:
    Square(float x, float y, float s, Color col)
        : MyShape(x, y, col), side(s) {}

    void draw(RenderWindow& window) override {
        RectangleShape square(Vector2f(side, side));
        square.setPosition({x, y});
        square.setFillColor(color);
        window.draw(square);
    }
};

int main() {
    RenderWindow window(VideoMode({800, 600}), "Shapes");
    window.setFramerateLimit(60);

   /*MyShape* shapes[5] = {
        new Rectangle(50.f, 80.f, 160.f, 90.f, Color::Red),
        new Circle(260.f, 75.f, 55.f, Color::Green),
        new Triangle(430.f, 75.f, 60.f, Color::Blue),
        new Square(600.f, 75.f, 100.f, Color::Yellow),
        NULL  
    }; */


        MyShape* shapes[7] = {
        new Circle(250.f, 120.f, 200.f, Color::Yellow),
         new Circle(300.f, 120.f, 55.f, Color::White),
        new Circle(450.f, 120.f, 55.f, Color::White),
         new Circle(350.f, 150.f, 10.f, Color::Black),
         new Circle(500.f, 150.f, 10.f, Color::Black),
        new Triangle(370.f, 250.f, 60.f, Color::Black),
        NULL  
    };

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<Event::Closed>()) {
                window.close();
            }
        }

        window.clear(Color(50, 50, 50));

          Rectangle *r1 =  new Rectangle(60.f, 470.f,200.f, 100.f,  Color::Green);
        r1->draw(window);

        

        for (int i = 0; shapes[i] != NULL; ++i) {
            (**(shapes + i)).draw(window);
        }

        window.display();
    }

  
    return 0;
}