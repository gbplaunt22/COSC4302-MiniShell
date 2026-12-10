# Test Results

## Built-ins and Background Execution (Bilal)

Build: `make -C src` (compiled with no warnings).
Run on macOS. On macOS `/tmp` is a link to `/private/tmp`, so `pwd` prints `/private/tmp`. The full session is in `tests/Terminal_Log.txt`.

### Required tests

| # | Command | Expected result | Actual output | Pass/Fail |
|---|---------|-----------------|---------------|-----------|
| 1 | `pwd`, then `cd`, then `pwd` | Second `pwd` prints the home directory | First `pwd`: `/Users/apple/workspace/bilal/shell`. Second `pwd`: `/Users/apple` | Pass |
| 2 | `cd /tmp`, then `pwd` | Prints `/tmp` | `/private/tmp` (same folder as `/tmp` on macOS) | Pass |
| 3 | `cd /no/such/dir`, then `pwd` | Error, directory unchanged, shell continues | `cd: No such file or directory`, then `pwd` still prints `/private/tmp` | Pass |
| 4 | `help` | Lists built-in commands and supported operators | Lists `cd`, `help`, `exit` and the operators `&`, `>`, `>>`, `<`, `\|` | Pass |
| 5 | `sleep 10 &` | Prints the PID, prompt returns right away | `[86641]`, prompt came back immediately | Pass |
| 6 | Wait 10 seconds, press Enter, then `ps` | Shell reports the child finished, `ps` shows no `<defunct>` sleep | `[86641] done`, `ps` lists only zsh and minishell | Pass |
| 7 | `exit` | Shell ends | Shell ended | Pass |

### Additional error-handling tests

| # | Command | Expected result | Actual output | Pass/Fail |
|---|---------|-----------------|---------------|-----------|
| 8 | `cd /etc/hosts` (a file, not a folder), then `pwd` | Error, directory unchanged | `cd: Not a directory`, then `pwd` still prints `/tmp` | Pass |
| 9 | `&` by itself | Nothing runs, no crash, new prompt | New prompt shown, no error, no crash | Pass |
| 10 | `sleep 2 &` and `sleep 3 &`, wait, press Enter, then `ps` | Both children reaped, no `<defunct>` | `[86587] done` and `[86585] done`, `ps` lists only zsh and minishell | Pass |
