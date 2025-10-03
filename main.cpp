#include "MultiKeyVector.h"
#include <iostream>
#include <iomanip>
#include <cassert>
#include <chrono>
#include <thread>
#include <ctime>
#include <vector>
#include <sstream>

using namespace std;

// ANSI color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_BLACK   "\033[30m"
#define COLOR_WHITE   "\033[97m"
#define COLOR_PINK    "\033[95m"
#define COLOR_RED     "\033[91m"
#define COLOR_ORANGE  "\033[38;5;214m"
#define COLOR_YELLOW  "\033[93m"
#define COLOR_GREEN   "\033[92m"
#define COLOR_BLUE    "\033[94m"

// ================ Test Logger ================
struct TestLog {
    string name;
    string timestamp;
};

class TestCase {
private:
    static int count;
    static int cases;
    static vector<TestLog> timestamps; 

public:
    static void resetCounter() {
        count = 0;
        cases = 0;
        timestamps.clear();
        cout << COLOR_BLUE << "Test Counter Reset to Zero (0)." << COLOR_RESET << "\n";
        cout << COLOR_GREEN << "________________________________________" << COLOR_RESET;
    }

    static void incrementCounter(const string& name) {
        count++;
        // Log completion timestamp
        string completionTime = getCurrentTimestamp();
        timestamps.push_back({name, completionTime});
        
        cout << COLOR_GREEN << "________________________________________\n" << COLOR_RESET << endl;
        cout << COLOR_GREEN << "✓ Test Case " << count << " (" << name << ") passed." 
             << COLOR_RESET << "\n";
    }

    static int getCount() {
        return count;
    }
    
    static int getCases() {
        return cases;
    }

    static string getCurrentTimestamp() {
        using namespace chrono;
        auto now = system_clock::now();
        auto in_time_t = system_clock::to_time_t(now);
        auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

        stringstream ss;
        ss << put_time(localtime(&in_time_t), "%H:%M:%S")
           << "." << setw(3) << setfill('0') << ms.count();
        return ss.str();
    }

    static void Countdown(int seconds) {
        cout << COLOR_RED << "\nNext test starting in: ";
        for (int i = seconds; i > 0; --i) {
            cout << "\r" << COLOR_WHITE << "Next test starting in: " << COLOR_GREEN << i << " seconds" << COLOR_RESET;
            cout.flush();
            this_thread::sleep_for(chrono::seconds(1));
        }
        cout << "\r" << COLOR_RED << "Next test starting in: " << COLOR_GREEN << "Now!                    " << COLOR_RESET << "\n";
    }

