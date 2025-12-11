# Compile Scanner  (Make EXE)
gcc scanner.c -o scanner.exe

# Compile Parser    (Make EXE)
gcc parser.c -o parser.exe

# Run Scanner only
Get-Content code.c | .\scanner.exe

# Run Scanner + Parser
Get-Content code.c | .\scanner.exe | .\parser.exe

# (Modify code.c to add a syntax error)

# Run again to show error
Get-Content code.c | .\scanner.exe | .\parser.exe
