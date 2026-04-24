#include "src.hpp"
using namespace std;

int main() {
    int n;
    cin >> n;

    permutation p(n);
    for (int i = 0; i < n; i++) {
        cin >> p.data[i];
    }

    // Display identity
    permutation identity(n);
    apply(identity, p.data, n);
    for (int i = 0; i < n; i++) {
        cout << p.data[i] << " ";
    }
    cout << endl;

    // Reset and apply p
    for (int i = 0; i < n; i++) {
        p.data[i] = (i == 0 ? 2 : (i == 1 ? 3 : (i == 2 ? 1 : 0)));
    }
    for (int i = 0; i < n; i++) {
        cout << p.data[i] << " ";
    }
    cout << endl;

    // Test inverse
    permutation inv = p.inverse();
    inv.display();
    cout << endl;

    // Test composition
    permutation p2(n);
    p2.data[0] = 1; p2.data[1] = 0; p2.data[2] = 3; p2.data[3] = 2;
    (p * p2).display();
    cout << endl;

    // Test transposition
    transposition t(0, 1);
    t.display();
    cout << endl;

    // Apply transposition to array
    int arr[] = {0, 1, 2, 3};
    apply(t, arr, 4);
    for (int i = 0; i < 4; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // Test transposition to permutation
    t.to_permutation().display();
    cout << endl;

    // Another test
    int arr2[] = {0, 1, 2, 3};
    apply(t, arr2, 4);
    for (int i = 0; i < 4; i++) {
        cout << arr2[i] << " ";
    }
    cout << endl;

    // Test with original example
    int arr3[] = {3, 1, 2, 0};
    apply(p, arr3, 4);
    for (int i = 0; i < 4; i++) {
        cout << arr3[i] << " ";
    }
    cout << endl;

    // Test cycle
    int elems[] = {2, 3, 1};
    cycle c(3, elems);
    c.to_permutation().display();
    cout << endl;

    return 0;
}