# AI Usage Log

**Project:** Student Records by USN (Binary Search Tree, C), DSA Capstone
**AI tool used:** Claude (Anthropic), Sonnet 5.5
**Date of use:** 3 December 2026
**Student(s):** _<your name(s) and USN(s)>_

---

## 1. Summary

Claude was used to generate the first version of the C program, to revise it after I reported a problem, and to draft the README and this log. The compiled program was run through sample inputs and memory checks (see section 4). I understand the code and can explain it.

## 2. Interaction log

| # | My request | What the AI produced | What I did with it |
|---|-----------|----------------------|--------------------|
| 1 | Capstone title "Students records by USN", dataset BST, code the real-life application as a menu-driven C program with the data structure at the heart. USN format `1DS25AIO43`. | `student_bst.c` v1: BST on USN with 14 menu options (add, search, update, delete, sorted display, range query, branch list, statistics, tree view, traversals, save/load). USN validation that accepts the letter `O` typed for `0`. | Compiled and ran it. Reviewed the BST functions. Found it had more options than needed. |
| 2 | Asked for the command to run after compiling. | `./student_bst` (and the Windows equivalent). | Used as given. |
| 3 | Asked for only 4 options (Add, Search, Delete, Display all) and reported that pressing Enter did not work properly. | `student_bst.c` v2: 4 options plus Exit. Blank Enter now re-asks instead of being read as choice 0 (which exited). Automatic save and load added in place of the removed save/load options. | Compiled and re-tested, including blank Enter, letters and out-of-range numbers. |
| 4 | Asked for README.md and an AI usage log. | `README.md` and this file. | Filled in my names and checked the descriptions against the code. |

## 3. What the AI did and what I did

**AI-generated:**
- The initial program structure, BST insert, search and delete (including the two-children case using the inorder successor), inorder traversal, USN validation, file save and load.
- The fix for the Enter-key problem. The cause was that an empty line converted to the number 0, which the first version treated as Exit.
- The README and this log.

**My contribution:**
- Chose the project topic, dataset (BST) and USN format.
- Decided the final feature set (four options).
- Reported the Enter-key bug from running the program.
- Compiled and ran the code, and reviewed the output.
- Filled in names and project details in the documents.

## 4. Verification

- Compiled with `gcc -Wall -Wextra`: no warnings.
- Ran add, search, update, delete, display and save/load with sample data; the output matched the expected sorted order and tree behaviour.
- Tested duplicate USN, invalid USN, invalid CGPA, blank Enter, non-numeric menu input and an out-of-range choice.
- Ran under AddressSanitizer and UBSan: no memory errors.

## 5. Issues found in the AI's work

1. **Too many options (v1):** it added features I did not ask for. Removed in v2.
2. **Enter key bug (v1):** a blank line was read as choice 0 and exited the menu. Fixed in v2 by asking again on empty input.
3. **A stray placeholder expression** (a meaningless tree-height calculation) appeared in the first draft of the statistics function. It was caught and replaced before the program was run, and the statistics option no longer exists in v2.

## 6. Understanding check

I can explain how the program inserts a node by comparing USNs, why inorder traversal prints records in sorted order, how deletion handles a leaf, a node with one child and a node with two children, and why a plain BST can degrade to O(n) when keys arrive in sorted order.

## 7. Declaration

AI assistance was used as described above. The final submitted work has been run, tested and reviewed by me.

Signature: ____________________  Date: ____________
