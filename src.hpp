#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <string>

using namespace std;

struct Permutation {
    int n;
    int *data;

    // Constructor: creates permutation from array
    Permutation(int *arr, int size) : n(size) {
        data = new int[n];
        for (int i = 0; i < n; i++) {
            data[i] = arr[i];
        }
    }

    // Default constructor
    Permutation() : n(0), data(nullptr) {}

    // Copy constructor
    Permutation(const Permutation &other) : n(other.n) {
        data = new int[n];
        for (int i = 0; i < n; i++) {
            data[i] = other.data[i];
        }
    }

    // Destructor
    ~Permutation() {
        delete[] data;
    }

    // Apply permutation to itself
    void apply(const Permutation &other) {
        int *temp = new int[n];
        for (int i = 0; i < n; i++) {
            temp[i] = data[other.data[i]];
        }
        delete[] data;
        data = temp;
    }

    // Get data array
    int* get_data() const {
        return data;
    }

    // Get size
    int get_size() const {
        return n;
    }
};

class Cycle {
public:
    int k;
    int *elements;

    // Constructor: creates cycle from given elements
    Cycle(int *elems, int size) : k(size) {
        elements = new int[k];
        for (int i = 0; i < k; i++) {
            elements[i] = elems[i];
        }
    }

    // Default constructor
    Cycle() : k(0), elements(nullptr) {}

    // Copy constructor
    Cycle(const Cycle &other) : k(other.k) {
        elements = new int[k];
        for (int i = 0; i < k; i++) {
            elements[i] = other.elements[i];
        }
    }

    // Destructor
    ~Cycle() {
        delete[] elements;
    }

    // Get data array
    int* get_data() const {
        return elements;
    }

    // Get size
    int get_size() const {
        return k;
    }
};

class Transposition {
public:
    int a, b;

    // Constructor
    Transposition(int x, int y) : a(x), b(y) {}

    // Default constructor
    Transposition() : a(0), b(0) {}

    // Get elements
    int* get_elements() const {
        int *elems = new int[2];
        elems[0] = a;
        elems[1] = b;
        return elems;
    }
};

// Stream operators
ostream& operator<<(ostream &os, const Permutation &p) {
    os << "[";
    for (int i = 0; i < p.n; i++) {
        if (i > 0) os << " ";
        os << p.data[i];
    }
    os << "]";
    return os;
}

ostream& operator<<(ostream &os, const Cycle &c) {
    os << "{";
    for (int i = 0; i < c.k; i++) {
        if (i > 0) os << " ";
        os << c.elements[i];
    }
    os << "}";
    return os;
}

ostream& operator<<(ostream &os, const Transposition &t) {
    os << "{" << t.a << " " << t.b << "}";
    return os;
}

// Multiplication operator for permutations
Permutation operator*(const Permutation &p1, const Permutation &p2) {
    int *result = new int[p1.n];
    for (int i = 0; i < p1.n; i++) {
        result[i] = p1.data[p2.data[i]];
    }
    Permutation result_perm(result, p1.n);
    delete[] result;
    return result_perm;
}

#endif