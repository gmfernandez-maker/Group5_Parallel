#include <chrono>
#include <iostream>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>

using namespace std;

shared_mutex accountDataLock;
mutex logLock;

int account1 = 1000;
int account2 = 2000;

void logTransaction(const string& msg) {
    lock_guard<mutex> guard(logLock);
    cout << msg << endl;
    this_thread::sleep_for(chrono::milliseconds(50));
}

void transferAtoB(int amount) {
    cout << "Thread A: locking accounts for write" << endl;
    unique_lock<shared_mutex> lock(accountDataLock);

    this_thread::sleep_for(chrono::milliseconds(100));

    account1 -= amount;
    account2 += amount;

    logTransaction("Thread A: transferred money");
}

void transferBtoA(int amount) {
    cout << "Thread B: locking accounts for write" << endl;
    unique_lock<shared_mutex> lock(accountDataLock);

    this_thread::sleep_for(chrono::milliseconds(100));

    account2 -= amount;
    account1 += amount;

    logTransaction("Thread B: transferred money");
}

void auditAccounts() {
    cout << "Audit: locking accounts for read" << endl;
    shared_lock<shared_mutex> lock(accountDataLock);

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