/*
  CSC 222 - NumberArray Class Program (Single File Version)
  Student: Marvin McCuller

  Requirements:
  - Dynamic array of floating-point numbers (double)
  - Constructor with default size (MAX_SIZE)
  - Destructor frees memory + prints message
  - setNumber / getNumber with bounds checking
  - getMin / getMax / getAverage
  - print() for testing
  - Test program uses <random>, precision = 1 decimal place, tests out-of-bounds
*/

#include <iostream>
#include <iomanip>
#include <random>
#include <stdexcept>

using namespace std;

class NumberArray {
private:
    int size_;
    double* data_;

    static const int MAX_SIZE = 10;
    static constexpr double DEFAULT_VALUE = 10000.0;

    bool inBounds(int index) const {
        return index >= 0 && index < size_;
    }

public:
    // Constructor (default size = MAX_SIZE)
    NumberArray(int size = MAX_SIZE)
        : size_(size), data_(nullptr)
    {
        if (size_ <= 0) size_ = MAX_SIZE;

        data_ = new double[size_];
        for (int i = 0; i < size_; i++) data_[i] = 0.0;
    }

    // Copy constructor (Rule of 3)
    NumberArray(const NumberArray& other)
        : size_(other.size_), data_(nullptr)
    {
        data_ = new double[size_];
        for (int i = 0; i < size_; i++) data_[i] = other.data_[i];
    }

    // Assignment operator (Rule of 3)
    NumberArray& operator=(const NumberArray& other) {
        if (this == &other) return *this;

        delete[] data_;
        size_ = other.size_;
        data_ = new double[size_];
        for (int i = 0; i < size_; i++) data_[i] = other.data_[i];

        return *this;
    }

    // Destructor
    ~NumberArray() {
        delete[] data_;
        cout << "The destructor is running" << endl;
    }

    int getSize() const { return size_; }

    // Mutator: store a number at an index
    void setNumber(int index, double value) {
        if (!inBounds(index)) {
            cout << "The index is out of the bounds of the array, number not stored" << endl;
            return;
        }
        data_[index] = value;
    }

    // Accessor: retrieve a number at an index
    double getNumber(int index) const {
        if (!inBounds(index)) {
            cout << "The Index is out of the bounds of the array, returning default" << endl;
            return DEFAULT_VALUE;
        }
        return data_[index];
    }

    double getMin() const {
        if (size_ <= 0) return 0.0;
        double mn = data_[0];
        for (int i = 1; i < size_; i++) if (data_[i] < mn) mn = data_[i];
        return mn;
    }

    double getMax() const {
        if (size_ <= 0) return 0.0;
        double mx = data_[0];
        for (int i = 1; i < size_; i++) if (data_[i] > mx) mx = data_[i];
        return mx;
    }

    double getAverage() const {
        if (size_ <= 0) return 0.0;
        double sum = 0.0;
        for (int i = 0; i < size_; i++) sum += data_[i];
        return sum / size_;
    }

    void print() const {
        for (int i = 0; i < size_; i++) {
            cout << data_[i];
            if (i != size_ - 1) cout << " ";
        }
        cout << endl;
    }
};

int main() {
    cout << fixed << setprecision(1);

    cout << "----- Test constructors -----" << endl;

    cout << "From default constructor: Array of size 10" << endl;
    {
        NumberArray arrDefault;   // size 10
        arrDefault.print();

        cout << "\nFrom constructor with parameters: Array of size 15" << endl;
        NumberArray arrParam(15);
        arrParam.print();

        cout << "\n----- Test mutator -----" << endl;

        // Fill with random numbers
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<double> dist(0.0, 99.9);

        cout << "Array filled with numbers:" << endl;
        for (int i = 0; i < arrParam.getSize(); i++) {
            arrParam.setNumber(i, dist(gen));
        }
        arrParam.print();

        cout << "\nTrying to set a number with an out of bounds index (20):" << endl;
        arrParam.setNumber(20, 55.5);

        cout << "\n----- Test accessors -----" << endl;
        cout << "Access item at index 5: " << arrParam.getNumber(5) << endl;

        cout << "\nAccess item at index 20 (out of bounds): " << arrParam.getNumber(20) << endl;

        cout << "\nThe minimum value in the array is: " << arrParam.getMin() << endl;
        cout << "The maximum value in the array is: " << arrParam.getMax() << endl;
        cout << "The average of the values in the array is: " << arrParam.getAverage() << endl;
    }
    // destructors run here (prints message)

    return 0;
}