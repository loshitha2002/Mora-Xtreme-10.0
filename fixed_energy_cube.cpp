#include <iostream>
#include <vector>
#include <array>

using namespace std;

// A Rubik's cube has 6 faces, each with 4 cells (for a 2x2x2 cube)
// Each face needs all cells to have the same value
class EnergyCube {
private:
    // The values of the 24 cells, 0-indexed
    vector<int> cells;
    
    // Define the faces of the cube (0-indexed)
    // Each face is defined by 4 indices into the cells array
    const array<array<int, 4>, 6> faces = {{
        {0, 1, 2, 3},       // Top face (1,2,3,4 in problem)
        {4, 5, 6, 7},       // Front face (5,6,7,8)
        {16, 17, 18, 19},   // Right face (17,18,19,20)
        {12, 13, 14, 15},   // Left face (13,14,15,16)
        {20, 21, 22, 23},   // Back face (21,22,23,24)
        {8, 9, 10, 11}      // Bottom face (9,10,11,12)
    }};
    
    // The rotation patterns: how the cells move during a 90-degree clockwise rotation
    // For each face, define how to rotate it and its adjacent cells
    
    // Check if all cells on a face have the same value
    bool isFaceAligned(int faceIndex) const {
        int firstVal = cells[faces[faceIndex][0]];
        for (int i = 1; i < 4; i++) {
            if (cells[faces[faceIndex][i]] != firstVal) {
                return false;
            }
        }
        return true;
    }

public:
    // Constructor
    EnergyCube(const vector<int>& initialValues) : cells(initialValues) {}
    
    // Check if all faces of the cube are aligned
    bool isAligned() const {
        for (int i = 0; i < 6; i++) {
            if (!isFaceAligned(i)) {
                return false;
            }
        }
        return true;
    }
    
    // Rotate the top face clockwise
    EnergyCube rotateTop() const {
        EnergyCube rotated(*this);
        // Rotate the face itself
        rotated.cells[0] = cells[2]; // 1 <- 3
        rotated.cells[1] = cells[0]; // 2 <- 1
        rotated.cells[2] = cells[3]; // 3 <- 4
        rotated.cells[3] = cells[1]; // 4 <- 2
        
        // Rotate the adjacent cells: front -> right -> back -> left -> front
        rotated.cells[4] = cells[12]; // 5 <- 13
        rotated.cells[5] = cells[13]; // 6 <- 14
        
        rotated.cells[16] = cells[4]; // 17 <- 5
        rotated.cells[17] = cells[5]; // 18 <- 6
        
        rotated.cells[20] = cells[16]; // 21 <- 17
        rotated.cells[21] = cells[17]; // 22 <- 18
        
        rotated.cells[12] = cells[20]; // 13 <- 21
        rotated.cells[13] = cells[21]; // 14 <- 22
        
        return rotated;
    }
    
    // Rotate the front face clockwise
    EnergyCube rotateFront() const {
        EnergyCube rotated(*this);
        // Rotate the face itself
        rotated.cells[4] = cells[6]; // 5 <- 7
        rotated.cells[5] = cells[4]; // 6 <- 5
        rotated.cells[6] = cells[7]; // 7 <- 8
        rotated.cells[7] = cells[5]; // 8 <- 6
        
        // Rotate the adjacent cells: top -> right -> bottom -> left -> top
        rotated.cells[2] = cells[15]; // 3 <- 16
        rotated.cells[3] = cells[14]; // 4 <- 15
        
        rotated.cells[16] = cells[11]; // 17 <- 12
        rotated.cells[18] = cells[10]; // 19 <- 11
        
        rotated.cells[8] = cells[19]; // 9 <- 20
        rotated.cells[9] = cells[16]; // 10 <- 17
        
        rotated.cells[14] = cells[8]; // 15 <- 9
        rotated.cells[15] = cells[9]; // 16 <- 10
        
        return rotated;
    }
    
    // Rotate the right face clockwise
    EnergyCube rotateRight() const {
        EnergyCube rotated(*this);
        // Rotate the face itself
        rotated.cells[16] = cells[18]; // 17 <- 19
        rotated.cells[17] = cells[16]; // 18 <- 17
        rotated.cells[18] = cells[19]; // 19 <- 20
        rotated.cells[19] = cells[17]; // 20 <- 18
        
        // Rotate the adjacent cells
        rotated.cells[1] = cells[7]; // 2 <- 8
        rotated.cells[3] = cells[5]; // 4 <- 6
        
        rotated.cells[5] = cells[9]; // 6 <- 10
        rotated.cells[7] = cells[11]; // 8 <- 12
        
        rotated.cells[9] = cells[21]; // 10 <- 22
        rotated.cells[11] = cells[23]; // 12 <- 24
        
        rotated.cells[21] = cells[3]; // 22 <- 4
        rotated.cells[23] = cells[1]; // 24 <- 2
        
        return rotated;
    }
    
