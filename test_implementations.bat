@echo off
echo Testing C++ and C implementations with n=3, m=3:
echo.

echo Running fast C++ implementation:
echo 3 3 | starship_fast.exe
echo.

echo Running ultrafast C++ implementation:
echo 3 3 | starship_ultrafast.exe
echo.

echo Running pure C implementation:
echo 3 3 | starship_c_pure.exe
echo.

echo Testing with larger values n=100, m=100:
echo.

echo Running fast C++ implementation (large):
echo 100 100 | starship_fast.exe
echo.

echo Running ultrafast C++ implementation (large):
echo 100 100 | starship_ultrafast.exe
echo.

echo Running pure C implementation (large):
echo 100 100 | starship_c_pure.exe
echo.