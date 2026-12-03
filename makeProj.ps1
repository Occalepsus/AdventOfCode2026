Set-ExecutionPolicy RemoteSigned

if (!(Test-Path -Path "Generated/AdventOfCode2026" -PathType Container)) {
	mkdir Generated/AdventOfCode2026
}
cd Generated/AdventOfCode2026
cmake -DCMAKE_TOOLCHAIN_FILE=C:/ProgramData/vcpkg/scripts/buildsystems/vcpkg.cmake ../.. -G "Visual Studio 18 2026" -A x64
pause
