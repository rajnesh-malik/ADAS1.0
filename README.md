# ADAS1.0
Basic ADAS implementation

# Build and execute
Open CMD in your ADAS project root.

# Step 1 – Configure
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
# Step 2 – Build
cmake --build build --config Release
# Step 3 – Execute
build\Release\adas_app.exe
# Step 4 – Run tests
ctest --test-dir build -C Release --output-on-failure

# Expected application output
Your console should show something similar to:

ADAS Platform Console

Expected output

text
[INFO] Starting ADAS Platform v1.0
[INFO] ADAS configuration loaded
[INFO] Registered sensor: RadarSimulator
[INFO] Initialized sensor: RadarSimulator
[INFO] Registered application:
      Forward Collision Warning
[INFO] FCW application initialized

[INFO] ADAS Cycle: 1
[INFO] FCW: No warning

[INFO] ADAS Cycle: 2
[WARNING] FCW: Forward collision warning

[INFO] ADAS Cycle: 3
[ERROR] FCW: Critical collision warning

[INFO] ADAS Cycle: 4
[INFO] FCW: No warning

[INFO] ADAS Cycle: 5
[ERROR] FCW: Critical collision warning

[INFO] ADAS Platform execution completed
