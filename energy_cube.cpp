#include <iostream>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

/*
The cube numbering from the problem:
    1  2
    3  4
13 14  5  6 17 18 21 22
15 16  7  8 19 20 23 24
    9 10
   11 12
*/

// Function to check if a face is aligned (all cells have same frequency)
bool isFaceAligned(const vector<int>& cube, const vector<int>& faceIndices) {
    // Get the values for all cells on this face
    int val1 = cube[faceIndices[0] - 1]; // Convert to 0-indexed
    int val2 = cube[faceIndices[1] - 1];
    int val3 = cube[faceIndices[2] - 1];
    int val4 = cube[faceIndices[3] - 1];
    
    // All cells must have the same value
    return (val1 == val2 && val2 == val3 && val3 == val4);
}

// Function to check if all faces are aligned
bool isAllAligned(const vector<int>& cube) {
    // Define the 6 faces with their cell indices (1-indexed as per problem)
    vector<vector<int>> faces = {
        {1, 2, 3, 4},     // Top face
        {5, 6, 7, 8},     // Front face
        {17, 18, 19, 20}, // Right face
        {13, 14, 15, 16}, // Left face
        {21, 22, 23, 24}, // Back face
        {9, 10, 11, 12}   // Bottom face
    };
    
    for (const auto& face : faces) {
        if (!isFaceAligned(cube, face)) {
            return false;
        }
    }
    return true;
}

// Helper function for debugging - prints cube state
void printCube(const vector<int>& cube) {
    cout << "Cube state:" << endl;
    cout << "Top face: " << cube[0] << " " << cube[1] << " " << cube[2] << " " << cube[3] << endl;
    cout << "Front face: " << cube[4] << " " << cube[5] << " " << cube[6] << " " << cube[7] << endl;
    cout << "Right face: " << cube[16] << " " << cube[17] << " " << cube[18] << " " << cube[19] << endl;
    cout << "Back face: " << cube[12] << " " << cube[13] << " " << cube[14] << " " << cube[15] << endl;
    cout << "Left face: " << cube[20] << " " << cube[21] << " " << cube[22] << " " << cube[23] << endl;
    cout << "Bottom face: " << cube[8] << " " << cube[9] << " " << cube[10] << " " << cube[11] << endl;
}

// Function to rotate the top face (1, 2, 3, 4) clockwise
vector<int> rotateTopFace(vector<int> cube) {
    // Rotate the face itself - convert indices to 0-based
    int temp = cube[0]; // Save 1
    cube[0] = cube[2];  // 1 <- 3
    cube[2] = cube[3];  // 3 <- 4
    cube[3] = cube[1];  // 4 <- 2
    cube[1] = temp;     // 2 <- 1(saved)
    
    // Rotate the adjacent cells
    // When rotating top face, the top row of front, right, back, left faces rotate
    int temp5 = cube[4], temp6 = cube[5]; // Save front row (5, 6)
    cube[4] = cube[20];  // 5 <- 21
    cube[5] = cube[21];  // 6 <- 22
    
    cube[20] = cube[12]; // 21 <- 13
    cube[21] = cube[13]; // 22 <- 14
    
    cube[12] = cube[16]; // 13 <- 17
    cube[13] = cube[17]; // 14 <- 18
    
    cube[16] = temp5;   // 17 <- 5(saved)
    cube[17] = temp6;   // 18 <- 6(saved)
    
    return cube;
}

// Function to rotate the front face (5, 6, 7, 8) clockwise
vector<int> rotateFrontFace(vector<int> cube) {
    // Rotate the face itself
    int temp = cube[4]; // Save 5
    cube[4] = cube[6];  // 5 <- 7
    cube[6] = cube[7];  // 7 <- 8
    cube[7] = cube[5];  // 8 <- 6
    cube[5] = temp;     // 6 <- 5(saved)
    
    // Rotate the adjacent cells
    // Bottom of top face, top of bottom face, and parts of left and right
    int temp3 = cube[2], temp4 = cube[3]; // Save bottom row of top (3, 4)
    
    cube[2] = cube[14]; // 3 <- 15
    cube[3] = cube[15]; // 4 <- 16
    
    cube[14] = cube[10]; // 15 <- 11
    cube[15] = cube[11]; // 16 <- 12
    
    cube[10] = cube[18]; // 11 <- 19
    cube[11] = cube[19]; // 12 <- 20
    
    cube[18] = temp3;   // 19 <- 3(saved)
    cube[19] = temp4;   // 20 <- 4(saved)
    
    return cube;
}

// Function to rotate the right face (17, 18, 19, 20) clockwise
vector<int> rotateRightFace(vector<int> cube) {
    // Rotate the face itself
    int temp = cube[16]; // Save 17
    cube[16] = cube[18]; // 17 <- 19
    cube[18] = cube[19]; // 19 <- 20
    cube[19] = cube[17]; // 20 <- 18
    cube[17] = temp;     // 18 <- 17(saved)
    
    // Rotate the adjacent cells
    int temp2 = cube[1], temp4 = cube[3]; // Save right column of top (2, 4)
    
    cube[1] = cube[5];  // 2 <- 6
    cube[3] = cube[7];  // 4 <- 8
    
    cube[5] = cube[9];  // 6 <- 10
    cube[7] = cube[11]; // 8 <- 12
    
    cube[9] = cube[23]; // 10 <- 24
    cube[11] = cube[21]; // 12 <- 22
    
    cube[23] = temp2;   // 24 <- 2(saved)
    cube[21] = temp4;   // 22 <- 4(saved)
    
    return cube;
}

