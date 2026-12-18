# DSA_Swift_Java_C

A comprehensive list of Data Structures and Algorithms implemented in Swift, Java and C.

## Layout

| Path | What it holds |
|---|---|
| [`data_structures_and_algorithms_master_list.md`](data_structures_and_algorithms_master_list.md) | The full list of topics (source of truth). |
| [`DSA_Study_Guide.md`](DSA_Study_Guide.md) | Beginner-friendly study guide: plain-language explanation and a Mermaid flowchart for every entry, plus a final cheat sheet. |
| `Java/` | Java implementations (package `dsa`), 10 files. |
| `Swift/` | Swift implementations, 11 files. |
| `C/` | C11 implementations, 11 modules (`.h` + `.c`). |
| `Test/` | `DSATests.java`, `DSATests.swift`, `test_dsa.c`: one test runner per language. |

## Running the tests

Run from the repository root (PowerShell shown; adapt paths for other shells).

**Java** (JDK 17+)
```powershell
javac -d out Java\*.java Test\DSATests.java
java -cp out DSATests
```

**Swift** (Swift 5.9+)
```powershell
swiftc -O (Get-ChildItem Swift\*.swift).FullName Test\DSATests.swift -o swtest
.\swtest
```

**C** (C11, clang or gcc)
```powershell
clang -std=c11 -Wall -Wextra -O1 -IC (Get-ChildItem C\*.c).FullName Test\test_dsa.c -o ctest
.\ctest
```

Each runner prints the number of checks passed and failed.
