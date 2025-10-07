def is_face_aligned(cube, face_indices):
    """Check if all cells on a face have the same frequency."""
    # Convert to 0-indexed
    first_val = cube[face_indices[0] - 1]
    for i in range(1, 4):
        if cube[face_indices[i] - 1] != first_val:
            return False
    return True

def is_all_aligned(cube):
    """Check if all faces are aligned."""
    faces = [
        [1, 2, 3, 4],     # Top face
        [5, 6, 7, 8],     # Front face
        [17, 18, 19, 20], # Right face
        [13, 14, 15, 16], # Left face
        [21, 22, 23, 24], # Back face
        [9, 10, 11, 12]   # Bottom face
    ]
    
    for face in faces:
        if not is_face_aligned(cube, face):
            return False
    return True

def rotate_top_face(cube):
    """Rotate top face (1, 2, 3, 4) clockwise."""
    new_cube = cube.copy()
    
    # Rotate the face itself
    new_cube[0] = cube[2]  # 1 <- 3
    new_cube[2] = cube[3]  # 3 <- 4
    new_cube[3] = cube[1]  # 4 <- 2
    new_cube[1] = cube[0]  # 2 <- 1
    
    # Rotate adjacent cells
    # Front (5,6) -> Right (17,18) -> Back (13,14) -> Left (21,22) -> Front
    temp5, temp6 = cube[4], cube[5]  # Save front row (5, 6)
    
    new_cube[4] = cube[20]  # 5 <- 21
    new_cube[5] = cube[21]  # 6 <- 22
    
    new_cube[20] = cube[12]  # 21 <- 13
    new_cube[21] = cube[13]  # 22 <- 14
    
    new_cube[12] = cube[16]  # 13 <- 17
    new_cube[13] = cube[17]  # 14 <- 18
    
    new_cube[16] = temp5  # 17 <- 5
    new_cube[17] = temp6  # 18 <- 6
    
    return new_cube

def rotate_front_face(cube):
    """Rotate front face (5, 6, 7, 8) clockwise."""
    new_cube = cube.copy()
    
    # Rotate the face itself
    new_cube[4] = cube[6]  # 5 <- 7
    new_cube[6] = cube[7]  # 7 <- 8
    new_cube[7] = cube[5]  # 8 <- 6
    new_cube[5] = cube[4]  # 6 <- 5
    
    # Rotate adjacent cells
    # Top bottom row (3,4) -> Right left column (17,19) -> Bottom top row (9,10) -> Left right column (16,14) -> Top
    temp3, temp4 = cube[2], cube[3]  # Save bottom row of top (3, 4)
    
    new_cube[2] = cube[14]  # 3 <- 15
    new_cube[3] = cube[15]  # 4 <- 16
    
    new_cube[14] = cube[10]  # 15 <- 11
    new_cube[15] = cube[11]  # 16 <- 12
    
    new_cube[10] = cube[18]  # 11 <- 19
    new_cube[11] = cube[19]  # 12 <- 20
    
    new_cube[18] = temp3  # 19 <- 3
    new_cube[19] = temp4  # 20 <- 4
    
    return new_cube

def rotate_right_face(cube):
    """Rotate right face (17, 18, 19, 20) clockwise."""
    new_cube = cube.copy()
    
    # Rotate the face itself
    new_cube[16] = cube[18]  # 17 <- 19
    new_cube[18] = cube[19]  # 19 <- 20
    new_cube[19] = cube[17]  # 20 <- 18
    new_cube[17] = cube[16]  # 18 <- 17
    
    # Rotate adjacent cells
    # Top right column (2,4) -> Front right column (6,8) -> Bottom right column (10,12) -> Back left column (22,24) -> Top
    temp2, temp4 = cube[1], cube[3]  # Save right column of top (2, 4)
    
    new_cube[1] = cube[5]  # 2 <- 6
    new_cube[3] = cube[7]  # 4 <- 8
    
    new_cube[5] = cube[9]   # 6 <- 10
    new_cube[7] = cube[11]  # 8 <- 12
    
    new_cube[9] = cube[23]  # 10 <- 24
    new_cube[11] = cube[21]  # 12 <- 22
    
    new_cube[23] = temp2  # 24 <- 2
    new_cube[21] = temp4  # 22 <- 4
    
    return new_cube

