#include <iostream>
#include <chrono>
#include <string>
#include <fstream>

using namespace std;
using namespace std::chrono;

void run_test(const string& exec_name, int n, int m) {
    string command = "echo " + to_string(n) + " " + to_string(m) + " | " + exec_name;
    
    auto start = high_resolution_clock::now();
    system(command.c_str());
    auto end = high_resolution_clock::now();
    
    auto duration = duration_cast<microseconds>(end - start);
    cout << "Execution time: " << duration.count() / 1000.0 << " ms" << endl;
}

int main() {
    cout << "Performance comparison for n=1000, m=1000:" << endl << endl;
    
    cout << "Fast C++ implementation:" << endl;
    run_test("starship_fast.exe", 1000, 1000);
    cout << endl;
    
    cout << "Ultrafast C++ implementation:" << endl;
    run_test("starship_ultrafast.exe", 1000, 1000);
    cout << endl;
    
    cout << "Pure C implementation:" << endl;
    run_test("starship_c_pure.exe", 1000, 1000);
    cout << endl;
    
    return 0;
}