    // Rotate the left face clockwise
    EnergyCube rotateLeft() const {
        EnergyCube rotated(*this);
        // Rotate the face itself
        rotated.cells[12] = cells[14]; // 13 <- 15
        rotated.cells[13] = cells[12]; // 14 <- 13
        rotated.cells[14] = cells[15]; // 15 <- 16
        rotated.cells[15] = cells[13]; // 16 <- 14
        
        // Rotate the adjacent cells
        rotated.cells[0] = cells[22]; // 1 <- 23
        rotated.cells[2] = cells[20]; // 3 <- 21
        
        rotated.cells[4] = cells[0]; // 5 <- 1
        rotated.cells[6] = cells[2]; // 7 <- 3
        
        rotated.cells[8] = cells[6]; // 9 <- 7
        rotated.cells[10] = cells[4]; // 11 <- 5
        
        rotated.cells[20] = cells[10]; // 21 <- 11
        rotated.cells[22] = cells[8]; // 23 <- 9
        
        return rotated;
    }
    
    // Rotate the back face clockwise
    EnergyCube rotateBack() const {
        EnergyCube rotated(*this);
        // Rotate the face itself
        rotated.cells[20] = cells[22]; // 21 <- 23
        rotated.cells[21] = cells[20]; // 22 <- 21
        rotated.cells[22] = cells[23]; // 23 <- 24
        rotated.cells[23] = cells[21]; // 24 <- 22
        
        // Rotate the adjacent cells
        rotated.cells[0] = cells[13]; // 1 <- 14
        rotated.cells[1] = cells[12]; // 2 <- 13
        
        rotated.cells[17] = cells[1]; // 18 <- 2
        rotated.cells[19] = cells[0]; // 20 <- 1
        
        rotated.cells[10] = cells[17]; // 11 <- 18
        rotated.cells[11] = cells[19]; // 12 <- 20
        
        rotated.cells[12] = cells[11]; // 13 <- 12
        rotated.cells[13] = cells[10]; // 14 <- 11
        
        return rotated;
    }
    
    // Rotate the bottom face clockwise
    EnergyCube rotateBottom() const {
        EnergyCube rotated(*this);
        // Rotate the face itself
        rotated.cells[8] = cells[10]; // 9 <- 11
        rotated.cells[9] = cells[8]; // 10 <- 9
        rotated.cells[10] = cells[11]; // 11 <- 12
        rotated.cells[11] = cells[9]; // 12 <- 10
        
        // Rotate the adjacent cells: front -> left -> back -> right -> front
        rotated.cells[6] = cells[18]; // 7 <- 19
        rotated.cells[7] = cells[19]; // 8 <- 20
        
        rotated.cells[14] = cells[6]; // 15 <- 7
        rotated.cells[15] = cells[7]; // 16 <- 8
        
        rotated.cells[22] = cells[14]; // 23 <- 15
        rotated.cells[23] = cells[15]; // 24 <- 16
        
        rotated.cells[18] = cells[22]; // 19 <- 23
        rotated.cells[19] = cells[23]; // 20 <- 24
        
        return rotated;
    }
    
    // Check if the cube can be aligned with one rotation
    bool canBeAligned() const {
        // Already aligned?
        if (isAligned()) {
            return true;
        }
        
        // Try each rotation
        if (rotateTop().isAligned()) return true;
        if (rotateFront().isAligned()) return true;
        if (rotateRight().isAligned()) return true;
        if (rotateLeft().isAligned()) return true;
        if (rotateBack().isAligned()) return true;
        if (rotateBottom().isAligned()) return true;
        
        // No rotation worked
        return false;
    }
    
    // Print the cube for debugging
    void print() const {
        // Print each face
        for (int i = 0; i < 6; i++) {
            cout << "Face " << i << ": ";
            for (int j = 0; j < 4; j++) {
                cout << cells[faces[i][j]] << " ";
            }
            cout << "- Aligned: " << (isFaceAligned(i) ? "Yes" : "No") << endl;
        }
    }
};

int main() {
    int t;
    cin >> t;
    
    while (t--) {
        // Read the 24 integers for the cube
        vector<int> cubeValues(24);
        for (int i = 0; i < 24; i++) {
            cin >> cubeValues[i];
        }
        
        EnergyCube cube(cubeValues);
        if (cube.canBeAligned()) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    
    return 0;
}