// Function to rotate the back face (21, 22, 23, 24) clockwise
vector<int> rotateBackFace(vector<int> cube) {
    // Rotate the face itself
    int temp = cube[20]; // Save 21
    cube[20] = cube[22]; // 21 <- 23
    cube[22] = cube[23]; // 23 <- 24
    cube[23] = cube[21]; // 24 <- 22
    cube[21] = temp;     // 22 <- 21(saved)
    
    // Rotate the adjacent cells
    int temp1 = cube[0], temp2 = cube[1]; // Save top row of top (1, 2)
    
    cube[0] = cube[16]; // 1 <- 17
    cube[1] = cube[18]; // 2 <- 19
    
    cube[16] = cube[8]; // 17 <- 9
    cube[18] = cube[9]; // 19 <- 10
    
    cube[8] = cube[13]; // 9 <- 14
    cube[9] = cube[12]; // 10 <- 13
    
    cube[13] = temp1;   // 14 <- 1(saved)
    cube[12] = temp2;   // 13 <- 2(saved)
    
    return cube;
}

// Function to rotate the left face (13, 14, 15, 16) clockwise
vector<int> rotateLeftFace(vector<int> cube) {
    // Rotate the face itself
    int temp = cube[12]; // Save 13
    cube[12] = cube[14]; // 13 <- 15
    cube[14] = cube[15]; // 15 <- 16
    cube[15] = cube[13]; // 16 <- 14
    cube[13] = temp;     // 14 <- 13(saved)
    
    // Rotate the adjacent cells
    int temp1 = cube[0], temp3 = cube[2]; // Save left column of top (1, 3)
    
    cube[0] = cube[8];  // 1 <- 9
    cube[2] = cube[10]; // 3 <- 11
    
    cube[8] = cube[4];  // 9 <- 5
    cube[10] = cube[6]; // 11 <- 7
    
    cube[4] = cube[22]; // 5 <- 23
    cube[6] = cube[20]; // 7 <- 21
    
    cube[22] = temp1;   // 23 <- 1(saved)
    cube[20] = temp3;   // 21 <- 3(saved)
    
    return cube;
}

// Function to rotate the bottom face (9, 10, 11, 12) clockwise
vector<int> rotateBottomFace(vector<int> cube) {
    // Rotate the face itself
    int temp = cube[8]; // Save 9
    cube[8] = cube[10]; // 9 <- 11
    cube[10] = cube[11]; // 11 <- 12
    cube[11] = cube[9];  // 12 <- 10
    cube[9] = temp;      // 10 <- 9(saved)
    
    // Rotate the adjacent cells
    int temp7 = cube[6], temp8 = cube[7]; // Save bottom row of front (7, 8)
    
    cube[6] = cube[19]; // 7 <- 20
    cube[7] = cube[18]; // 8 <- 19
    
    cube[19] = cube[15]; // 20 <- 16
    cube[18] = cube[14]; // 19 <- 15
    
    cube[15] = cube[23]; // 16 <- 24
    cube[14] = cube[22]; // 15 <- 23
    
    cube[23] = temp7;   // 24 <- 7(saved)
    cube[22] = temp8;   // 23 <- 8(saved)
    
    return cube;
}

// Check if the cube can be aligned with a single 90-degree rotation
bool canAlignCube(vector<int>& cube) {
    // First check if it's already aligned
    if (isAllAligned(cube)) {
        return true;
    }
    
    // Try rotating each face
    // Make a copy for each rotation to avoid modifying the original
    vector<int> rotatedCube;
    
    // Try top face
    rotatedCube = rotateTopFace(cube);
    if (isAllAligned(rotatedCube)) return true;
    
    // Try front face
    rotatedCube = rotateFrontFace(cube);
    if (isAllAligned(rotatedCube)) return true;
    
    // Try right face
    rotatedCube = rotateRightFace(cube);
    if (isAllAligned(rotatedCube)) return true;
    
    // Try back face
    rotatedCube = rotateBackFace(cube);
    if (isAllAligned(rotatedCube)) return true;
    
    // Try left face
    rotatedCube = rotateLeftFace(cube);
    if (isAllAligned(rotatedCube)) return true;
    
    // Try bottom face
    rotatedCube = rotateBottomFace(cube);
    if (isAllAligned(rotatedCube)) return true;
    
    // If no rotation worked
    return false;
}

int main() {
    int t;
    cin >> t;
    
    while (t--) {
        vector<int> cube(24);
        for (int i = 0; i < 24; i++) {
            cin >> cube[i];
            // No need to convert to 0-indexed as we're already handling 1-indexed in isFaceAligned
        }
        
        if (canAlignCube(cube)) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    
    return 0;
}