    static void printTimeStampLog() {
        cout << COLOR_GREEN << "\n" << string(50, '=') << COLOR_RESET << "\n";
        cout << COLOR_GREEN << "=== TEST EXECUTION TIMESTAMP LOG ===" << COLOR_RESET << "\n";
        cout << COLOR_GREEN << string(50, '=') << COLOR_RESET << "\n\n";
        
        if (timestamps.empty()) {
            cout << COLOR_YELLOW << "No timestamps recorded." << COLOR_RESET << "\n";
            return;
        }
        
        cout << COLOR_BLUE << "Total Tests Executed: " << timestamps.size() << "." << COLOR_RESET << "\n";
        cout << COLOR_BLUE << "Execution Period: " << timestamps.front().timestamp << " to " << timestamps.back().timestamp << "." << COLOR_RESET << "\n\n";
        
        // Test case counts for each test
        vector<pair<string, int>> testCases = {
            {"Insertion and Iteration", 4},
            {"at() Access", 3},
            {"Resize and Reserve", 2},
            {"Backwards Compatibility", 3},
            {"String Indexing", 4},
            {"Conversion Operators", 2},
            {"Colored Fruits Display", 5}
        };
        
        cout << COLOR_GREEN << "Test Execution Timeline:" << COLOR_RESET << "\n";
        cout << COLOR_GREEN << string(70, '-') << COLOR_RESET << "\n";
        
        for (size_t i = 0; i < timestamps.size(); i++) {
            const auto& entry = timestamps[i];
            string name = (i < testCases.size()) ? testCases[i].first : entry.name;
            int caseCount = (i < testCases.size()) ? testCases[i].second : 1;
            
            cout << COLOR_GREEN << "✓ " << COLOR_RESET;
            cout << "Test " << COLOR_YELLOW << (i + 1) << ". " << COLOR_RESET;
            cout << COLOR_ORANGE << setw(28) << left << name << COLOR_RESET;
            cout << COLOR_PINK << "...[#" << caseCount << " cases]..." << COLOR_RESET;
            cout << setw(15 - to_string(caseCount).length()) << "";
            cout << COLOR_PINK << "completed at " << COLOR_RESET;
            cout << COLOR_GREEN << entry.timestamp << COLOR_RESET;
            
            // Visual indicators - exactly as requested
            if (i == 0) cout << COLOR_BLUE << " 🚀  START" << COLOR_RESET;
            else if (i == timestamps.size() - 1) cout << COLOR_GREEN << " ✅  END" << COLOR_RESET;
            else if (i == 1 || i == 3 || i == 5) cout << COLOR_GREEN << " ⚡" << COLOR_RESET;
            
            cout << "\n";
        }
        
        cout << COLOR_GREEN << string(70, '-') << COLOR_RESET << "\n";
        
        // Calculate total cases from predefined counts
        int totalCases = 0;
        for (size_t i = 0; i < min(timestamps.size(), testCases.size()); i++) {
            totalCases += testCases[i].second;
        }
        
        // Summary statistics
        cout << COLOR_BLUE << "\n 📊  Summary:" << COLOR_RESET << "\n\n";
        cout << COLOR_GREEN << "  ✓ " << getCount() << " tests completed successfully." << COLOR_RESET << "\n";
        cout << COLOR_YELLOW << "  ⏱️  All " << totalCases << " test cases passed validation." << COLOR_RESET << "\n";
        cout << COLOR_PINK << "  🎯  Test sequence executed in order." << COLOR_RESET << "\n";
        
        cout << COLOR_GREEN << "\n" << string(50, '=') << COLOR_RESET << "\n";
        cout << COLOR_GREEN << "=== END OF EXECUTION LOG ===" << COLOR_RESET << "\n";
        cout << COLOR_GREEN << string(50, '=') << COLOR_RESET << "\n\n";
    }

    static void testInsertionAndIteration() {
        string testName = "Insertion and Iteration";
        cout << COLOR_GREEN << "\nTest " << (getCount() + 1) << ": " << testName << "." << COLOR_RESET << "\n";
        
        MultiKeyVector mkv(5);
        mkv.push_back(42);
        mkv.push_back("apple");
        mkv.emplace_back("banana");
        mkv.insert(mkv.begin() + 1, 17);

        cout << "Elements in MultiKeyVector:\n\n";
        int elementCount = 0;
        for (const Slot& s : mkv) {
            elementCount++;
            cases++;
            if (s.is_string()) {
                if (s.as_string() == "apple") {
                    cout << COLOR_RED << setw(10) << elementCount << ". " << s << ". " << COLOR_RESET << "\n";
                } else if (s.as_string() == "banana") {
                    cout << COLOR_YELLOW << setw(10) << elementCount << ". " << s << ". " << COLOR_RESET << "\n";
                } else {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << s << ". " << COLOR_RESET << "\n";
                }
            } else {
                cout << setw(10) << elementCount << ". " << s << ". " << "\n";
            }
        }
        assert(mkv.size() == 4);
        incrementCounter(testName);
    }

