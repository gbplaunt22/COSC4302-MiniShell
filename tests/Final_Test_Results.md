# Final Integration Test Results

- **Date:** December 10, 2026
- **Tester:** Gavin Plaunty
- **Environment:** Ubuntu (WSL2)
- **Build command:** `make -C src`
- **Execution command:** `./src/minishell`

## Testing Methodology

Final integration testing was performed after merging all five core implementation tasks and the syntax validation implementation. The 17 required tests were performed in the order specified in Section 8 of the project instructions.

Three additional error-handling tests and one large pipe transfer test were also performed. Terminal output was recorded using the Linux `script` command.

## Required Tests

| # | Command | Expected Result | Actual Output | Pass/Fail |
|---|---------|-----------------|---------------|-----------|
| 1 | `pwd`, `cd`, `pwd` | Second pwd prints home directory | `/home/gavin/projects/COSC4302-MiniShell`, followed by `/home/gavin` | Pass |
| 2 | `cd /tmp`, `pwd` | Prints `/tmp` | `/tmp` | Pass |
| 3 | `cd /no/such/dir`, `pwd` | Error; directory remains unchanged | `cd: No such file or directory`, followed by `/tmp` | Pass |
| 4 | `echo Hello World` | Prints Hello World | `Hello World` | Pass |
| 5 | `help` | Lists built-in commands and supported operators | Displayed cd, help, exit, and all five supported operators | Pass |
| 6 | `invalidcommand` | Error; shell continues running | `execvp: Permission denied`; prompt returned | Pass |
| 7 | `sleep 10 &` | Prints child PID and immediately returns to prompt | `[13519]`; prompt returned | Pass |
| 8 | Wait 10 seconds, press Enter, then `ps` | Child completion notice; no defunct sleep process | `[13519] done`; ps listed only minishell and ps | Pass |
| 9 | `echo Hello > test.txt` | Creates or truncates test.txt | No error; file contents verified in Test 10 | Pass |
| 10 | `cat < test.txt` | Prints Hello | `Hello` | Pass |
| 11 | `echo World >> test.txt` | Appends World to the file | No error; resulting word count verified in Test 12 | Pass |
| 12 | `cat test.txt \| wc -w` | Prints 2 | `2` | Pass |
| 13 | `cat < missing.txt` | Error; shell continues running | `missing.txt: No such file or directory` | Pass |
| 14 | `echo Hello >` | Rejects missing filename | `minishell: missing redirection filename` | Pass |
| 15 | `ls \|` | Rejects missing command after pipe | `minishell: missing command after pipe` | Pass |
| 16 | `ls \| grep c \| wc -l` | Rejects multiple pipes | `minishell: multiple pipes are not supported` | Pass |
| 17 | `exit` | Terminates MiniShell | Shell terminated with exit code 0 | Pass |

## Additional Error-Handling Tests

| # | Command | Expected Result | Actual Output | Pass/Fail |
|---|---------|-----------------|---------------|-----------|
| 18 | `&` | Rejects operator without a command | `minishell: missing command before operator` | Pass |
| 19 | `sleep & 5` | Rejects incorrectly positioned background operator | `minishell: & must be at the end` | Pass |
| 20 | `ls > output.txt &` | Rejects background execution combined with redirection | `minishell: unsupported operator combination` | Pass |

## Additional Pipe Stress Test

| # | Command | Expected Result | Actual Output | Pass/Fail |
|---|---------|-----------------|---------------|-----------|
| 21 | `seq 1 100000 \| wc -l` | Prints 100000 without hanging | `100000`; shell returned to prompt | Pass |

The large pipe transfer test verifies that MiniShell can transfer a substantial amount of data between two processes without hanging during the tested operation.

## Results Summary

| Test Category | Total | Passed | Failed |
|---------------|-------|--------|--------|
| Required tests | 17 | 17 | 0 |
| Additional error-handling tests | 3 | 3 | 0 |
| Pipe stress test | 1 | 1 | 0 |
| **Total** | **21** | **21** | **0** |

**Overall pass rate: 100%**

## Observations

- All required test cases produced the expected functional results.
- Invalid commands and unsupported operator combinations produced error messages without terminating MiniShell.
- Background processes were successfully reaped.
- The large pipe transfer completed without hanging.
- An accidental backslash before the pipe operator in Test 12 caused an external command error. The corrected command subsequently passed.
- The invalid command test produced a permission-denied error rather than a command-not-found message, but MiniShell correctly continued running.
- Background prompt response time was observed interactively rather than independently measured.

## Testing Evidence

- `tests/Final_Terminal_Log.txt` — Required integration tests.
- `tests/Additional_Test_Log.txt` — Additional error-handling and pipe stress tests.
- `tests/Terminal_Log.txt` — Preliminary individual testing logs.
- `tests/Test_Results.md` — Preliminary individual testing results.

## Conclusion

MiniShell successfully passed all 17 required tests and four additional tests in the Ubuntu WSL2 environment. The results demonstrate that all five core implementation tasks operate together successfully for the tested cases, including external command execution, built-in commands, background execution, file redirection, and pipes.
