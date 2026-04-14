# Manual Test Plan

## Core Scenarios

1. Create a bank and verify the summary renders correctly.
2. Open a bank account and confirm a `BNK#####` id is assigned.
3. Create a savings account, deposit funds, withdraw funds, and confirm the balance updates.
4. Create a checking account with a max capacity and verify deposits cannot exceed that limit.
5. Lock a checking account and confirm deposit and withdraw operations are blocked.
6. Close a sub-account and verify it no longer appears in detailed output.
7. Close a bank account and verify it no longer appears in bank summaries.
