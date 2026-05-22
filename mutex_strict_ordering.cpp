#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

using namespace std;

mutex accountLock1;
mutex accountLock2;
mutex logLock;

int account1 = 1000;
int account2 = 2000;

void logTransaction(const string& msg) {
    lock_guard<mutex> guard(logLock);
    cout << msg << endl;
    this_thread::sleep_for(chrono::milliseconds(50));
}

void transferAtoB(int amount) {
    cout << "Thread A: locking account1" << endl;
    lock_guard<mutex> lock1(accountLock1);

    this_thread::sleep_for(chrono::milliseconds(100));

    cout << "Thread A: locking account2" << endl;
    lock_guard<mutex> lock2(accountLock2);

    account1 -= amount;
    account2 += amount;

    logTransaction("Thread A: transferred money");
}

void transferBtoA(int amount) {
    cout << "Thread B: locking account1" << endl;
    lock_guard<mutex> lock1(accountLock1);

    this_thread::sleep_for(chrono::milliseconds(100));

    cout << "Thread B: locking account2" << endl;
    lock_guard<mutex> lock2(accountLock2);

    account2 -= amount;
    account1 += amount;

    logTransaction("Thread B: transferred money");
}

void auditAccounts() {
    cout << "Audit: locking account1" << endl;
    lock_guard<mutex> lock1(accountLock1);

    this_thread::sleep_for(chrono::milliseconds(50));

    cout << "Audit: locking account2" << endl;
    lock_guard<mutex> lock2(accountLock2);

    cout << "Audit: locking log" << endl;
    lock_guard<mutex> logGuard(logLock);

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