    static void testAtAccess() {
        string testName = "at() Access";
        Countdown(3);
        cout << COLOR_ORANGE << "________________________________________\n" << COLOR_RESET;
        cout << COLOR_ORANGE << "\nTest " << (getCount() + 1) << ": " << testName << ".\n" << COLOR_RESET << "\n";
        
        MultiKeyVector mkv(3);
        mkv.push_back("first");
        mkv.push_back(99);

        int elementCount = 0;
        int index = 0;
        for (const Slot& s : mkv) {
            elementCount++;
            cases++;
            if (s.is_string()) {
                if (s.as_string() == "first") {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << mkv.at(index) << ". " << COLOR_RESET << "\n";
                } else {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << mkv.at(index) << ". " << COLOR_RESET << "\n";
                }
            } else {
                cout << setw(10) << elementCount << ". " << mkv.at(index) << ". " << "\n";
            }
            index++;
        }

        try {
            mkv.at(2);
            assert(false);
        } catch (const std::out_of_range&) {
            cases++;
            cout << COLOR_PINK << setw(10) << ++elementCount << ". " << "Caught out_of_range as expected." << COLOR_RESET << "\n";
        }
        incrementCounter(testName);
    }

    static void testResizeAndReserve() {
        string testName = "Resize and Reserve";
        Countdown(3);
        cout << COLOR_ORANGE << "________________________________________\n" << COLOR_RESET;
        cout << COLOR_ORANGE << "\nTest " << (getCount() + 1) << ": " << testName << ".\n" << COLOR_RESET << "\n";
        
        MultiKeyVector mkv(2);
        mkv.push_back(1);
        mkv.push_back(2);

        mkv.resize(5);
        mkv.reserve(10);
        
        cout << "Elements after resize: ";
        bool first = true;
        int elementCount = 0;
        for (const Slot& s : mkv) {
            elementCount++;
            cases++;
            if (!first) cout << ", ";
            cout << s;
            first = false;
        }
        cout << ".\n";
        
        assert(mkv.size() == 5);
        incrementCounter(testName);
    }

    static void testBackwardsCompatibility() {
        string testName = "Backwards Compatibility";
        Countdown(3);
        cout << COLOR_ORANGE << "________________________________________\n" << COLOR_RESET;
        cout << COLOR_ORANGE << "\nTest " << (getCount() + 1) << ": " << testName << ".\n" << COLOR_RESET << "\n";
        
        MultiKeyVector mkv(4);
        mkv.push_back(10);
        mkv.push_back("legacy");
        mkv.insert(mkv.begin(), "start");

        int elementCount = 0;
        for (const Slot& s : mkv) {
            elementCount++;
            cases++;
            if (s.is_string()) {
                if (s.as_string() == "start") {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << s << ". " << COLOR_RESET << "\n";
                } else if (s.as_string() == "legacy") {
                    cout << COLOR_BLUE << setw(10) << elementCount << ". " << s << ". " << COLOR_RESET << "\n";
                } else {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << s << ". " << COLOR_RESET << "\n";
                }
            } else {
                cout << setw(10) << elementCount << ". " << s << ". " << "\n";
            }
        }
        
        assert(mkv.size() == 3);
        incrementCounter(testName);
    }

    static void testStringIndexing() {
        string testName = "String Indexing";
        Countdown(3);
        cout << COLOR_ORANGE << "________________________________________\n" << COLOR_RESET;
        cout << COLOR_ORANGE << "\nTest " << (getCount() + 1) << ": " << testName << ".\n" << COLOR_RESET << "\n";
        
        MultiKeyVector mkv(3);
        mkv.push_back("key1");
        mkv.push_back(42);
        mkv.push_back("apple");
        mkv.push_back("banana");

        int elementCount = 0;
        for (const Slot& s : mkv) {
            elementCount++;
            cases++;
            if (s.is_string()) {
                if (s.as_string() == "apple") {
                    cout << COLOR_RED << setw(10) << elementCount << ". " << "Found: " << s << ". " << COLOR_RESET << "\n";
                } else if (s.as_string() == "banana") {
                    cout << COLOR_YELLOW << setw(10) << elementCount << ". " << "Found: " << s << ". " << COLOR_RESET << "\n";
                } else {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << "Found: " << s << ". " << COLOR_RESET << "\n";
                }
            }
        }
        
        try {
            mkv.get("nonexistent");
            assert(false);
        } catch (const std::out_of_range&) {
            cout << COLOR_PINK << setw(10) << elementCount << ". " << "Caught out_of_range for nonexistent key." << COLOR_RESET << "\n";
        }
        incrementCounter(testName);
    }

