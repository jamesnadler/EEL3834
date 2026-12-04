#include <iostream>
#include <iomanip>

using namespace std;

const double pi = 3.14159; // global constant used by area and perimeter functions

class Shape { // this is the abstract base class. the other classes inherit information from this one.
    protected:
        int shapeNumber; // a protected variable that derived classes can access
    public:
        Shape(int number) {
            shapeNumber = number;
        }
        int getShapeNumber() const {
            return shapeNumber;
        }

        virtual double area() const = 0;
        virtual double perimeter() const = 0;
        virtual void displayInfo() const = 0;
        // pure virtual functions that are overwritten by derived classes

        virtual ~Shape() {} // Shape destructor
};

class Circle : public Shape { // a derived class with information inherited from Shape. 
    private:
        double radius;
    public:
        Circle(int number, double radius) : Shape(number), radius(radius) {} // Circle constructor that inherits shapenumber from base class
       
        double area() const override {
            double area = pi * radius * radius;
            return area;
        }
        double perimeter() const override {
            double perimeter = 2 * pi * radius;
            return perimeter;
        }
        // overwritten area and perimeter functions that use the global constant pi to make circle calculations

        void displayInfo() const override {
            cout << "Shape " << shapeNumber << ": Circle" << endl;
            cout << "Radius: " << fixed << setprecision(2) << radius << endl;
            cout << "Area: " << fixed << setprecision(2) << area() << endl;
            cout << "Perimeter: " << fixed << setprecision(2) << perimeter() << endl;
        }
};

class Rectangle : public Shape {
    private:
        double length;
        double width;
    public:
        Rectangle(int number, double length, double width) : Shape(number), length(length), width(width) {} // Rectangle constructor that inherits shapenumber from base class
       
        double area() const override {
            double area = length * width;
            return area;
        }
        double perimeter() const override {
            double perimeter = 2*(length + width);
            return perimeter;
        }
        // separately overwritten area and perimeter functions that make rectangle calculations

        void displayInfo() const override {
            cout << "Shape " << shapeNumber << ": Rectangle" << endl;
            cout << "Length: " << fixed << setprecision(2) << length << endl;
            cout << "Width: " << fixed << setprecision(2) << width << endl;
            cout << "Area: " << fixed << setprecision(2) << area() << endl;
            cout << "Perimeter: " << fixed << setprecision(2) << perimeter() << endl;
        }
};


double totalAreaRecursive(Shape* shapes[], int count);

double totalPerimeter(Shape* shapes[], int count);

int largestAreaIndex(Shape* shapes[], int count);


int main() {

    cout << "Welcome to the Shape Collection Analyzer!" << endl;
    cout << endl;

    int numberOfCircles;
    int numberOfRectangles;

    while (true) { // loops until valid input is entered for number of circles
        cout << "Enter the number of circles (1-5): ";
        cin >> numberOfCircles;

        if (numberOfCircles >= 1 && numberOfCircles <= 5) {
            break; // ends loop
        }
        else {
            cout << "Invalid input! Enter an integer from 1 to 5." << endl;
        }
    }

    while (true) { // loops until valid input is entered for number of rectangles
        cout << "Enter the number of rectangles (1-5): ";
        cin >> numberOfRectangles;

        if (numberOfRectangles >= 1 && numberOfRectangles <= 5) {
            break; // ends loop
        }
        else {
            cout << "Invalid input! Enter an integer from 1 to 5." << endl;
        }
    }

    int totalShapes = numberOfCircles + numberOfRectangles;
 
    Shape** shapes = new Shape*[totalShapes]; // dynamic pointer array

    for (int i=0; i<numberOfCircles; i++) { // prompts user to enter the radius for the amount of circles they specified
        double radius;

        while (true) {
            cout << "Enter radius for Shape " << i+1 << " (Circle): "; // uses i+1 because i starts at 0
            cin >> radius;
        
            if (radius > 0 && radius <= 1000) {
                break; // ends loop
            }
            else {
                cout << "Invalid input! Enter a value greater than 0 and at most 1000." << endl;
            }
        }

        shapes[i] = new Circle(i+1, radius); // creates a new class instance of Circle on the heap
    }

    for (int i=0; i<numberOfRectangles; i++) { // prompts user to enter the length & width for the amount of rectangles they specified
        double length;
        double width;

        int index = numberOfCircles + i; // offsets the index to store rectangles after circles for the shapes[] array
        int shapeNumber = index + 1; // converts the array index to a shape number starting at 1

        while (true) {
            cout << "Enter length for Shape " << shapeNumber << " (Rectangle): ";
            cin >> length;
        
            if (length > 0 && length <= 1000) {
                break; // ends loop
            }
            else {
                cout << "Invalid input! Enter a value greater than 0 and at most 1000." << endl;
            }
        }

        while (true) {
            cout << "Enter width for Shape " << shapeNumber << " (Rectangle): ";
            cin >> width;
        
            if (width > 0 && width <= 1000) {
                break; // ends loop
            }
            else {
                cout << "Invalid input! Enter a value greater than 0 and at most 1000." << endl;
            }
        }

        shapes[index] = new Rectangle(shapeNumber, length, width); // creates a new class instance of Rectangle on the heap

    }

    cout << endl;
    cout << "Shape Collection Report" << endl;
    cout << endl;

    for (int i=0; i<totalShapes; i++) { // for every shape in shapes, prints its information using the overwritten member function displayInfo()
        shapes[i]->displayInfo();
        cout << endl;
    }

    int largestIndex = largestAreaIndex(shapes, totalShapes); // stores the index with the largest area using the largestAreaIndex() function

    cout << "Total area: " << fixed << setprecision(2) << totalAreaRecursive(shapes, totalShapes) << endl; // calculates total area using totalAreaRecursive()
    cout << "Total perimeter: " << fixed << setprecision(2) << totalPerimeter(shapes, totalShapes) << endl; // calculates total perimeter using totalPerimeter()
    cout << "Largest area: Shape " << shapes[largestIndex]->getShapeNumber() << endl; // uses the getShapeNumber() member function to access the shape number at the defined index largestIndex
    cout << endl;

    for (int i=0; i<totalShapes; i++) { // frees the memory of each dynamically allocated object pointed to by shapes[i]
        delete shapes[i];
        shapes[i] = nullptr;
    }

    delete[] shapes; // frees the memory of the dynamic array shapes[]
    shapes = nullptr;

    cout << "Good Bye!" << endl;


    return 0;
}

double totalAreaRecursive(Shape* shapes[], int count) { // uses recursion to call itself. it adds up the total area of the shapes by calling the area() member function and adding that total to the previous instance.
    if (count == 0) {
        return 0.0;
    }

    return shapes[count-1]->area() + totalAreaRecursive(shapes, count-1);
}

double totalPerimeter(Shape* shapes[], int count) { // works in the same way as totalAreaRecursive, just calls perimeter() instead of area()
    if (count == 0) {
        return 0.0;
    }

    return shapes[count-1]->perimeter() + totalPerimeter(shapes, count-1);
}

int largestAreaIndex(Shape* shapes[], int count) { // compares the area of each shape in the shapes[] array and stores the index at which that largest area occurs
    int largestIndex = 0;

    for (int i = 0; i < count; i++) {
        if (shapes[i]->area() > shapes[largestIndex]->area()) {
            largestIndex = i;
        }
    }

    return largestIndex;
}