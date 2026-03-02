@echo off
cd /d "%~dp0"
echo [*] Building STF...
:: Eski hatalı build klasörünü temizleyelim
if exist build ( rmdir /s /q build )
mkdir build
cd build
:: vcpkg toolchain varsa kullan, yoksa fallback ile derle
if exist C:\vcpkg\scripts\buildsystems\vcpkg.cmake (
  echo [+] vcpkg toolchain bulundu, vcpkg ile derleniyor
  cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
) else (
  echo [!] vcpkg bulunamadı, toolchain olmadan derleniyor (GLFW/IMGUI sistemden çekilecek)
  cmake .. -G "Visual Studio 17 2022" -A x64
)
echo [*] MSBuild baslatiyor...
cmake --build . --config Release -- /m
cd ..

:: Derlenen dosyaları ana dizine kopyala
if exist build\bin\Release\STF.exe (
    copy /y build\bin\Release\STF.exe .
    echo [+] STF.exe basariyla olusturuldu ve ana dizine kopyalandi.
)
if exist build\bin\Release\glfw3.dll (
    copy /y build\bin\Release\glfw3.dll .
)

echo [*] Build complete!
pause