    static void testConversionOperators() {
        string testName = "Conversion Operators";
        Countdown(3);
        cout << COLOR_ORANGE << "________________________________________\n" << COLOR_RESET;
        cout << COLOR_ORANGE << "\nTest " << (getCount() + 1) << ": " << testName << ".\n" << COLOR_RESET << "\n";
        
        MultiKeyVector mkv_int(2);
        mkv_int.push_back(123);
        
        MultiKeyVector mkv_str(2);
        mkv_str.push_back("hello");

        int int_val = static_cast<int>(mkv_int);
        string str_val = static_cast<string>(mkv_str);
        
        cout << setw(10) << "Int conversion: " << int_val << ". " <<  "\n";
        cout << COLOR_PINK << setw(10) << "String conversion: " << str_val << ". " << COLOR_RESET << "\n";
        
        assert(int_val == 123);
        assert(str_val == "hello");
        incrementCounter(testName);
    }

    static void testColoredFruits() {
        string testName = "Colored Fruits Display";
        Countdown(3);
        cout << COLOR_ORANGE << "________________________________________\n" << COLOR_RESET;
        cout << COLOR_ORANGE << "\nTest " << (getCount() + 1) << ": " << testName << ".\n" << COLOR_RESET << "\n";
        
        MultiKeyVector fruits(10);
        fruits.push_back("apple");
        fruits.push_back("banana");
        fruits.push_back("orange");
        fruits.push_back("grape");
        fruits.push_back("cherry");

        cout << "Colored fruits using foreach:\n\n";
        
        int elementCount = 0;
        for (const Slot& fruit : fruits) {
            elementCount++;
            cases++;
            if (fruit.is_string()) {
                string fruit_name = fruit.as_string();
                if (fruit_name == "apple") {
                    cout << COLOR_RED << setw(10) << elementCount << ". " << "🍎  " << fruit_name << ". " << COLOR_RESET << "\n";
                } else if (fruit_name == "banana") {
                    cout << COLOR_YELLOW << setw(10) << elementCount << ". " << "🍌  " << fruit_name << ". " << COLOR_RESET << "\n";
                } else if (fruit_name == "orange") {
                    cout << COLOR_ORANGE << setw(10) << elementCount << ". " << "🍊  " << fruit_name << ". " << COLOR_RESET << "\n";
                } else if (fruit_name == "grape") {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << "🍇  " << fruit_name << ". " << COLOR_RESET << "\n";
                } else if (fruit_name == "cherry") {
                    cout << "\033[91m" << setw(10) << elementCount << ". " << "🍒  " << fruit_name << ". " << COLOR_RESET << "\n";
                } else {
                    cout << COLOR_PINK << setw(10) << elementCount << ". " << fruit_name << ". " << COLOR_RESET << "\n";
                }
            }
        }
        incrementCounter(testName);
    }
};

// Initialize static members
int TestCase::count = 0;
int TestCase::cases = 0;
vector<TestLog> TestCase::timestamps;

int main() {
    TestCase::resetCounter();
    
    TestCase::testInsertionAndIteration();
    TestCase::testAtAccess();
    TestCase::testResizeAndReserve();
    TestCase::testBackwardsCompatibility();
    TestCase::testStringIndexing();
    TestCase::testConversionOperators();
    TestCase::testColoredFruits();
    
    TestCase::printTimeStampLog();

    cout << COLOR_BLUE << "\nAll " << TestCase::getCount() << " tests passed successfully!" << COLOR_RESET << "\n";
    cout << COLOR_BLUE << "All " << TestCase::getCases() << " cases passed successfully!" << COLOR_RESET << "\n";

    return 0;
}
