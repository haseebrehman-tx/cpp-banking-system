//AccountSystem.h

#ifndef ACCOUNTSYSTEM_H
#define ACCOUNTSYSTEM_H

#include <string>
#include "Accounts.h"

class AccountSystem
{
private:

	// create container to hold checking and savings accounts
    	Accounts accts;

    	/*print prompt and read an int; returns false (aftr printing
    	error and clearing the bad input) if the user does not enter one*/
    	static bool readInt(const std::string& prompt, int& value);

    	/*print prompt and reads float; returns false (after printing
    	error and clearing the bad input) if the user does not enter one*/
    	static bool readFloat(const std::string& prompt, float& value);

public:
	// declare bank operations
    	void addAccount();
    	void deposit();
    	void withdraw();
    	void transfer();
    	void printAccounts() const;

    	// declare file operations
    	void loadAccounts(const std::string& fileName);
    	void saveAccounts(const std::string& fileName) const;
};

#endif
