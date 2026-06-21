CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

MAIN = main
TESTS = tests
TESTS_LR3 = tests_lr3

all: $(MAIN) $(TESTS) $(TESTS_LR3)

$(MAIN): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(MAIN)

$(TESTS): tests.cpp
	$(CXX) $(CXXFLAGS) tests.cpp -o $(TESTS)

$(TESTS_LR3): tests_lr3.cpp
	$(CXX) $(CXXFLAGS) tests_lr3.cpp -o $(TESTS_LR3)

run: $(MAIN)
	./$(MAIN)

run_tests: $(TESTS)
	./$(TESTS)

run_tests_lr3: $(TESTS_LR3)
	./$(TESTS_LR3)

clean:
	rm -f $(MAIN) $(TESTS) $(TESTS_LR3)

rebuild: clean all

.PHONY: all run run_tests run_tests_lr3 clean rebuild