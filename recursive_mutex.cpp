#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

using namespace std;

recursive_mutex globalLock;

int account1 = 1000;
int account2 = 2000;

void logTransaction(const string& msg) {
    lock_guard<recursive_mutex> guard(globalLock);
    cout << msg << endl;
    this_thread::sleep_for(chrono::milliseconds(50));
}

void transferAtoB(int amount) {
    lock_guard<recursive_mutex> guard(globalLock);

    cout << "Thread A: transferring money" << endl;
    this_thread::sleep_for(chrono::milliseconds(100));

    account1 -= amount;
    account2 += amount;

    logTransaction("Thread A: transferred money");
}

void transferBtoA(int amount) {
    lock_guard<recursive_mutex> guard(globalLock);

    cout << "Thread B: transferring money" << endl;
    this_thread::sleep_for(chrono::milliseconds(100));

    account2 -= amount;
    account1 += amount;

    logTransaction("Thread B: transferred money");
}

void auditAccounts() {
    lock_guard<recursive_mutex> guard(globalLock);

    cout << "Audit: reading balances" << endl;
    this_thread::sleep_for(chrono::milliseconds(50));

    cout << "Audit Report: "
         << "A=" << account1
         << ", B=" << account2 << endl;
}

int main() {
    thread t1(transferAtoB, 100);
    thread t2(transferBtoA, 50);
    thread t3(auditAccounts);

    t1.join();
    t2.join();
    t3.join();

    cout << "Final Balances: A=" << account1 << ", B=" << account2 << endl;
    return 0;
}