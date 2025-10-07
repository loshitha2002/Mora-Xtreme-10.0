class EnergyCube:
    def __init__(self, cells):
        # Store the 24 cell values
        self.cells = cells
        
        # Define the faces (0-indexed)
        self.faces = [
            [0, 1, 2, 3],       # Top face (1,2,3,4 in problem)
            [4, 5, 6, 7],       # Front face (5,6,7,8)
            [16, 17, 18, 19],   # Right face (17,18,19,20)
            [12, 13, 14, 15],   # Left face (13,14,15,16)
            [20, 21, 22, 23],   # Back face (21,22,23,24)
            [8, 9, 10, 11]      # Bottom face (9,10,11,12)
        ]
    
    def is_face_aligned(self, face_idx):
        """Check if all cells on a face have the same value."""
        face = self.faces[face_idx]
        first_val = self.cells[face[0]]
        return all(self.cells[idx] == first_val for idx in face)
    
    def is_aligned(self):
        """Check if all faces are aligned."""
        return all(self.is_face_aligned(i) for i in range(6))
    
    def rotate_top(self):
        """Rotate the top face clockwise."""
        new_cube = EnergyCube(self.cells.copy())
        
        # Rotate face cells
        new_cube.cells[0] = self.cells[2]  # 1 <- 3
        new_cube.cells[1] = self.cells[0]  # 2 <- 1
        new_cube.cells[2] = self.cells[3]  # 3 <- 4
        new_cube.cells[3] = self.cells[1]  # 4 <- 2
        
        # Rotate adjacent cells: front -> right -> back -> left -> front
        new_cube.cells[4] = self.cells[12]  # 5 <- 13
        new_cube.cells[5] = self.cells[13]  # 6 <- 14
        
        new_cube.cells[16] = self.cells[4]  # 17 <- 5
        new_cube.cells[17] = self.cells[5]  # 18 <- 6
        
        new_cube.cells[20] = self.cells[16]  # 21 <- 17
        new_cube.cells[21] = self.cells[17]  # 22 <- 18
        
        new_cube.cells[12] = self.cells[20]  # 13 <- 21
        new_cube.cells[13] = self.cells[21]  # 14 <- 22
        
        return new_cube
    
    def rotate_front(self):
        """Rotate the front face clockwise."""
        new_cube = EnergyCube(self.cells.copy())
        
        # Rotate face cells
        new_cube.cells[4] = self.cells[6]  # 5 <- 7
        new_cube.cells[5] = self.cells[4]  # 6 <- 5
        new_cube.cells[6] = self.cells[7]  # 7 <- 8
        new_cube.cells[7] = self.cells[5]  # 8 <- 6
        
        # Rotate adjacent cells: top -> right -> bottom -> left -> top
        new_cube.cells[2] = self.cells[15]  # 3 <- 16
        new_cube.cells[3] = self.cells[14]  # 4 <- 15
        
        new_cube.cells[16] = self.cells[11]  # 17 <- 12
        new_cube.cells[18] = self.cells[10]  # 19 <- 11
        
        new_cube.cells[8] = self.cells[19]  # 9 <- 20
        new_cube.cells[9] = self.cells[16]  # 10 <- 17
        
        new_cube.cells[14] = self.cells[8]  # 15 <- 9
        new_cube.cells[15] = self.cells[9]  # 16 <- 10
        
        return new_cube
    
    def rotate_right(self):
        """Rotate the right face clockwise."""
        new_cube = EnergyCube(self.cells.copy())
        
        # Rotate face cells
        new_cube.cells[16] = self.cells[18]  # 17 <- 19
        new_cube.cells[17] = self.cells[16]  # 18 <- 17
        new_cube.cells[18] = self.cells[19]  # 19 <- 20
        new_cube.cells[19] = self.cells[17]  # 20 <- 18
        
        # Rotate adjacent cells
        new_cube.cells[1] = self.cells[7]  # 2 <- 8
        new_cube.cells[3] = self.cells[5]  # 4 <- 6
        
        new_cube.cells[5] = self.cells[9]  # 6 <- 10
        new_cube.cells[7] = self.cells[11]  # 8 <- 12
        
        new_cube.cells[9] = self.cells[21]  # 10 <- 22
        new_cube.cells[11] = self.cells[23]  # 12 <- 24
        
        new_cube.cells[21] = self.cells[3]  # 22 <- 4
        new_cube.cells[23] = self.cells[1]  # 24 <- 2
        
        return new_cube
    
    def rotate_left(self):
        """Rotate the left face clockwise."""
        new_cube = EnergyCube(self.cells.copy())
        
        # Rotate face cells
        new_cube.cells[12] = self.cells[14]  # 13 <- 15
        new_cube.cells[13] = self.cells[12]  # 14 <- 13
        new_cube.cells[14] = self.cells[15]  # 15 <- 16
        new_cube.cells[15] = self.cells[13]  # 16 <- 14
        
        # Rotate adjacent cells
        new_cube.cells[0] = self.cells[22]  # 1 <- 23
        new_cube.cells[2] = self.cells[20]  # 3 <- 21
        
        new_cube.cells[4] = self.cells[0]  # 5 <- 1
        new_cube.cells[6] = self.cells[2]  # 7 <- 3
        
        new_cube.cells[8] = self.cells[6]  # 9 <- 7
        new_cube.cells[10] = self.cells[4]  # 11 <- 5
        
        new_cube.cells[20] = self.cells[10]  # 21 <- 11
        new_cube.cells[22] = self.cells[8]  # 23 <- 9
        
        return new_cube
    
    def rotate_back(self):
        """Rotate the back face clockwise."""
        new_cube = EnergyCube(self.cells.copy())
        
        # Rotate face cells
        new_cube.cells[20] = self.cells[22]  # 21 <- 23
        new_cube.cells[21] = self.cells[20]  # 22 <- 21
        new_cube.cells[22] = self.cells[23]  # 23 <- 24
        new_cube.cells[23] = self.cells[21]  # 24 <- 22
        
        # Rotate adjacent cells
        new_cube.cells[0] = self.cells[13]  # 1 <- 14
        new_cube.cells[1] = self.cells[12]  # 2 <- 13
        
        new_cube.cells[17] = self.cells[1]  # 18 <- 2
        new_cube.cells[19] = self.cells[0]  # 20 <- 1
        
        new_cube.cells[10] = self.cells[17]  # 11 <- 18
        new_cube.cells[11] = self.cells[19]  # 12 <- 20
        
        new_cube.cells[12] = self.cells[11]  # 13 <- 12
        new_cube.cells[13] = self.cells[10]  # 14 <- 11
        
        return new_cube
    
    def rotate_bottom(self):
        """Rotate the bottom face clockwise."""
        new_cube = EnergyCube(self.cells.copy())
        
        # Rotate face cells
        new_cube.cells[8] = self.cells[10]  # 9 <- 11
        new_cube.cells[9] = self.cells[8]   # 10 <- 9
        new_cube.cells[10] = self.cells[11]  # 11 <- 12
        new_cube.cells[11] = self.cells[9]   # 12 <- 10
        
        # Rotate adjacent cells: front -> left -> back -> right -> front
        new_cube.cells[6] = self.cells[18]  # 7 <- 19
        new_cube.cells[7] = self.cells[19]  # 8 <- 20
        
        new_cube.cells[14] = self.cells[6]  # 15 <- 7
        new_cube.cells[15] = self.cells[7]  # 16 <- 8
        
        new_cube.cells[22] = self.cells[14]  # 23 <- 15
        new_cube.cells[23] = self.cells[15]  # 24 <- 16
        
        new_cube.cells[18] = self.cells[22]  # 19 <- 23
        new_cube.cells[19] = self.cells[23]  # 20 <- 24
        
        return new_cube
    
    def can_be_aligned(self):
        """Check if the cube can be aligned with a single rotation."""
        # Check if already aligned
        if self.is_aligned():
            return True
        
        # Try all possible rotations
        if self.rotate_top().is_aligned():
            return True
        if self.rotate_front().is_aligned():
            return True
        if self.rotate_right().is_aligned():
            return True
        if self.rotate_left().is_aligned():
            return True
        if self.rotate_back().is_aligned():
            return True
        if self.rotate_bottom().is_aligned():
            return True
        
        return False
    
    def print_cube(self):
        """Print cube state for debugging."""
        for i, face in enumerate(self.faces):
            print(f"Face {i}: ", end="")
            values = [self.cells[idx] for idx in face]
            print(values, "- Aligned:", "Yes" if self.is_face_aligned(i) else "No")

def solve(cube_values):
    cube = EnergyCube(cube_values)
    return "YES" if cube.can_be_aligned() else "NO"

def main():
    t = int(input())
    for _ in range(t):
        # Read the 24 integers for the cube
        cube_values = list(map(int, input().split()))
        print(solve(cube_values))

if __name__ == "__main__":
    main()