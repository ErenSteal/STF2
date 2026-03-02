cd /d "%~dp0"
echo [*] Building STF (Clean)...
if exist build ( rmdir /s /q build )
mkdir build
cd build
if exist C:\vcpkg\scripts\buildsystems\vcpkg.cmake (
  echo [+] vcpkg toolchain found
  cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
) else (
  echo [!] vcpkg not found, using system dependencies
  cmake .. -G "Visual Studio 17 2022" -A x64
)
if %errorlevel% neq 0 exit /b %errorlevel%

echo [*] Starting MSBuild...
cmake --build . --config Release
if %errorlevel% neq 0 exit /b %errorlevel%

cd ..
if exist build\bin\Release\STF.exe (
    copy /y build\bin\Release\STF.exe .
    echo [+] STF.exe created and copied.
)
if exist build\bin\Release\glfw3.dll (
    copy /y build\bin\Release\glfw3.dll .
)
echo [*] Build complete!
