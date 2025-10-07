#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// Import the functions from the main solution
bool isFaceAligned(const vector<int>& cube, const vector<int>& faceIndices);
bool isAllAligned(const vector<int>& cube);
vector<int> rotateTopFace(vector<int> cube);
vector<int> rotateFrontFace(vector<int> cube);
vector<int> rotateRightFace(vector<int> cube);
vector<int> rotateBackFace(vector<int> cube);
vector<int> rotateLeftFace(vector<int> cube);
vector<int> rotateBottomFace(vector<int> cube);
bool canAlignCube(vector<int>& cube);
void printCube(const vector<int>& cube);

// Test function for debugging
void testCase(const string& input, const string& expected) {
    vector<int> cube;
    stringstream ss(input);
    int val;
    while (ss >> val) {
        cube.push_back(val);
    }
    
    cout << "Testing case: " << input << endl;
    cout << "Expected result: " << expected << endl;
    
    bool result = canAlignCube(cube);
    cout << "Actual result: " << (result ? "YES" : "NO") << endl;
    
    // If there's a mismatch, let's debug each rotation
    if ((result && expected == "NO") || (!result && expected == "YES")) {
        cout << "MISMATCH DETECTED! Debugging rotations..." << endl;
        
        cout << "Original cube:" << endl;
        printCube(cube);
        
        // Check if already aligned
        bool aligned = isAllAligned(cube);
        cout << "Is cube already aligned? " << (aligned ? "YES" : "NO") << endl;
        
        if (!aligned) {
            // Try each rotation and check alignment
            vector<int> rotated;
            
            rotated = rotateTopFace(cube);
            cout << "After top face rotation:" << endl;
            printCube(rotated);
            cout << "Aligned? " << (isAllAligned(rotated) ? "YES" : "NO") << endl;
            
            rotated = rotateFrontFace(cube);
            cout << "After front face rotation:" << endl;
            printCube(rotated);
            cout << "Aligned? " << (isAllAligned(rotated) ? "YES" : "NO") << endl;
            
            rotated = rotateRightFace(cube);
            cout << "After right face rotation:" << endl;
            printCube(rotated);
            cout << "Aligned? " << (isAllAligned(rotated) ? "YES" : "NO") << endl;
            
            rotated = rotateBackFace(cube);
            cout << "After back face rotation:" << endl;
            printCube(rotated);
            cout << "Aligned? " << (isAllAligned(rotated) ? "YES" : "NO") << endl;
            
            rotated = rotateLeftFace(cube);
            cout << "After left face rotation:" << endl;
            printCube(rotated);
            cout << "Aligned? " << (isAllAligned(rotated) ? "YES" : "NO") << endl;
            
            rotated = rotateBottomFace(cube);
            cout << "After bottom face rotation:" << endl;
            printCube(rotated);
            cout << "Aligned? " << (isAllAligned(rotated) ? "YES" : "NO") << endl;
        }
    }
    
    cout << "--------------------------------" << endl;
}

int main() {
    // Test the failing test case
    testCase("5 3 5 3 2 5 2 5 6 2 6 2 4 4 4 4 1 1 1 1 6 3 6 3", "YES");
    
    return 0;
}