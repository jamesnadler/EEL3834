#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cmath> // included for abs()

using namespace std;

class TestRecord {
    protected:
        string id;
        double nominal, measured;
    public:
        TestRecord(string testId, double nominalValue, double measuredValue) : id(testId), nominal(nominalValue), measured(measuredValue) {} // base constructor. initializes base class member variables.
        
        virtual ~TestRecord() {} // base destructor

        double percentError() const { // calculates percent error using the provided formula
            double percentError = (abs(measured - nominal) / nominal) * 100; 
            return percentError;
        }

        bool operator<(const TestRecord& other) const { // compares the percent errors of two test records
            return percentError() < other.percentError();
        }

        string getId() const {
            return id;
        }
        
        virtual string typeName() const = 0;
        virtual double tolerance() const = 0;
        virtual void print(ostream& out) const = 0;
};

class ResistorTest : public TestRecord {
    public:
        ResistorTest(string id, double nominal, double measured) : TestRecord(id, nominal, measured) {}
        string typeName() const override {
            return "Resistor";
        }

        double tolerance() const override {
            return 5.00;
        }

        void print(ostream& out) const override {
            out << fixed << setprecision(2);
            out << id << " | " << typeName() << " | Nominal: " << nominal << " | Measured: " << measured << " | Error: " << percentError() << "% | ";
            // displays the test record formatted to two decimal places

            // prints pass if the measurement is within its tolerance
            if (percentError() <= tolerance()) {
                out << "PASS" << endl;
            }
            else {
                out << "FAIL" << endl;
            }
        }
};

class VoltageTest : public TestRecord {
    public:
        VoltageTest(string id, double nominal, double measured) : TestRecord(id, nominal, measured) {}
        string typeName() const override {
            return "Voltage";
        }

        double tolerance() const override {
            return 2.00;
        }

        void print(ostream& out) const override {
            out << fixed << setprecision(2);
            out << id << " | " << typeName() << " | Nominal: " << nominal << " | Measured: " << measured << " | Error: " << percentError() << "% | ";
            // displays the test record formatted to two decimal places

            // prints pass if the measurement is within its tolerance
            if (percentError() <= tolerance()) {
                out << "PASS" << endl;
            }
            else {
                out << "FAIL" << endl;
            }
        }
};

int countPassing(TestRecord** records, int count);

int main() {
    string fileName;

    cout << "Welcome to the Electrical Test Report Generator!" << endl;
    cout << "Enter input file name: ";
    cin >> fileName;

    ifstream inputFile(fileName); // creates an input file stream and attempts to open the file

    if (inputFile.fail()) {
        cout << "Error: Unable to open input file." << endl;
        return 0;
    }

    int count;
    inputFile >> count; // read total number of measurements from file

    TestRecord** records = new TestRecord*[count]; // dynamically allocates an array of pointers of the base class
    
    for (int i = 0; i < count; i++) {
        char type;
        string id;
        double nominal, measured;

        inputFile >> type >> id >> nominal >> measured; // read the four values from input file

        // creates an appropriate derived class object based on the measured type from input file
        if (type == 'R') {
            records[i] = new ResistorTest(id,nominal, measured);
        }
        else {
            records[i] = new VoltageTest(id, nominal, measured); 
        }
    }

    inputFile.close(); // closes the file

    int passed = countPassing(records, count);
    int failed = count - passed;
    // calculates the number of passing and failing measurements

    TestRecord* highestPercentError = records[0]; // assumes first measurement has the highest percent error

    for (int i = 1; i < count; i++) { // uses overloaded < operator to find highest percent error
        if (*highestPercentError < *records[i]) {
            highestPercentError = records[i];
        }
    }

    ofstream resultFile("results.txt");
    ofstream historyFile("history.txt", ios::app);
    // overwrites results.txt and opens history.txt in append mode

    if (resultFile.fail() || historyFile.fail()) { // this whole block only occurs if one of the result files fail
        cout << "Error: Unable to open output file." << endl;
        
        resultFile.close();
        historyFile.close();
        // closes the files

        for (int i = 0; i < count; i++) { // loops through records[] to free space of dynamically allocated objects
            delete records[i];
        }

        delete[] records; // deletes the dynamic array records[]

        return 0;
    }

    cout << endl;
    cout << "Electrical Test Report" << endl;    
    resultFile << "Electrical Test Report" << endl;

    for (int i = 0; i < count; i++) {
        records[i]->print(cout);
        records[i]->print(resultFile);
    }

    cout << endl;
    cout << "Total tests: " << count << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Worst test: " << highestPercentError->getId() << endl;

    resultFile << endl << "Total tests: " << count << endl << "Passed: " << passed << endl << "Failed: " << failed << endl << "Worst test: " << highestPercentError->getId() << endl;
    // writes the same console message to results.txt

    historyFile << "Tests: " << count << " | Passed: " << passed << " | Failed: " << failed << " | Worst: " << highestPercentError->getId() << endl;
    // appends a new history line to history.txt

    resultFile.close();
    historyFile.close();
    // closes the files

    for (int i = 0; i < count; i++) { // loops through records[] to free space of dynamically allocated objects
        delete records[i];
    }

    delete[] records; // deletes the dynamic array records[]

    cout << endl;
    cout << "Report saved to results.txt" << endl;
    cout << "History updated in history.txt" << endl;
    cout << "Good Bye!" << endl;

    return 0;
}

int countPassing(TestRecord** records, int count) {
    if (count == 0) { // recursive base case
        return 0;
    }

    if (records[count - 1]->percentError() <= records[count - 1]->tolerance()) {
        return 1 + countPassing(records, count - 1);
    } // checks if the last measurement is within its tolerance. if so, increment

    else { // continues the recursion without incrementing
        return countPassing(records, count - 1);
    }
}