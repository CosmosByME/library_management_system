# Project Edge-Case and Test Report

## Scope and approach

- Reviewed the requirements in `Data_Structures_Section_1_Project_Guidelines_No_Deadline.pdf` and the current C++ sources under `src/` and `include/`.
- The worktree already had uncommitted changes before this review. Those changes and the existing `library` executable were not modified; no source files were changed. This report is the only file intentionally added.
- No standalone test suite or build configuration was present.
- Built the current sources with:

  ```sh
  c++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o /tmp/library_management_review
  ```

  Compilation succeeded without warnings.

## Test results

| Scenario | Result |
|---|---|
| Register borrowers, add a book, issue it, queue two borrowers, return twice, and inspect the book | Passed: both waiting borrowers were promoted in FIFO order and the final borrower appeared as holding the book. |
| Sort books by ID while one book is issued | Failed: the loan was shown against a different book after sorting. |
| Try an unknown positive borrower ID before entering a valid ID | Failed: the invalid ID was not accompanied by an error prompt. |
| Return a book that is currently available | Failed: the program reported and logged a successful return. |
| Delete a borrower who currently holds a book | Failed: the borrower disappeared from the registry but the book still showed them as its borrower. |
| Have the current borrower request the same unavailable book again | Failed: the same borrower was accepted into that book's waiting queue. |
| Enter non-numeric menu input or send EOF at the menu | Failed: the process did not exit within a 0.25-second timeout. |

## Findings

### 1. Sorting can transfer loan and queue state to the wrong book — high

`BookList::sortBooksByID()` swaps only the `book` pointers between list nodes. Each node's borrower and waiting queue stay in place, so sorting can make a different book appear checked out and associate the original book's queue with that other book. The issue is in `src/book_list.cpp` around lines 146–162.

**Reproduction:** Add book 20, add book 10, issue book 20, then sort and print. The tested run showed book 10 as borrowed even though book 20 was issued.

### 2. Invalid text input and EOF can trap the menu in a loop — high

Input is read with `cin >>` without checking stream failure or handling EOF. After a non-numeric value, `cin` remains failed; at the menu and in numeric-entry loops, the application can repeatedly process stale or uninitialized values and fail to recover. This was reproduced for both non-numeric menu input and EOF. See `src/main.cpp` around line 39; similar formatted reads occur throughout the menu.

### 3. Unknown positive borrower IDs receive no validation message — medium

The borrower prompt prints an error only when `borrowerID <= 0 && borrower == nullptr`, but the loop rejects either condition (`borrowerID <= 0 || borrower == nullptr`). Consequently, a positive ID that is not registered is rejected silently, and the next input is consumed as another borrower ID. This occurs in both rent paths in `src/main.cpp` around lines 104 and 123.

### 4. Returning an available book is reported as successful — medium

The return flow checks only that the book exists. It does not check whether the book is currently issued before calling `returnBook`, adding an event, and printing success. Repeated returns of an available book are therefore also accepted and logged. See `src/main.cpp` around lines 134–150 and `src/book_list.cpp` around lines 62–80.

### 5. Deleting a borrower does not remove them from loans or queues — medium

`BorrowerList::removeBorrower()` removes the registry node, but books and queue nodes retain pointers to that borrower. The tested active-loan case still displayed the deleted borrower's name. A deleted borrower already waiting for a book can likewise remain in the queue and later become the current borrower. See `src/borrowers_list.cpp` around lines 49–70 and the borrower/queue pointers in `src/book_list.cpp`.

### 6. Duplicate requests by the same borrower are accepted — medium

There is no check for whether the borrower already holds the book or is already waiting for it. A borrower can issue a request while already holding that book, putting themselves at the end of its queue and potentially being assigned the same book again on return. Reproduced through the menu; queue insertion is in `src/book_list.cpp` around lines 41–55.

### 7. Duplicate book IDs make operations ambiguous — medium

Book creation does not check whether an ID already exists. Lookup, renting, returning, and removal search from the head and act on the first matching ID, while printing can show several records with the same ID. This is especially confusing after sorting. See the add-book flow in `src/main.cpp` and `BookList::addBook()` / `findBook()` in `src/book_list.cpp`.

### 8. Book, borrower, queue, and list-node allocations are not consistently released — medium

The application allocates `Book` and `Borrower` objects with `new`, but list removal and destruction delete list nodes rather than the pointed-to records. Each `BookListNode` also allocates a `BorrowerQueue` through a raw pointer, but deleting the node does not delete that queue, so queued nodes are not reclaimed through its destructor. Repeated add/remove operations or normal shutdown can therefore leak memory. Relevant locations include `src/main.cpp` around lines 59 and 177, `src/book_list.cpp` around lines 19–20, 119–140, and 231–239, and `src/borrowers_list.cpp` around lines 49–70 and 118–126.

### 9. Trailing whitespace after numeric input can corrupt the following title/name — low

The book-title and borrower-name flows call `cin.ignore()` once before `getline()`. If the numeric input line contains extra spaces before its newline, one space is consumed and the remaining whitespace can be read as the title/name instead of waiting for the next line. See `src/main.cpp` around lines 55–58 and 173–176.

### 10. Delete operations always claim success, including when no record exists — low

The menu prints “Book deleted successfully” or “Borrower deleted successfully” unconditionally after calling removal functions. Removing an unknown ID or deleting from an empty list is a silent no-op, but is presented as success. See `src/main.cpp` around lines 76–77 and 194–195.

### 11. Requirements in the PDF not represented in the current menu — requirements gap

- The PDF lists searching book records as a compulsory functionality. There is an internal `findBook()` helper used by other operations, but no menu action to search for and display a book by ID (or title).
- The technical requirements explicitly call for demonstrating arrays. The inspected project uses linked lists, a stack, and queues, but no array-based structure or operation was found.

## Additional API-level edge cases (not exposed by the menu)

- The data-structure APIs accept raw pointers. Passing `nullptr` to `addBook`, `addBorrower`, or `enqueue`, or passing invalid IDs directly to methods such as `rentBook`, is not validated and can cause invalid state or dereferences.
- The list/stack/queue types own raw linked nodes and define destructors but do not define or disable copy operations. Copying one of these objects can shallow-copy its head/top pointers and lead to double deletion when both copies are destroyed. The current menu does not copy these objects.
