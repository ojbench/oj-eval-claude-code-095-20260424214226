#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>

class permutation {
public:
    int n;
    int *data;

    // Constructor: creates identity permutation
    permutation(int size) : n(size) {
        data = new int[n];
        for (int i = 0; i < n; i++) {
            data[i] = i;
        }
    }

    // Copy constructor
    permutation(const permutation &other) : n(other.n) {
        data = new int[n];
        for (int i = 0; i < n; i++) {
            data[i] = other.data[i];
        }
    }

    // Destructor
    ~permutation() {
        delete[] data;
    }

    // Assignment operator
    permutation &operator=(const permutation &other) {
        if (this != &other) {
            delete[] data;
            n = other.n;
            data = new int[n];
            for (int i = 0; i < n; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Display as [a0 a1 a2 ...]
    void display() const {
        std::cout << "[";
        for (int i = 0; i < n; i++) {
            if (i > 0) std::cout << " ";
            std::cout << data[i];
        }
        std::cout << "]";
    }

    // Get inverse permutation
    permutation inverse() const {
        permutation result(n);
        for (int i = 0; i < n; i++) {
            result.data[data[i]] = i;
        }
        return result;
    }

    // Composition: this * other (this after other)
    permutation operator*(const permutation &other) const {
        permutation result(n);
        for (int i = 0; i < n; i++) {
            result.data[i] = data[other.data[i]];
        }
        return result;
    }
};

class cycle {
public:
    int k;
    int *elements;

    // Constructor: creates cycle from given elements
    cycle(int size, const int *elems) : k(size) {
        elements = new int[k];
        for (int i = 0; i < k; i++) {
            elements[i] = elems[i];
        }
    }

    // Copy constructor
    cycle(const cycle &other) : k(other.k) {
        elements = new int[k];
        for (int i = 0; i < k; i++) {
            elements[i] = other.elements[i];
        }
    }

    // Destructor
    ~cycle() {
        delete[] elements;
    }

    // Assignment operator
    cycle &operator=(const cycle &other) {
        if (this != &other) {
            delete[] elements;
            k = other.k;
            elements = new int[k];
            for (int i = 0; i < k; i++) {
                elements[i] = other.elements[i];
            }
        }
        return *this;
    }

    // Display as {a0 a1 a2 ...}
    void display() const {
        std::cout << "{";
        for (int i = 0; i < k; i++) {
            if (i > 0) std::cout << " ";
            std::cout << elements[i];
        }
        std::cout << "}";
    }

    // Convert cycle to permutation
    permutation to_permutation() const {
        // Find the max element to determine permutation size
        int max_elem = 0;
        for (int i = 0; i < k; i++) {
            if (elements[i] > max_elem) max_elem = elements[i];
        }
        permutation result(max_elem + 1);

        // Initialize as identity
        for (int i = 0; i <= max_elem; i++) {
            result.data[i] = i;
        }

        // Apply cycle: each element maps to the next in cycle
        for (int i = 0; i < k; i++) {
            result.data[elements[i]] = elements[(i + 1) % k];
        }

        return result;
    }
};

class transposition {
public:
    int a, b;

    // Constructor
    transposition(int x, int y) : a(x), b(y) {}

    // Display as {a b}
    void display() const {
        std::cout << "{" << a << " " << b << "}";
    }

    // Convert transposition to permutation
    permutation to_permutation() const {
        int max_val = (a > b) ? a : b;
        permutation result(max_val + 1);

        // Initialize as identity
        for (int i = 0; i <= max_val; i++) {
            result.data[i] = i;
        }

        // Swap a and b
        result.data[a] = b;
        result.data[b] = a;

        return result;
    }
};

// Function to apply permutation to array
void apply(const permutation &p, int *arr, int size) {
    int *temp = new int[size];

    // Copy original array to temp
    for (int i = 0; i < size; i++) {
        temp[i] = arr[i];
    }

    // Apply permutation: new_arr[i] = old_arr[p.data[i]]
    for (int i = 0; i < size && i < p.n; i++) {
        arr[i] = temp[p.data[i]];
    }

    delete[] temp;
}

// Function to apply cycle to array
void apply(const cycle &c, int *arr, int size) {
    if (c.k == 0) return;

    int *temp = new int[size];

    // Copy original array to temp
    for (int i = 0; i < size; i++) {
        temp[i] = arr[i];
    }

    // Apply cycle
    for (int i = 0; i < c.k; i++) {
        int current = c.elements[i];
        int next = c.elements[(i + 1) % c.k];
        if (current < size) {
            arr[current] = temp[next];
        }
    }

    delete[] temp;
}

// Function to apply transposition to array
void apply(const transposition &t, int *arr, int size) {
    if (t.a < size && t.b < size) {
        int temp = arr[t.a];
        arr[t.a] = arr[t.b];
        arr[t.b] = temp;
    }
}

#endif