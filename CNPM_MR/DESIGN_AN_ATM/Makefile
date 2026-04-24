CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = atm
SRC = src/main.cpp src/ATM.cpp src/Account.cpp src/Bank.cpp src/Card.cpp src/Customer.cpp src/Device.cpp src/Transaction.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
