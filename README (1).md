# Student Records by USN: Binary Search Tree (C)

DSA Capstone Project. A menu-driven C program that stores student records in a **Binary Search Tree** keyed on the student's **USN**.

**Team / Student:** _<your name(s) and USN(s)>_
**Course / Section:** _<course, section>_
**Guide:** _<faculty name>_

---

## 1. Problem and real-life use

A college keeps thousands of student records and constantly needs to add a new student, find one by USN, remove one, and list everyone in order. A plain array or linked list makes searching slow (O(n)) and keeping the list sorted costly. A BST keyed on USN gives fast lookup and always-sorted output.

## 2. USN format

`1DS25AI043`

| Part | Example | Meaning |
|------|---------|---------|
| 1 digit | `1` | Region code |
| 2 letters | `DS` | College |
| 2 digits | `25` | Admission year (2025) |
| 2 letters | `AI` | Branch |
| 3 digits | `043` | Roll number |

The program validates this format. It converts input to upper case and also turns a letter `O` typed in a digit position into `0`, so `1DS25AIO43` is stored as `1DS25AI043`.

## 3. Menu

```
1. Add student
2. Search student
3. Delete student
4. Display all students
5. Exit
```

Pressing Enter on its own at the menu simply asks again; letters and out-of-range numbers show a message.

## 4. How the BST does the real work

The tree is the only data store. There is no array or list beside it.

| Feature | BST operation | Complexity (balanced / worst) |
|---------|---------------|-------------------------------|
| Add | Recursive insert by `strcmp(USN)`; duplicates rejected | O(log n) / O(n) |
| Search | Walk left or right comparing USNs; reports comparisons | O(log n) / O(n) |
| Delete | Delete node with 0, 1 or 2 children (two children: replace with inorder successor) | O(log n) / O(n) |
| Display all | Inorder traversal gives records sorted by USN | O(n) |

**Node structure**

```c
typedef struct Student {
    char usn[11];
    char name[50];
    float cgpa;
    struct Student *left, *right;
} Student;
```

## 5. Persistence

Records are loaded from `students.txt` when the program starts and saved automatically after every successful add or delete. The file is written in **preorder**, so reloading rebuilds the same tree shape. Format: `USN|Name|CGPA`, one student per line.

## 6. Build and run

```
gcc -Wall -o student_bst student_bst.c
./student_bst
```

On Windows (MinGW): `gcc -Wall -o student_bst.exe student_bst.c` then `student_bst.exe`.

## 7. Sample run

```
Enter your choice: 1
USN (e.g. 1DS25AI043): 1DS25AIO43
Name                  : Asha
CGPA (0-10)           : 9.1
  Student 1DS25AI043 added.

Enter your choice: 4
  USN          Name                          CGPA   Branch Batch
  --------------------------------------------------------------
  1DS25AI010   Ravi                          8.20   AI     2025
  1DS25AI043   Asha                          9.10   AI     2025
  1DS25AI070   Meena                         8.80   AI     2025
  Total students: 3 (sorted by USN)
```

## 8. Testing done

- Add, search, delete (leaf, one child, two children) and display checked with sample data.
- Duplicate USN rejected; invalid USN and invalid CGPA re-prompt.
- Blank Enter, letters and out-of-range numbers at the menu do not exit or crash.
- Built with `-Wall -Wextra` with no warnings; run under AddressSanitizer and UBSan with no errors.

## 9. Limitations and future work

- A plain BST is not self-balancing. Entering USNs in sorted order produces a skewed tree (height n) and O(n) operations. An **AVL tree** or red-black tree would guarantee O(log n).
- Only name and CGPA are stored besides the USN.
- Possible extensions: update a record, range search between two USNs, branch-wise listing.

## 10. Files

| File | Purpose |
|------|---------|
| `student_bst.c` | Complete source code |
| `students.txt` | Data file, created automatically on first add |
| `README.md` | This document |
| `AI_LOG.md` | Record of AI assistance used |
