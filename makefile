CXX = g++
CXXFLAGS = -Wall

OBJS = main.o Account.o AccountChecking.o AccountSaving.o Accounts.o AccountSystem.o

TARGET = a.out

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp AccountSystem.h Accounts.h Account.h AccountChecking.h AccountSaving.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Account.o: Account.cpp Account.h
	$(CXX) $(CXXFLAGS) -c Account.cpp

AccountChecking.o: AccountChecking.cpp AccountChecking.h Account.h
	$(CXX) $(CXXFLAGS) -c AccountChecking.cpp

AccountSaving.o: AccountSaving.cpp AccountSaving.h Account.h
	$(CXX) $(CXXFLAGS) -c AccountSaving.cpp

Accounts.o: Accounts.cpp Accounts.h Account.h
	$(CXX) $(CXXFLAGS) -c Accounts.cpp

AccountSystem.o: AccountSystem.cpp AccountSystem.h Accounts.h Account.h AccountChecking.h AccountSaving.h
	$(CXX) $(CXXFLAGS) -c AccountSystem.cpp

clean:
	rm -f $(OBJS) $(TARGET)
