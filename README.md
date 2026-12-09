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
make -c src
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
