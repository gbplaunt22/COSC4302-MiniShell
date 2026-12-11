# MiniShell Task and Dependency Records

## Task Assignments

| Task | Owner | Status |
|------|-------|--------|
| Repository setup and project scaffold | Gavin | Complete |
| External command execution | Gavin | Complete |
| Built-in commands | Bilal | Complete |
| Background execution and process reaping | Bilal | Complete |
| File redirection | Chris | Complete |
| Syntax validation | Chris | Complete |
| Pipe implementation | Cody | Complete |
| Pipe debugging and corrections | Gavin | Complete |
| Final integration testing | Gavin | Complete |
| Technical report | All members | Complete |
| Report integration | Gavin | Complete |
| User manual | Bilal and Gavin | Complete |

## Component Dependencies

| Component | Dependencies |
|-----------|--------------|
| Command loop | Parser, validation, built-ins, execution, redirection, pipes, background reaping |
| External command execution | Parser and command dispatch |
| Built-in commands | Parser and command dispatch |
| Background execution | External command execution and process reaping |
| File redirection | Parser and syntax validation |
| Pipe execution | Parser and syntax validation |
| Integration testing | All implementation components |
| Technical report | Implementation and testing results |

## Collaboration and Code Review

GitHub branches and pull requests were used to integrate
individual contributions, review changes, and resolve
implementation and documentation conflicts.

Repository:
https://github.com/gbplaunt22/COSC4302-MiniShell

Pull request history:
https://github.com/gbplaunt22/COSC4302-MiniShell/pulls?q=is%3Apr

## Integration Results

All 17 required tests and four additional tests passed
during final integration testing in Ubuntu WSL2.
