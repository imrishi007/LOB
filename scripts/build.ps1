# Build & run the limit order book simulation.
# Requires g++ (MinGW/MSYS2) on PATH.

$ErrorActionPreference = "Stop"
Get-ChildItem -Path . -Filter *.exe -ErrorAction SilentlyContinue | Remove-Item
Get-ChildItem -Path . -Filter *.o -ErrorAction SilentlyContinue | Remove-Item

g++ -std=c++17 -Wall -Wextra -Wpedantic -I include -I tests -o tests-bin.exe `
    src/order_book.cpp src/matching_engine.cpp src/metrics.cpp `
    tests/main.cpp tests/test_order_book.cpp tests/test_matching_engine.cpp
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& .\tests-bin.exe

g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I include -o lob.exe `
    src/main.cpp src/order_book.cpp src/matching_engine.cpp src/market_simulator.cpp src/metrics.cpp
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& .\lob.exe