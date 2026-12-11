## Team Members and Responsibilities

| Member | Responsibilities |
|--------|------------------|
| Gavin Plaunty | Project architecture, repository setup, external command execution, debugging, final integration testing, and report integration |
| Christopher Darden | File redirection, syntax validation, and error handling |
| Bilal Maqsood | Built-in commands, background execution, process reaping, and documentation |
| Cody Skaturd | Pipe implementation, interprocess communication, and documentation |

## Project Repository

https://github.com/gbplaunt22/COSC4302-MiniShell

## Documentation

- Technical report, architecture documentation, and user manual: `docs/Technical_Report.pdf`
- Meeting records: `docs/Meeting_Log.md`
- Final integration test results: `tests/Final_Test_Results.md`
- Required test logs: `tests/Final_Terminal_Log.txt`
- Additional test logs: `tests/Additional_Test_Log.txt`

## Testing Results

- Required tests: 17/17 passed
- Additional error-handling tests: 3/3 passed
- Pipe stress test: 1/1 passed
- Overall: 21/21 passed (100%)
# COSC4302-MiniShell
COSC 4302 Operating Systems group project implementing a simplified Linux shell using C and POSIX APIs.

## Setup and Build Instructions

### Requirements
- Linux
- GCC
- Make
- Git

### Install dependencies
```bash
sudo apt update
sudo apt install build-essential git
```

### Clone the repo
```bash
git clone https://github.com/gbplaunt22/COSC4302-MiniShell.git
cd COSC4302-MiniShell
```

### Compile MiniShell
From the root directory of the repo:
```bash
make -C src
```

### Run MiniShell
```bash
./src/minishell
```

### Development Guidelines
Before working on your component, update your local repo and create your own branch:
```bash
git switch main
git pull origin main
git switch -c yourname/component
```

Do not push changes directly to main. Push changes to your own branch and create pull request for team review.

Ensure code compiles without errors or warnings before submitting pull request.
