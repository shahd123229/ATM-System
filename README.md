ATM System Simulation (C++)
A console-based ATM simulation that provides essential banking services with a focus on secure access and data integrity.

Features:
  Secure Login:** Validates account numbers and PIN codes against stored data.
  Withdrawal Options: Includes both Quick Withdraw (pre-set amounts) and Normal Withdraw (custom amounts).
  Account Management: Deposit funds, check real-time balance, and change PIN codes.
  Dynamic Data Updates: Automatically syncs changes back to the text database (`clientsdata`).

 Technical Highlights:
  File Handling: Uses `fstream` for persistent data storage.
  Data Structures: Implements `vector` and `struct` for efficient record management.
  User Experience: Clean CLI menus with input validation.
