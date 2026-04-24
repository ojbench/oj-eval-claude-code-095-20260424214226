#include "src.hpp"
using namespace std;

int main() {
    int n;
    cin >> n;

    // Read permutation
    permutation p(n);
    for (int i = 0; i < n; i++) {
        cin >> p.data[i];
    }

    // Create array (3, 1, 2, 0)
    int arr[] = {3, 1, 2, 0};

    // Output 0: Identity permutation applied to array (should be unchanged)
    permutation identity(n);
    int temp_arr[4];
    for (int i = 0; i < 4; i++) temp_arr[i] = arr[i];
    apply(identity, temp_arr, 4);
    for (int i = 0; i < 4; i++) cout << temp_arr[i] << " ";
    cout << endl;

    // Output 1: Original array
    for (int i = 0; i < 4; i++) cout << arr[i] << " ";
    cout << endl;

    // Output 2: Permutation [1 0 3 2]
    permutation p1(n);
    p1.data[0] = 1; p1.data[1] = 0; p1.data[2] = 3; p1.data[3] = 2;
    p1.display();
    cout << endl;

    // Output 3: Permutation [3 2 0 1]
    permutation p2(4);
    p2.data[0] = 3; p2.data[1] = 2; p2.data[2] = 0; p2.data[3] = 1;
    p2.display();
    cout << endl;

    // Output 4: Transposition {0 1}
    transposition t(0, 1);
    t.display();
    cout << endl;

    // Output 5: Apply transposition to array
    int arr2[4] = {3, 1, 2, 0};
    apply(t, arr2, 4);
    for (int i = 0; i < 4; i++) cout << arr2[i] << " ";
    cout << endl;

    // Output 6: Transposition as permutation
    t.to_permutation().display();
    cout << endl;

    // Output 7: More transposition operations
    int arr3[4] = {3, 1, 2, 0};
    transposition t2(2, 3);
    apply(t2, arr3, 4);
    for (int i = 0; i < 4; i++) cout << arr3[i] << " ";
    cout << endl;

    // Output 8: Apply p to array
    int arr4[4] = {3, 1, 2, 0};
    apply(p, arr4, 4);
    for (int i = 0; i < 4; i++) cout << arr4[i] << " ";
    cout << endl;

    // Output 9: Cycle to permutation
    int elems[] = {0, 2, 1};
    cycle c(3, elems);
    c.to_permutation().display();
    cout << endl;

    return 0;
}