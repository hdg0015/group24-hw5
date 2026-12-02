#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
using namespace std;

const int TOTAL_RUNS = 10000;
const int AARON_ODDS = 33;
const int BOB_ODDS = 50;
const int CHARLIE_ODDS = 100;

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

int main() {
    srand(time(0));
    cout << "*** Welcome to the Duel Simulator ***\n";

    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    int aaron1 = 0, bob1 = 0, charlie1 = 0;
    int aaron2 = 0, bob2 = 0, charlie2 = 0;
    bool A, B, C;

    cout << "Ready to test strategy 1 (run " << TOTAL_RUNS << " times):\n";
    for (int i = 0; i < TOTAL_RUNS; i++) {
        A = true; B = true; C = true;
        while (at_least_two_alive(A, B, C)) {
            if (A) Aaron_shoots1(B, C);
            if (B) Bob_shoots(A, C);
            if (C) Charlie_shoots(A, B);
        }
        if (A) aaron1++;
        if (B) bob1++;
        if (C) charlie1++;
    }
    cout << "Aaron won " << aaron1 << "/" << TOTAL_RUNS << " duels or "
         << 100.0 * aaron1 / TOTAL_RUNS << "%\n";
    cout << "Bob won " << bob1 << "/" << TOTAL_RUNS << " duels or "
         << 100.0 * bob1 / TOTAL_RUNS << "%\n";
    cout << "Charlie won " << charlie1 << "/" << TOTAL_RUNS << " duels or "
         << 100.0 * charlie1 / TOTAL_RUNS << "%\n\n";

    cout << "Ready to test strategy 2 (run " << TOTAL_RUNS << " times):\n";
    for (int i = 0; i < TOTAL_RUNS; i++) {
        A = true; B = true; C = true;
        bool first_turn = true;
        while (at_least_two_alive(A, B, C)) {
            if (A) {
                if (first_turn) Aaron_shoots2(B, C);
                else Aaron_shoots1(B, C);
                first_turn = false;
            }
            if (B) Bob_shoots(A, C);
            if (C) Charlie_shoots(A, B);
        }
        if (A) aaron2++;
        if (B) bob2++;
        if (C) charlie2++;
    }
    cout << "Aaron won " << aaron2 << "/" << TOTAL_RUNS << " duels or "
         << 100.0 * aaron2 / TOTAL_RUNS << "%\n";
    cout << "Bob won " << bob2 << "/" << TOTAL_RUNS << " duels or "
         << 100.0 * bob2 / TOTAL_RUNS << "%\n";
    cout << "Charlie won " << charlie2 << "/" << TOTAL_RUNS << " duels or "
         << 100.0 * charlie2 / TOTAL_RUNS << "%\n\n";

    if (aaron2 > aaron1) cout << "Strategy 2 is better than strategy 1.\n";
    else cout << "Strategy 1 is better than strategy 2.\n";
    return 0;
}

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    int count = 0;
    if (A_alive) count++;
    if (B_alive) count++;
    if (C_alive) count++;
    return count >= 2;
}

void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    assert(B_alive || C_alive);
    int r = rand() % 100;
    if (r < AARON_ODDS) {
        if (C_alive) C_alive = false;
        else B_alive = false;
    }
}

void Bob_shoots(bool& A_alive, bool& C_alive) {
    assert(A_alive || C_alive);
    int r = rand() % 100;
    if (r < BOB_ODDS) {
        if (C_alive) C_alive = false;
        else A_alive = false;
    }
}

void Charlie_shoots(bool& A_alive, bool& B_alive) {
    assert(A_alive || B_alive);
    int r = rand() % 100;
    if (r < CHARLIE_ODDS) {
        if (B_alive) B_alive = false;
        else A_alive = false;
    }
}

void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    assert(B_alive || C_alive);
    if (B_alive && C_alive) {
        return;
    }
    Aaron_shoots1(B_alive, C_alive);
}

void test_at_least_two_alive(void) {
    cout << "Unit Testing 1: Function - at_least_two_alive()\n";
    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed ...\n";
    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed ...\n";
    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed ...\n";
    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed ...\n";
    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed ...\n";
    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed ...\n";
}

void test_Aaron_shoots1(void) {
    cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    bool b, c;

    cout << "Case 1: Bob alive, Charlie alive\n";
    cout << "Aaron is shooting at Charlie\n";
    b = true; c = true;
    Aaron_shoots1(b, c);
    assert(b == true);
    if (c) cout << "Aaron misses.\n";
    else cout << "Charlie is dead.\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    cout << "Aaron is shooting at Charlie\n";
    b = false; c = true;
    Aaron_shoots1(b, c);
    assert(b == false);
    if (c) cout << "Aaron misses.\n";
    else cout << "Charlie is dead.\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    cout << "Aaron is shooting at Bob\n";
    b = true; c = false;
    Aaron_shoots1(b, c);
    assert(c == false);
    if (b) cout << "Aaron misses.\n";
    else cout << "Bob is dead.\n";
}

void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";
    bool a, c;

    cout << "Case 1: Aaron alive, Charlie alive\n";
    cout << "Bob is shooting at Charlie\n";
    a = true; c = true;
    Bob_shoots(a, c);
    assert(a == true);
    if (c) cout << "Bob misses.\n";
    else cout << "Charlie is dead.\n";

    cout << "Case 2: Aaron dead, Charlie alive\n";
    cout << "Bob is shooting at Charlie\n";
    a = false; c = true;
    Bob_shoots(a, c);
    assert(a == false);
    if (c) cout << "Bob misses.\n";
    else cout << "Charlie is dead.\n";

    cout << "Case 3: Aaron alive, Charlie dead\n";
    cout << "Bob is shooting at Aaron\n";
    a = true; c = false;
    Bob_shoots(a, c);
    assert(c == false);
    if (a) cout << "Bob misses.\n";
    else cout << "Aaron is dead.\n";
}

void test_Charlie_shoots(void) {
    cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";
    bool a, b;

    cout << "Case 1: Aaron alive, Bob alive\n";
    cout << "Charlie is shooting at Bob\n";
    a = true; b = true;
    Charlie_shoots(a, b);
    assert(a == true);
    assert(b == false);
    cout << "Bob is dead.\n";

    cout << "Case 2: Aaron dead, Bob alive\n";
    cout << "Charlie is shooting at Bob\n";
    a = false; b = true;
    Charlie_shoots(a, b);
    assert(a == false);
    assert(b == false);
    cout << "Bob is dead.\n";

    cout << "Case 3: Aaron alive, Bob dead\n";
    cout << "Charlie is shooting at Aaron\n";
    a = true; b = false;
    Charlie_shoots(a, b);
    assert(a == false);
    assert(b == false);
    cout << "Aaron is dead.\n";
}

void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    bool b, c;

    cout << "Case 1: Bob alive, Charlie alive\n";
    cout << "Aaron intentionally misses his first shot\n";
    b = true; c = true;
    Aaron_shoots2(b, c);
    assert(b == true);
    assert(c == true);
    cout << "Both Bob and Charlie are alive.\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    cout << "Aaron is shooting at Charlie\n";
    b = false; c = true;
    Aaron_shoots2(b, c);
    assert(b == false);
    if (c) cout << "Aaron misses.\n";
    else cout << "Charlie is dead.\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    cout << "Aaron is shooting at Bob\n";
    b = true; c = false;
    Aaron_shoots2(b, c);
    assert(c == false);
    if (b) cout << "Aaron misses.\n";
    else cout << "Bob is dead.\n";
}
