#ifndef BANK_H
#define BANK_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Bank {
public:
    void createAccount();
    void deposit();
    void withdraw();
    void checkBalance();
};

#endif