def rotate_back_face(cube):
    """Rotate back face (21, 22, 23, 24) clockwise."""
    new_cube = cube.copy()
    
    # Rotate the face itself
    new_cube[20] = cube[22]  # 21 <- 23
    new_cube[22] = cube[23]  # 23 <- 24
    new_cube[23] = cube[21]  # 24 <- 22
    new_cube[21] = cube[20]  # 22 <- 21
    
    # Rotate adjacent cells
    # Top top row (1,2) -> Left left column (13,15) -> Bottom bottom row (11,12) -> Right right column (18,20) -> Top
    temp1, temp2 = cube[0], cube[1]  # Save top row of top (1, 2)
    
    new_cube[0] = cube[16]  # 1 <- 17
    new_cube[1] = cube[18]  # 2 <- 19
    
    new_cube[16] = cube[8]  # 17 <- 9
    new_cube[18] = cube[9]  # 19 <- 10
    
    new_cube[8] = cube[13]  # 9 <- 14
    new_cube[9] = cube[12]  # 10 <- 13
    
    new_cube[13] = temp1  # 14 <- 1
    new_cube[12] = temp2  # 13 <- 2
    
    return new_cube

def rotate_left_face(cube):
    """Rotate left face (13, 14, 15, 16) clockwise."""
    new_cube = cube.copy()
    
    # Rotate the face itself
    new_cube[12] = cube[14]  # 13 <- 15
    new_cube[14] = cube[15]  # 15 <- 16
    new_cube[15] = cube[13]  # 16 <- 14
    new_cube[13] = cube[12]  # 14 <- 13
    
    # Rotate adjacent cells
    # Top left column (1,3) -> Back right column (23,21) -> Bottom left column (9,11) -> Front left column (5,7) -> Top
    temp1, temp3 = cube[0], cube[2]  # Save left column of top (1, 3)
    
    new_cube[0] = cube[8]  # 1 <- 9
    new_cube[2] = cube[10]  # 3 <- 11
    
    new_cube[8] = cube[4]  # 9 <- 5
    new_cube[10] = cube[6]  # 11 <- 7
    
    new_cube[4] = cube[22]  # 5 <- 23
    new_cube[6] = cube[20]  # 7 <- 21
    
    new_cube[22] = temp1  # 23 <- 1
    new_cube[20] = temp3  # 21 <- 3
    
    return new_cube

def rotate_bottom_face(cube):
    """Rotate bottom face (9, 10, 11, 12) clockwise."""
    new_cube = cube.copy()
    
    # Rotate the face itself
    new_cube[8] = cube[10]  # 9 <- 11
    new_cube[10] = cube[11]  # 11 <- 12
    new_cube[11] = cube[9]   # 12 <- 10
    new_cube[9] = cube[8]    # 10 <- 9
    
    # Rotate adjacent cells
    # Front bottom row (7,8) -> Left bottom row (15,16) -> Back bottom row (23,24) -> Right bottom row (19,20) -> Front
    temp7, temp8 = cube[6], cube[7]  # Save bottom row of front (7, 8)
    
    new_cube[6] = cube[19]  # 7 <- 20
    new_cube[7] = cube[18]  # 8 <- 19
    
    new_cube[19] = cube[15]  # 20 <- 16
    new_cube[18] = cube[14]  # 19 <- 15
    
    new_cube[15] = cube[23]  # 16 <- 24
    new_cube[14] = cube[22]  # 15 <- 23
    
    new_cube[23] = temp7  # 24 <- 7
    new_cube[22] = temp8  # 23 <- 8
    
    return new_cube

def can_align_cube(cube):
    """Check if cube can be aligned with a single 90-degree rotation."""
    # Check if already aligned
    if is_all_aligned(cube):
        return True
    
    # Try each possible rotation
    if is_all_aligned(rotate_top_face(cube)):
        return True
    if is_all_aligned(rotate_front_face(cube)):
        return True
    if is_all_aligned(rotate_right_face(cube)):
        return True
    if is_all_aligned(rotate_back_face(cube)):
        return True
    if is_all_aligned(rotate_left_face(cube)):
        return True
    if is_all_aligned(rotate_bottom_face(cube)):
        return True
    
    # No rotation worked
    return False

# Main function
def main():
    t = int(input())
    for _ in range(t):
        # Read cube configuration
        cube = list(map(int, input().split()))
        
        if can_align_cube(cube):
            print("YES")
        else:
            print("NO")

if __name__ == "__main__":
    main()